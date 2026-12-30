#pragma once
#include "local_tribe.h"

namespace tribe {
// Independent NVS record. A role remains pending until the main save commits.
struct Training {
  static constexpr uint8_t duration = 60;
  uint32_t deadline[slots] = {};
  uint8_t role[slots] = {};  // zero means no training, otherwise Role + 1
  uint8_t left[slots] = {};
  uint16_t format = 1;
  uint32_t checksum = 0;

  uint32_t digest() const {
    uint32_t hash=2166136261u;
    auto bytes=reinterpret_cast<const uint8_t *>(this);
    for(size_t i=0;i<offsetof(Training,checksum);i++) hash=(hash^bytes[i])*16777619u;
    return hash;
  }
  bool valid() const {
    if(format!=1 || checksum!=digest()) return false;
    for(int i=0;i<slots;i++)
      if(role[i]>4 || left[i]>duration || (!role[i] && (left[i] || deadline[i]))) return false;
    return true;
  }
  bool start(const Save &save,int slot,uint8_t choice,uint32_t utc) {
    if(save.format!=roleSave || save.phase!=Home || slot<0 || slot>=slots ||
       save.scouts[slot]!=baseGoblin || role[slot] || !validRole(choice)) return false;
    role[slot]=choice+1;
    left[slot]=duration;
    deadline[slot]=utc ? utc+duration : 0;
    return true;
  }
  void clear(int i) { role[i]=left[i]=0; deadline[i]=0; }
  // Returns true when a checkpoint is due. UTC also accounts for powered-off
  // time when a synchronized clock is available.
  bool advance(uint32_t seconds,uint32_t utc) {
    bool checkpoint=false;
    for(int i=0;i<slots;i++){
      if(!role[i] || !left[i]) continue;
      unsigned before=left[i];
      left[i]=seconds>=before?0:before-seconds;
      if(utc){
        if(!deadline[i]) { deadline[i]=utc+left[i]; checkpoint=true; }
        else {
          uint32_t remaining=utc>=deadline[i]?0:deadline[i]-utc;
          if(remaining<left[i]) left[i]=remaining;
        }
      }
      if((before+9)/10 != (left[i]+9)/10) checkpoint=true;
    }
    return checkpoint;
  }
};
static_assert(sizeof(Training)==396,"Review training record layout");
}
