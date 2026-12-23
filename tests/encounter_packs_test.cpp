#include <cassert>
#include <cstring>
#include <string>
#include <map>
#include "local_tribe.h"

constexpr unsigned campSeat=2;
using String=std::string;
String operator+(String s,unsigned n){return s+std::to_string(n);}
String operator+(String s,int n){return s+std::to_string(n);}
void strlcpy(char *out,const char *s,size_t n){
  assert(strlen(s)<n);
  strcpy(out,s);
}
struct File {
  String data;
  explicit operator bool()const{return !data.empty();}
  unsigned size(){return data.size();}
  unsigned read(uint8_t *dst,unsigned n){return data.copy((char*)dst,n);}
};
struct Card {
  std::map<String,String> files;
  File open(String path){return {files[path]};}
} SD;
struct Preferences {
  String record;
  bool fail=false;
  bool begin(const char*){return true;}
  bool isKey(const char*){return !record.empty();}
  unsigned getBytes(const char*,void *p,unsigned n){return record.copy((char*)p,n);}
  unsigned putBytes(const char*,void *p,unsigned n){
    if(fail)return 0;
    record.assign((char*)p,n);
    return n;
  }
};
#include "encounter_packs.h"

int main(){
  using namespace packs;
  assert(!validSize(frames) && validSize(frames+20000) && validSize(frames+320000));
  assert(!validSize(frames+1) && !validSize(frames+340000));
  char invalid[label]="OK\0extra";
  assert(!validName(invalid));
  begin();
  assert(ready && !open(0));
  String first="First";
  first.resize(frames+20000);
  SD.files[path(0,1)]=first;
  assert(selectBank(0,1,"First"));
  SD.files[path(0,2)]="partial";
  begin();
  assert(open(0).data==first && !open(1));
  db.fail=true;
  assert(!selectBank(0,2,"Second") && open(0).data==first);
  db.fail=false;
  String second="Second";
  second.resize(frames+40000);
  SD.files[path(0,2)]=second;
  assert(selectBank(0,2,"Second"));
  begin();
  assert(open(0).data==second && !strcmp(names[0],"Second"));
  SD.files[path(0,2)].resize(10);
  begin();
  assert(!open(0));
  assert(selectBank(0,0,"") && !open(0));
}
