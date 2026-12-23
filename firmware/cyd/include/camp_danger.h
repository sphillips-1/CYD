#pragma once
#include "local_tribe.h"

namespace danger {
enum Phase : uint8_t { Quiet, Warning, Attack, Missing, Rescue };
constexpr uint32_t rescueSeconds=900;
struct Event {
  uint32_t day=0, first=0, second=0, deadline=0;
  Phase phase=Warning;
  uint8_t monster=0, count=0, slots[3]={}, version=1, reserved=0;

  bool captured(int slot) const {
    for(int i=0;i<count;i++) if(slots[i]==slot) return true;
    return false;
  }
  bool valid(const tribe::Save &game) const {
    if(version!=1 || phase>Rescue || monster>=3 || count>3 ||
       ((phase>=Attack)!=(count!=0))) return false;
    for(int i=0;i<count;i++){
      if(slots[i]>=tribe::slots) return false;
      auto id=game.scouts[slots[i]];
      if(!id || (id&tribe::lost)) return false;
      for(int j=0;j<i;j++) if(slots[i]==slots[j]) return false;
    }
    return true;
  }
  // A first install gets one immediate warning, even before SNTP is available.
  void calendar(uint32_t today,uint32_t secondOfDay,uint32_t roll) {
    if(!today || today<day) return;
    if(today!=day){
      if(day){
        first=7*3600+1+(roll>>1)%((roll&1?6:13)*3600);
        second=roll&1 ? 14*3600+1+((roll>>9)%21600) : 0;
      }
      day=today;
    }
    if(phase==Quiet && first && secondOfDay>=first){
      first=second;
      second=0;
      phase=Warning;
    }
  }
  void start(const tribe::Save &game,uint32_t (*randomWord)()){
    if(phase!=Warning || game.phase!=tribe::Home || game.party()<2) return;
    uint8_t pool[tribe::slots];
    int n=0;
    for(int i=0;i<tribe::slots;i++)
      if(game.scouts[i] && !(game.scouts[i]&tribe::lost)) pool[n++]=i;
    count=1+randomWord()%(n<3?n:3);
    monster=randomWord()%3;
    for(int i=0;i<count;i++){
      int pick=randomWord()%n;
      slots[i]=pool[pick];
      pool[pick]=pool[--n];
    }
    phase=Attack;
  }
  void finish(){
    phase=Quiet;
    count=0;
    deadline=0;
  }
};
static_assert(sizeof(Event)==24,"Review danger1 layout");
}
