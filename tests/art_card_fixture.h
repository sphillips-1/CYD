#pragma once
// Host integration with simulated card and NVS. Digest stub checks byte changes only.
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
static bool refuseAllocation;
void *ps_malloc(size_t n){return refuseAllocation?nullptr:malloc(n);}
void delay(int){}
size_t min(size_t a,size_t b){return a<b?a:b;}
constexpr int campSeat=1;
struct String {
  int bank=0;
  String(const char*){}
  String operator+(unsigned b){bank=b;return *this;}
  String operator+(const char*){return *this;}
};
struct File {
  uint8_t *p=nullptr;
  size_t len=0,pos=0;
  operator bool()const{return p;}
  size_t size(){return len;}
  bool seek(size_t x){pos=x;return x<=len;}
  size_t read(uint8_t *dst,size_t n){
    if(pos+n>len)return 0;
    memcpy(dst,p+pos,n);pos+=n;return n;
  }
};
struct Card {
  File files[4], legacy;
  File open(const char*,int){return legacy;}
  File open(String path){return files[path.bank];}
} SD;
namespace packs {
bool ready=true;
struct DB {
  uint8_t state[128];
  bool stored=false,fail=false;
  bool isKey(const char*){return stored;}
  size_t getBytes(const char*,void *p,size_t n){memcpy(p,state,n);return n;}
  size_t putBytes(const char*,const void *p,size_t n){
    if(fail)return 0;
    assert(n<=sizeof state);stored=true;memcpy(state,p,n);return n;
  }
} db;
}
using mbedtls_sha256_context=uint8_t;
void mbedtls_sha256_init(uint8_t *p){*p=0;}
void mbedtls_sha256_free(uint8_t*){}
int mbedtls_sha256_starts_ret(uint8_t*,int){return 0;}
int mbedtls_sha256_update_ret(uint8_t *p,uint8_t *data,size_t n){
  while(n--)*p^=*data++;
  return 0;
}
int mbedtls_sha256_finish_ret(uint8_t *p,uint8_t *out){memset(out,*p,32);return 0;}
#include "../firmware/cyd/include/art_pack.h"
using namespace artPack;
void boot(){
  selected={};running={};ready=pending=fallback=false;
  begin();assert(ready);
}
