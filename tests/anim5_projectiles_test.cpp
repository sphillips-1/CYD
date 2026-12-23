#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include "anim5_projectiles.h"

static int rightmost(int id, bool alt, int age, int start=70, int target=244) {
  int right=-1;
  for (int y=0; y<168; ++y) {
    uint16_t pixels[322]={};
    anim5::draw(pixels+1,y,age,start,90,target,125,id,alt);
    assert(!pixels[0] && !pixels[321]);
    for(int x=right+1;x<320;++x) if(pixels[x+1]) right=x;
  }
  return right;
}

int main() {
  int ids[]={40,45,47,48,56};
  int primary[]={600,400,600,600,500}, alternate[]={900,400,600,500,700};
  for(int i=0;i<5;++i) for(int alt=0;alt<2;++alt) {
    int id=ids[i];
    assert(anim5::release(id,alt)==(alt?alternate:primary)[i]);
    int travel=alt && id==40 ? 160 : alt && id==56 ? 240 : 320;
    assert(rightmost(id,alt,-1)==-1);
    assert(rightmost(id,alt,0)<80);
    int midway=rightmost(id,alt,travel/2);
    assert(midway>=157 && midway<165);
    assert(rightmost(id,alt,travel)>244);
    assert(rightmost(id,alt,travel+180)==-1);
    rightmost(id,alt,0,0,319);
    rightmost(id,alt,travel,0,319);
  }
  assert(anim5::release(52,false)==-1);
  puts("Projectile timing, flight, impact and clipping passed");
}
