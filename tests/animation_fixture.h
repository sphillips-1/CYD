#pragma once
#include "art_card_fixture.h"
#include "dungeon_party.h"
#include "../firmware/cyd/.pio/animation_stills.h"
#define FILE_READ 0
constexpr int displayWidth=320;
int max(int a,int b){return a>b?a:b;}
int min(int a,int b){return a<b?a:b;}
#include "tribe_training.h"
namespace localCamp { tribe::Save game; tribe::Training training; bool blocked=false; }
#include "anim2_attacks.h"
#include "clearing.h"
#include "dungeon_scouts.h"

void loadAnimation(const char *path="firmware/cyd/.pio/test.gva"){
  boot();
  dungeonParty::bindAnimation();
  assert(petArt[0]==still && clearing::clips[0].frames==stillScout);
  FILE *src=fopen(path,"rb");
  assert(src);
  fseek(src,0,SEEK_END);
  size_t n=ftell(src);
  rewind(src);
  auto bytes=(uint8_t*)malloc(n);
  assert(fread(bytes,1,n,src)==n);
  fclose(src);
  File f=SD.files[1]={bytes,n};
  uint8_t x=0,digest[32];
  mbedtls_sha256_update_ret(&x,bytes,n);
  mbedtls_sha256_finish_ret(&x,digest);
  refuseAllocation=true;
  assert(!install(f,digest));
  refuseAllocation=false;
  bytes[288]^=1;
  assert(!install(f,digest));
  bytes[288]^=1;
  assert(install(f,digest));
  boot();
  anim2::begin();
  dungeonParty::bindAnimation();
  assert(artAnimation::active.ant && petArt[0]!=still);
  int count=0;
  for(int v:anim2::counts)count+=v;
  assert(count==30);
}
