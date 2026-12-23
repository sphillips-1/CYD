#pragma once
// One v1 encounter = padded display name, room, 1..16 attack frames.
// The original pack is read-only. Only a closed, read-back verified bank
// may become active. All SPI access stays on the display loop.
namespace packs {
constexpr unsigned label=24, roomBytes=320*180*2, frames=label+roomBytes;
bool validSize(unsigned n){
  return n>frames && n<=frames+320000 && (n-frames)%20000==0;
}
bool validName(const char *s){
  if(!s[0] || s[label-1])return false;
  bool end=false;
  for(unsigned i=0;i<label;i++){
    if(!s[i]) end=true;
    else if(end || s[i]<32 || s[i]>126)return false;
  }
  return true;
}
bool ready;
uint8_t banks[tribe::slots];
char names[tribe::slots][label];
Preferences db;
String path(int slot,int bank){
  return String("/GVUpdates/")+campSeat+"-"+tribe::bosses[slot].id+"-"+bank+".gv1";
}
File open(int slot){
  if(slot<0 || slot>=tribe::slots || !names[slot][0])return File();
  return SD.open(path(slot,banks[slot]));
}
void begin(){
  if(!db.begin(campSeat==1?"ant-packs":"cat-packs"))return;
  if(db.isKey("banks1") && db.getBytes("banks1",banks,sizeof banks)!=sizeof banks)return;
  for(int i=0;i<tribe::slots;i++){
    if(banks[i]>2)return;
    if(!banks[i])continue;
    File f=SD.open(path(i,banks[i]));
    if(!f || !validSize(f.size()) || f.read((uint8_t*)names[i],label)!=label ||
        !validName(names[i]))names[i][0]=0;
  }
  ready=true;
}
bool selectBank(int slot,int bank,const char *name){
  uint8_t next[sizeof banks];
  memcpy(next,banks,sizeof banks);
  next[slot]=bank;
  if(db.putBytes("banks1",next,sizeof next)!=sizeof next)return false;
  banks[slot]=bank;
  strlcpy(names[slot],name,label);
  return true;
}
}
