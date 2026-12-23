#include <assert.h>
#include <stdio.h>
#include "../firmware/cyd/include/local_tribe.h"
#include "animation_fixture.h"
#include "camp_scene.h"
int main(){
  for(int hour=0;hour<24;hour++){
    life::hour=hour;
    for(int slot=0;slot<66;slot++){
      assert((life::routine(slot)==life::Sleep)==(hour<8 || hour>=20));
      if(hour==8)assert(life::routine(slot)==life::Wake);
    }
  }
  life::hour=0;
  loadAnimation();
  using namespace clearing;
  FILE *room=fopen("firmware/cyd/goblin_camp.bin","rb");
  if(!room)room=fopen("../firmware/cyd/goblin_camp.bin","rb");
  assert(room);
  assert(fread(life::art::data,1,sizeof life::art::data,room)==sizeof life::art::data);
  assert(fgetc(room)==EOF);
  fclose(room);
  uint16_t a[320], b[320];
  bool animated=false;
  for(int y=76;y<136;y++){
    life::frame=0;
    life::landscape(a,y);
    life::frame=8;
    life::landscape(b,y);
    for(int x=143;x<178;x++)animated |= a[x]!=b[x];
  }
  assert(animated);
  for(int lighting=0;lighting<3;lighting++){
    life::light=lighting;
    life::landscape(a,life::py[4]);
    int pond=a[life::px[4]];
    assert((pond&31)>(pond>>11) && 2*(pond&31)>((pond>>5)&63));
  }
  life::light=0;
  // The old lightning frame must leave the background unchanged.
  life::frame=47;
  life::landscape(a,12);
  life::effects(a,12);
  life::frame=48;
  life::landscape(b,12);
  life::effects(b,12);
  for(int x=0;x<320;x++)assert(a[x]==b[x]);
  auto &game = localCamp::game;
  static_assert(sizeof(clips)/sizeof(*clips) == sizeof(tribe::classes)/sizeof(*tribe::classes), "class coverage");
  for (int n = 0; n <= tribe::slots; ++n) {
    if (n) game.scouts[n-1] = 40 + (n-1)%18;
    bool seen[tribe::slots+1]={};
    int cx=160,cy=187;
    for (int t = 0; t < 720000; t += 120) {
      prepare(t);
      assert(count == (n < capacity ? n : capacity));
      int first = n > capacity ? rotation % n : 0;
      int wrapped = max(0, first + count - n);
      for (int i = 0; i < count; ++i) {
        auto w = walkers[i];
        assert(w.left >= 0 && w.left + scoutWidth <= displayWidth);
        assert(w.feet <= 196 && w.feet - scoutHeight >= 52);
        int rank = i < wrapped ? i : first + i - wrapped;
        assert(w.slot==rank+1);
        seen[w.slot]=true;
        auto clip = clips[rank % 18];
        bool found = false;
        for (int j = 0; j < clip.count; ++j) found |= w.pixels == clip.frames[j];
        assert(found);
      }
      clearing::walk(cx,cy,-1,false);
    }
    for(int slot=1;slot<=n;slot++)assert(seen[slot]);
  }
  using namespace life;
  uint16_t line[322]={};
  // A scout's visible source pixel should cover a complete 2x2 square.
  count=1;
  walkers[0]={clips[0].frames[0],0,188,false,Work};
  int pixel=0;
  while(pixel<walkH*walkW && walkers[0].pixels[pixel]==petTransparent)++pixel;
  assert(pixel<walkH*walkW);
  for(int dy=0;dy<2;dy++){
    paint(line+1,188-scoutHeight+2*(pixel/walkW)+dy);
    int x=1+2*(pixel%walkW);
    assert(line[x]==walkers[0].pixels[pixel] && line[x+1]==line[x]);
  }
  int seasonMask=0, eventsMask=0, actions=0;
  for(uint32_t t=0;t<42000000;t+=4000){
    prepare(t);
    seasonMask |= 1<<season;
    eventsMask |= 1<<event;
    actions |= 1<<leader;
    // Only the scouts whose daytime routines run ahead reach Rest before bedtime.
    for(int i=0;i<count;i++) actions |= 1<<walkers[i].act;
    int y=(t/4000)%196;
    landscape(line+1,y);
    paint(line+1,y);
    effects(line+1,y);
    assert(!line[0] && !line[321]);
  }
  assert(seasonMask==15 && eventsMask==31);
  assert(actions==(1<<Inspect)-1);
  for(int i=0;i<5;i++){
    assert(hit(px[i],py[i])==i);
    tap(i,0);
    prepare(0);
    assert(focus==i);
    prepare(3500);
    assert(focus==-1);
  }
  assert(dirty);
  for(int a=0;a<66;a++)for(int b=0;b<66;b++)assert(bonds[a][b]==bonds[b][a]);
  bonds[65][0]=bonds[0][65]=-3;
  bonds[64][65]=bonds[65][64]=7;
  transfer(false);
  bonds[65][0]=bonds[64][65]=0;
  transfer(true);
  assert(bonds[65][0]==-3 && bonds[64][65]==7);
  // The same resting frame must keep its proportions during automatic sleep.
  assert(count>0);
  count=1;
  for(int y=0;y<196;y++){
    uint16_t awake[320]={}, asleep[320]={};
    walkers[0].act=life::Rest;
    paint(awake,y);
    walkers[0].act=life::Sleep;
    paint(asleep,y);
    for(int x=0;x<320;x++)assert(awake[x]==asleep[x]);
  }
  prepare(7999);
  int held=walkers[0].slot;
  prepare(8100,true);
  assert(walkers[0].slot==held);
  prepare(8200);
  assert(walkers[0].slot==held);
  int cx=160,cy=187;
  for(int t=8300;t<20500 && walkers[0].slot==held;t+=100){
    prepare(t);
    clearing::walk(cx,cy,-1,false);
  }
  assert(walkers[0].slot!=held);
  count=1;
  auto &scout=walkers[0];
  scout.feet=110;
  scout.left=0;
  int opaque=0;
  for(int y=0;y<196;y++){
    uint16_t upright[320]={}, inverted[320]={};
    scout.fall=0;
    paint(upright,y);
    scout.fall=112;
    paint(inverted,2*(scout.feet-21)-y);
    for(int x=1;x<scoutWidth;x++){
      assert(upright[x]==inverted[scoutWidth-x]);
      opaque+=upright[x]!=0;
    }
    uint16_t edge[322]={};
    scout.fall=24;
    paint(edge+1,y);
    assert(!edge[0] && !edge[321]);
  }
  assert(opaque);
  game.phase = tribe::Journey;
  prepare(0);
  assert(!count);
  game.phase = tribe::Home;
  for (auto &id : game.scouts) id |= tribe::lost;
  prepare(0);
  assert(!count);
}

