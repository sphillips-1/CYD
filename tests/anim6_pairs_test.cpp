#include <assert.h>
#include "../firmware/cyd/include/local_tribe.h"
#include "animation_fixture.h"
#include "camp_interlude.h"
#include "anim3_solo.h"
#include "anim6_clips.h"
int main(){
  loadAnimation();
  using namespace interlude;
  life::leader=life::Wander;
  localCamp::game.scouts[2]=45;
  clearing::count=1;
  auto &w=clearing::walkers[0];
  int x,y;
  for(int k=0;k<4;k++){
    uint32_t opening=12000+k*60000;
    for(int i=0;i<=40;i++){
      x=160;y=187;
      w={nullptr,15,150,false,3,life::Work,0};
      prepare(opening+i*120,true,x,y);
      if(i==40){
        assert(scene==Quiet && x==160 && w.left==15);
        continue;
      }
      assert(scene==Paired && anim6::slot==3 && anim6::kind==k);
      if(i>=6 && i<34)assert(x<160 && w.left+clearing::halfScout>160 && w.mirrored);
      uint16_t row[322]={};
      anim3::prepare(false);
      for(int h=0;h<240;h++){
        if(i>=6 && i<34){
          for(int id=40;id<=57;id++){
            localCamp::game.scouts[2]=id;
            bool drawn=anim6::scout(row+1,h,0);
            if(k==anim6::Drill || (k==anim6::Visit && id==45))assert(drawn);
            if(k==anim6::Chat)assert(!drawn);
          }
          localCamp::game.scouts[2]=45;
        }
        paint(row+1,h);
      }
      assert(!row[0] && !row[321]);
    }
  }
  for(int i=0;i<3;i++){
    uint32_t now=252000+i*60000;
    w.slot=3;w.act=life::Work;
    touched=0;
    prepare(now,true,x,y);
    assert(scene==Paired);
    if(i==0)w.act=life::Eat;
    if(i==1)w.slot=1;
    prepare(now+120,i!=2,x,y);
    assert(scene==Quiet);
    w.act=life::Work;w.slot=3;
    prepare(now+240,true,x,y);
    assert(scene==Quiet);
  }
}
