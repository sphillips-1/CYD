#pragma once
#include <stdint.h>

namespace nearby {
enum Mode : uint8_t { Lobby, AntVisits, CatVisits, Quest, Duel };
constexpr uint8_t finish = 90;
struct Packet {
  uint32_t nonce, echo, sequence, badges;
  uint8_t version, mode, step, reserved;
};
static_assert(sizeof(Packet)==20,"Review nearby wire layout");

// Each choice gets a new challenge. Neither animation can advance more
// than one beat past the other. No remote actor ever enters a tribe save.
struct Link {
  Packet out{}, peer{};
  uint32_t seen = 0, advanced = 0;
  bool paired = false;
  void open(uint32_t nonce, uint32_t badges, Mode mode=Lobby) {
    out = {nonce ? nonce : 1,0,0,badges,1,mode,0,0};
    peer = {};
    paired = false;
  }
  bool receive(Packet p, uint32_t now) {
    if (p.version!=1 || p.reserved || !p.nonce || p.mode>Duel ||
        p.step>finish || !p.sequence || (peer.nonce==p.nonce && p.sequence<=peer.sequence))
      return false;
    if (paired && (p.nonce!=peer.nonce || p.echo!=out.nonce || p.mode!=out.mode))
      return false;
    peer=p;
    out.echo=p.nonce;
    if(p.echo!=out.nonce) return false;
    seen=now;
    if(out.mode && out.mode==p.mode && !paired && p.step<=1) {
      paired=true;
      advanced=now;
    }
    return true;
  }
  bool live(uint32_t now) const {
    return peer.echo==out.nonce && now-seen<2400;
  }
  void tick(uint32_t now) {
    if(paired && live(now) && out.step<finish && out.step<=peer.step && now-advanced>=100) {
      ++out.step;
      advanced=now;
    }
  }
  uint32_t seed() const { return out.nonce ^ peer.nonce; }
  uint32_t reward() const {
    if(!paired || out.mode!=Quest || out.step<finish || peer.step<finish-1) return 0;
    return uint32_t(1) << (seed()%32);
  }
};
}
