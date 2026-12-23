#include <assert.h>
#include "../firmware/cyd/include/local_tribe.h"
#include "animation_fixture.h"
#include "camp_interlude.h"
int main(){
  loadAnimation();
  using namespace interlude;
  assert(choose(0,0,0,false,false)==Chase);
  assert(choose(1,1,0,false,false)==Dance);
  assert(choose(0,3,0,false,false)==Roast);
  assert(choose(0,3,2,false,false)==Stars);
  assert(choose(1,2,1,false,true)==Story);
  assert(choose(0,0,2,true,false)==Dance);
  int cx=160,cy=187;
  life::leader=life::Play;
  touched=UINT32_MAX-5000;
  prepare(touched+11999,true,cx,cy);
  assert(scene==Quiet);
  prepare(touched+12000,true,cx,cy);
  assert(scene!=Quiet);
  prepare(touched+22000,true,cx,cy);
  assert(scene==Quiet);
  prepare(40000,false,cx,cy);
  assert(touched==40000 && scene==Quiet);
  life::leader=life::Eat;
  prepare(53000,true,cx,cy);
  assert(scene==Quiet);
  life::leader=life::Sleep;
  prepare(53000,true,cx,cy);
  assert(scene==Quiet);
  life::leader=life::Wander;
  life::tap(3,52900);
  prepare(53000,true,cx,cy);
  assert(scene==Quiet);
  life::focus=-1;
  life::event=2;
  prepare(53000,true,cx,cy);
  assert(scene==Quiet);
  life::event=0;
  clearing::count=2;
  clearing::walkers[0].act=life::Sleep;
  clearing::walkers[1].act=life::Play;
  unsigned seen=0, painted=0;
  for(unsigned i=0;i<48;i++){
    life::light=i%3;
    life::season=i%4;
    for(unsigned ms=0;ms<10000;ms+=120){
      cx=160;cy=187;
      clearing::walkers[1].feet=150;
      prepare(touched+12000+i*20000+ms,true,cx,cy);
      assert(!clearing::walkers[0].feet);
      seen|=1u<<scene;
      uint16_t row[322]={};
      for(int y=0;y<240;y++)paint(row+1,y);
      assert(!row[0] && !row[321]);
      for(int col=1;col<=320;col++)if(row[col])painted|=1u<<scene;
    }
  }
  assert(seen==62 && painted==seen);
}
