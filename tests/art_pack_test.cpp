#include "art_card_fixture.h"
uint8_t data[4][288+115200];
bool upload(unsigned version){
  unsigned b=staging();
  Header h{{'G','V','A','1'},version,{}};
  h.sizes[69]=115200;
  memcpy(data[b],&h,sizeof h);
  File f=SD.files[b]={data[b],sizeof data[b]};
  uint8_t x=0,digest[32];
  mbedtls_sha256_update_ret(&x,f.p,f.len);
  mbedtls_sha256_finish_ret(&x,digest);
  return install(f,digest);
}
int main(int argc,char **argv){
  if(argc==2){
    FILE *input=fopen(argv[1],"rb");
    assert(input);
    size_t bytes=fread(data[0],1,sizeof data[0],input);
    assert(feof(input) || fgetc(input)==EOF);
    fclose(input);
    File sample{data[0],bytes};
    Header layout{};
    assert(inspect(sample,layout) && layout.version==42 && layout.sizes[69]==115200);
    puts("Python GVA1 fixture accepted");
  }
  boot();assert(!rollback());
  assert(upload(7) && pending && !running.version && !rollback());
  boot();assert(running.version==7);
  packs::db.fail=true;assert(!upload(8));packs::db.fail=false;
  boot();assert(running.version==7 && upload(9));
  File f;uint32_t offset,n;
  assert(open(69,f,offset,n) && f.p==data[1] && offset==288 && n==115200);
  boot();assert(running.version==9 && staging()==3);
  SD.files[3]={data[3],100};
  boot();assert(running.version==9 && rollback());
  boot();assert(running.version==7 && rollback());
  data[2][300]^=1;
  boot();assert(fallback && running.version==7);
  Header h{};
  f=SD.files[1];f.len--;assert(!inspect(f,h));
  f=SD.files[1];f.p[3]='2';assert(!inspect(f,h));
  boot();assert(fallback && !running.version);
  puts("SD artwork bank tests passed");
}

