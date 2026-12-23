#include <assert.h>
#include "local_tribe.h"
namespace localCamp { tribe::Save game; bool blocked=false; }
constexpr int displayWidth=320,petTransparent=65535;
int max(int a,int b){return a>b?a:b;}
#include "clearing.h"

int main(){
  using namespace clearing;
  static uint16_t frames[2][walkH*walkW];
  clips[0]={frames,2};
  for(int i=0;i<7;i++)localCamp::game.scouts[i]=40;
  int last[66]={},seen[66]={},changes=0;
  int cx=160,cy=187;
  for(uint32_t now=0;now<81000;now+=100){
    bool hold=now>=7000 && now<12000;
    prepare(now,hold);
    assert(count==4);
    int old=cx;
    cx=(now/3000)%2?240:80;
    walk(cx,cy,-1,false);
    if(now)assert(abs(cx-old)<=8);
    bool visible[66]={};
    for(auto &w:walkers){
      int id=w.slot;
      visible[id]=true;
      if(seen[id])assert(abs(w.left-last[id])<=8);
      else if(now)assert(w.left<=-scoutWidth+8 || w.left>=displayWidth-8);
      last[id]=w.left;
      seen[id]=1;
      if(hold)assert(id<=4);
    }
    for(int i=1;i<=7;i++)if(seen[i]&&!visible[i]){
      assert(last[i]==-scoutWidth || last[i]==displayWidth);
      seen[i]=0;
      ++changes;
    }
    uint16_t line[322]={};
    line[0]=line[321]=123;
    for(int y=70;y<190;y++){
      paint(line+1,y);
      assert(line[0]==123 && line[321]==123);
    }
  }
  assert(changes>=8);
  prepare(200000);
  assert(stride<=11);
  cx=42;cy=120;
  walk(cx,cy,0,false);
  assert(cx==42 && cy==120);
}
