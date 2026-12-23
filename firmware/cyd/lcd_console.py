"""Private Cat/Ant console. Run one instance per handheld."""
if __package__:
    from . import art_pack
else:
    import art_pack

import argparse
import base64
import getpass
import hmac
import ipaddress
import json
import re
import secrets
import socket
import struct
import time
import webbrowser
from http.server import HTTPServer, BaseHTTPRequestHandler
from pathlib import Path

catalog = Path(__file__).with_name("include") / "local_catalog.inc"
bosses = [json.loads("[" + line.strip()[1:-2] + "]")
          for line in catalog.read_text().splitlines() if line.startswith("  {")]


def bundle(name, room, attack):
    if not re.fullmatch(r"[ -~]{1,23}", name) or not name.strip():
        raise ValueError("Use 1–23 printable ASCII characters.")
    if len(room) != 115200 or len(attack) not in range(20000, 320001, 20000):
        raise ValueError("Check RGB565 room and animation dimensions.")
    return name.encode().ljust(24, b"\0") + room + attack


def sign(key, data):
    return hmac.digest(key, data, "sha256")


def command(ip, seat, key, form):
    import hashlib
    slot = int(form["slot"])
    if not 0 <= slot < len(bosses):
        raise ValueError("Unknown encounter")
    op = ["status", "power", "wake", "restore", "install", "art", "rollback"].index(form["action"])
    payload = b""
    params = bytes(4)
    if op == 1:
        bright, dim, idle = (int(form[k]) for k in ("bright", "dim", "idle"))
        if not (1 <= bright <= 100 and 0 <= dim <= bright and 0 <= idle <= 3600):
            raise ValueError("Invalid backlight settings")
        params = struct.pack("<BBH", bright, dim, idle)
    if op == 4:
        payload = bundle(form["name"], base64.b64decode(form["room"], validate=True),
                         base64.b64decode(form["attack"], validate=True))
        params = struct.pack("<I", len(payload))
    if op == 5:
        payload = base64.b64decode(form["art"], validate=True)
        art_pack.validate(payload)
        params = struct.pack("<I", len(payload))
    nonce = secrets.token_bytes(16)
    header = nonce + bytes((op, slot, 1, seat)) + params + hashlib.sha256(payload).digest()
    with socket.create_connection((ip, 8749), timeout=600 if op in (5, 6) else 30) as sock, sock.makefile("rb") as stream:
        challenge = stream.read(16)
        if len(challenge) != 16:
            raise OSError("No challenge")
        envelope = header + sign(key, challenge + header)
        if op == 5:
            # Allow the board to open its staging file, then pace SD writes.
            sock.sendall(envelope)
            time.sleep(0.35)
            for start in range(0, len(payload), 4096):
                sock.sendall(payload[start:start + 4096])
                time.sleep(0.05)
        else:
            sock.sendall(envelope + payload)
        reply = stream.read(600)
    if len(reply) < 33 or not hmac.compare_digest(sign(key, nonce + reply[:-32]), reply[-32:]):
        raise OSError("Unauthenticated reply")
    return json.loads(reply[:-32])


class Console(BaseHTTPRequestHandler):
    def respond(self, status, data, mime="application/json"):
        self.send_response(status)
        self.send_header("Content-Type", mime + "; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Security-Policy", "default-src 'none'; script-src 'unsafe-inline'; "
                         "style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path != "/" or self.headers.get("Host") != self.server.host:
            return self.send_error(404)
        self.respond(200, Path(__file__).with_name("lcd_console.html").read_bytes(), "text/html")

    def do_POST(self):
        s = self.server
        if (self.path != "/" or self.headers.get("Host") != s.host or
                self.headers.get("Origin") != "http://" + s.host or
                not secrets.compare_digest(self.headers.get("Authorization", "").encode(),
                                           s.token.encode())):
            return self.send_error(403)
        try:
            length = int(self.headers["Content-Length"])
            if not 0 < length <= 4 * ((art_pack.LIMIT + 2) // 3) + 1024:
                raise ValueError("Request size")
            form = json.loads(self.rfile.read(length))
            result = command(*s.target, form)
            result["catalog"] = [b[:2] for b in bosses]
            self.respond(200, json.dumps(result).encode())
        except (ValueError, KeyError, TypeError, OSError) as exc:
            self.respond(400, json.dumps({"error": str(exc)}).encode())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("device", choices=["ant", "cat"])
    parser.add_argument("ip", type=ipaddress.IPv4Address)
    args = parser.parse_args()
    if not any(args.ip in ipaddress.ip_network(net) for net in
               ("10.0.0.0/8", "172.16.0.0/12", "192.168.0.0/16")):
        parser.error("Use the handheld's private LAN IPv4 address")
    secret = getpass.getpass("Device OTA key (hidden): ")
    if not re.fullmatch("[0-9a-f]{64}", secret):
        parser.error("Expected 64 lowercase hex characters")
    with HTTPServer(("127.0.0.1", 0), Console) as server:
        server.host = "127.0.0.1:%d" % server.server_port
        server.token = secrets.token_urlsafe(32)
        server.target = str(args.ip), (1 if args.device == "ant" else 2), sign(
            secret.encode(), b"Goblin-LCD-admin-v1")
        del secret
        print("Opening private console. Ctrl+C closes access.")
        webbrowser.open("http://" + server.host + "/#" + server.token)
        server.serve_forever()


if __name__ == "__main__":
    main()

