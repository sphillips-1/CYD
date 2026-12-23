"""Exercise the desktop client against an in-memory v1 device."""
import base64
import hashlib
import hmac
import io
import json
import struct
import unittest
from unittest.mock import patch
from firmware.cyd import lcd_console as lcd


class Device:
    challenge = bytes(range(16))
    key = b"K" * 32

    def __init__(self, fault=None):
        self.stream = io.BytesIO(self.challenge)
        self.fault = fault
        self.bank = 1
        self.pending = bytearray()
        self.writes = []

    def __enter__(self):
        return self

    def __exit__(self, *args):
        pass

    def makefile(self, mode):
        return self.stream

    def sendall(self, packet):
        self.writes.append(len(packet))
        self.pending.extend(packet)
        packet = self.pending
        if packet[16] == 5 and len(packet) < 88 + int.from_bytes(packet[20:24], "little"):
            return
        header, tag, body = packet[:56], packet[56:88], packet[88:]
        if hmac.digest(self.key, self.challenge + header, "sha256") != tag:
            return
        op, slot, version, seat = header[16:20]
        if version != 1 or seat != 2 or slot >= 65:
            return
        self.op = op
        if op in (4, 5):
            if self.fault == "cut":
                body = body[:-1]
            if self.fault == "tamper":
                body = body[:-1] + b"!"
            if (len(body) != int.from_bytes(header[20:24], "little") or
                    hashlib.sha256(body).digest() != header[24:]):
                return
            if op == 5:
                self.version = lcd.art_pack.validate(body)
            self.bank = 2
        self.params = header[20:24]
        msg = json.dumps({"ok": True, "bank": self.bank}).encode()
        nonce = bytes(16) if self.fault == "replay" else header[:16]
        self.stream.write(msg + hmac.digest(self.key, nonce + msg, "sha256"))
        self.stream.seek(16)


class ConsoleTests(unittest.TestCase):
    def request(self, dev, action="install", key=Device.key, seat=2, **kwargs):
        form = dict(action=action, slot=64, name="Boss",
                    room=base64.b64encode(bytes(115200)),
                    attack=base64.b64encode(bytes(20000)))
        form.update(kwargs)
        with patch.object(lcd.socket, "create_connection", return_value=dev), patch.object(lcd.time, "sleep"):
            return lcd.command("192.168.1.10", seat, key, form)

    def test_install(self):
        self.assertEqual(self.request(Device())["bank"], 2)
        self.assertEqual(len(set(row[0] for row in lcd.bosses)), 65)

    def test_interruption_and_tamper(self):
        for fault in ("cut", "tamper"):
            dev = Device(fault)
            with self.assertRaises(OSError):
                self.request(dev)
            self.assertEqual(dev.bank, 1)

    def test_authentication(self):
        for dev, kwargs in [(Device(), dict(key=b"wrong")), (Device(), dict(seat=1)),
                            (Device("replay"), dict(action="status"))]:
            with self.assertRaises(OSError):
                self.request(dev, **kwargs)

    def test_bounds(self):
        for bad in [dict(slot=-1), dict(slot=65), dict(name="a"*24), dict(name="\0"),
                    dict(room=""), dict(attack=""), dict(attack=base64.b64encode(bytes(340000)))]:
            with self.assertRaises(ValueError):
                self.request(Device(), **bad)

    def test_power(self):
        dev = Device()
        self.request(dev, "power", bright=80, dim=5, idle=3600)
        self.assertEqual(dev.params, struct.pack("<BBH", 80, 5, 3600))
        with self.assertRaises(ValueError):
            self.request(dev, "power", bright=5, dim=10, idle=60)

    def test_artwork(self):
        art = lcd.art_pack
        data = art.pack(17, b'inner', ant_walk=bytes(70752), room64=bytes(115200))
        self.assertEqual(data[288:293], b'inner')
        upload = base64.b64encode(data)
        dev = Device()
        self.request(dev, 'art', art=upload)
        self.assertEqual((dev.op, dev.version), (5, 17))
        self.assertEqual(dev.writes[0], 88)
        self.assertEqual(max(dev.writes[1:]), 4096)
        self.assertEqual(sum(dev.writes[1:]), len(data))
        dev = Device()
        self.request(dev, 'rollback')
        self.assertEqual(dev.op, 6)
        for fault in ('cut', 'tamper'):
            dev = Device(fault)
            with self.assertRaises(OSError):
                self.request(dev, 'art', art=upload)
            self.assertEqual(dev.bank, 1)
        for bad in (data[:-1], data+b'x', b'GVA2'+data[4:], data[:4]+bytes(4)+data[8:]):
            with self.assertRaises(ValueError):
                self.request(Device(), 'art', art=base64.b64encode(bad))
        for assets in ({}, {'room65': b'x'}, {'cat_attack': b'x'}):
            with self.assertRaises(ValueError):
                art.pack(1, **assets)
