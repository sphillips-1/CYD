#pragma once
#include "art_animation.h"

namespace artPack {
constexpr uint8_t Animation=0, Room=5, Count=70;
constexpr uint32_t Limit=32UL<<20;
struct Header {
  char magic[4];
  uint32_t version, sizes[Count];
};
static_assert(sizeof(Header)==288,"GVA1 layout");
struct Record {
  uint32_t bank, version;
  uint8_t digest[32];
};
struct Selection { Record current, previous; };
Selection selected{};
Header running{};
bool ready, pending, fallback;
String path(unsigned bank){
  return String("/GVUpdates/art-")+campSeat+"-"+bank+".gva";
}
unsigned staging(){
  unsigned b=1;
  while(b==selected.current.bank || b==selected.previous.bank) ++b;
  return b;
}
bool inspect(File &f, Header &h){
  if(!f || f.size()>Limit || f.size()<=sizeof h || !f.seek(0) ||
     f.read((uint8_t*)&h,sizeof h)!=sizeof h || memcmp(h.magic,"GVA1",4) || !h.version)return false;
  constexpr uint32_t sheets[]={0,66*8*67*2,156*9*76*2,108*9*73*2,264*9*106*2};
  size_t remaining=f.size()-sizeof h;
  for(unsigned i=0;i<Count;i++){
    uint32_t n=h.sizes[i];
    if(n>remaining || (i && n && n!=(i<Room?sheets[i]:115200)))return false;
    remaining-=n;
  }
  return !remaining && (!h.sizes[0] || artAnimation::validate(f,sizeof h,h.sizes[0]));
}
bool verify(const Record &r, Header &h){
  if(!r.bank){h={};return !r.version;}
  File f=SD.open(path(r.bank));
  if(!inspect(f,h) || h.version!=r.version || !f.seek(0))return false;
  static uint8_t buf[4096];
  uint8_t digest[32];
  mbedtls_sha256_context ctx;
  mbedtls_sha256_init(&ctx);
  bool ok=!mbedtls_sha256_starts_ret(&ctx,0);
  for(size_t left=f.size();ok && left;){
    size_t n=min(left,sizeof buf);
    ok=f.read(buf,n)==n && !mbedtls_sha256_update_ret(&ctx,buf,n);
    left-=n;
    delay(1);
  }
  ok=ok && !mbedtls_sha256_finish_ret(&ctx,digest) && !memcmp(digest,r.digest,32);
  mbedtls_sha256_free(&ctx);
  return ok;
}
constexpr char key[]="art-v1";
void begin(){
  if(!packs::ready)return;
  auto &db=packs::db;
  if(db.isKey(key) && db.getBytes(key,&selected,sizeof selected)!=sizeof selected)return;
  if(selected.current.bank>3 || selected.previous.bank>3)return;
  Header h{};
  if(!verify(selected.current,h)){
    fallback=true;
    selected.current=selected.previous;
    if(!verify(selected.current,h))selected.current={},h={};
    selected.previous={};
  }
  running=h;
  ready=true;
}
bool commit(const Record &next){
  if(!ready || pending)return false;
  Selection s{next,selected.current};
  if(packs::db.putBytes(key,&s,sizeof s)!=sizeof s)return false;
  selected=s;
  pending=true;
  return true;
}
bool install(File &f,const uint8_t *digest){
  Header h{};
  if(!inspect(f,h))return false;
  Record next{staging(),h.version,{}};
  memcpy(next.digest,digest,32);
  return commit(next);
}
bool rollback(){
  Header h{};
  return ready && !pending && (selected.current.bank || selected.previous.bank) &&
         verify(selected.previous,h) && commit(selected.previous);
}
bool open(uint8_t slot, File &file, uint32_t &offset, uint32_t &length){
  if(slot>=Count || !running.sizes[slot])return false;
  uint32_t start=sizeof running;
  for(int i=0;i<slot;i++)start+=running.sizes[i];
  File f=SD.open(path(pending?selected.previous.bank:selected.current.bank));
  if(!f || f.size()<start+running.sizes[slot] || !f.seek(start))return false;
  file=f;
  offset=start;
  length=running.sizes[slot];
  return true;
}
}

