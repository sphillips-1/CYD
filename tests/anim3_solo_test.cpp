
#include <assert.h>
#include "local_tribe.h"
#include "animation_fixture.h"
#include "anim3_solo.h"
int main(){
  loadAnimation();
  using namespace clearing;
  count=1;
  for(int id=0;id<18;id++){
    localCamp::game.scouts[4]=40+id;
    for(int side=0;side<2;side++)for(int t=0;t<54;t++){
      life::frame=108-5*13+t;
      auto &w=walkers[0];
      w={clips[id].frames[0],(side?258:62)-halfScout,150,bool(side),5,life::Work,0};
      anim3::prepare(true);
      bool active=anim3::jobs[id]!=anim3::Patrol && t<24;
      assert((anim3::poses[0].id==id)==active);
      int ink=0;
      for(int y=0;y<240;y++){
        uint16_t row[322]={};
        paint(row+1,y,anim3::paint);
        assert(!row[0] && !row[321]);
        for(auto pixel:row)ink+=pixel!=0;
      }
      assert(ink>50);
    }
  }
  constexpr decltype(life::Eat) states[]={life::Eat,life::Sleep,life::Rest,life::Inspect};
  for(auto a:states){
    walkers[0].act=a;
    life::frame=43;
    localCamp::game.scouts[4]=49;
    anim3::prepare(true);
    assert(anim3::poses[0].id<0);
  }
  walkers[0].act=life::Work;
  source=5;
  anim3::prepare(true);
  assert(anim3::poses[0].id<0);
  source=-1;
  anim3::prepare(false);
  assert(anim3::poses[0].id<0);
  localCamp::game.scouts[4]=tribe::baseGoblin;
  walkers[0]={clips[1].frames[0],62-halfScout,150,false,5,life::Work,0};
  life::frame=43;
  for(int role=0;role<4;role++){
    localCamp::training.role[4]=role+1;
    anim3::prepare(true);
    assert(anim3::poses[0].id==1); // Orc artwork until graduation
    assert(anim3::poses[0].job==(role==tribe::Ranger?anim3::Target:
           role==tribe::Mage?anim3::Cast:anim3::Drill));
  }
}


