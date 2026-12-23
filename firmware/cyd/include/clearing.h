#include <stdlib.h>
#include "camp_life.h"
#include "camp_motion.h"
#include "camp_care.h"
namespace clearing {
constexpr int walkW=36, walkH=38;
struct Clip { const uint16_t (*frames)[walkH * walkW]; int count; };
static Clip clips[18];
constexpr int capacity=4;
// Most clips have 19 visible rows. Keep whole source pixels and foot anchors.
constexpr int scoutWidth = 2 * walkW, scoutHeight = 2 * walkH;
constexpr int leaderHeight = 42;
constexpr int halfScout = scoutWidth / 2;
struct Walker {
  const uint16_t *pixels;
  int left,feet;
  bool mirrored;
  int slot;
  life::Activity act;
  int fall;
};
Walker walkers[capacity];
int count,pal,partner,source=-1;
uint32_t lastFrame;
bool live;
campMotion::Position positions[66];
campMotion::Clock clock;
int stride,rotation,departing,exitX,lastTotal;
bool moving[capacity];
void prepare(uint32_t now,bool hold=false){
  using namespace life;
  lastFrame=now; count=0;
  live=!localCamp::blocked && localCamp::game.phase==tribe::Home;
  if(!live)return;
  int total=localCamp::game.party()-1;
  update(now,total+1);
  stride=clock.advance(now,hold);
  if(total!=lastTotal || total<=capacity){
    lastTotal=total;
    rotation=departing=0;
    clock.age=0;
  }
  if(hold)departing=0;
  // Change one lane only after its occupant has walked completely out.
  bool entering=false;
  if(departing && !hold && clock.age>=8000 && positions[departing].x==exitX){
    positions[departing].known=false;
    rotation=(rotation+1)%(total*capacity);
    departing=0;
    clock.age=0;
    entering=true;
  }
  int rank=0,slot=0;
  for(auto id:localCamp::game.scouts){
    ++slot;
    if(!id||(id&tribe::lost))continue;
    int offset=(rank++ + total-rotation%max(1,total))%total;
    if(offset>=capacity)continue;
    int lane=(rotation+offset)%capacity;
    if(offset==0 && clock.age>=6400 && !hold && !departing){
      departing=slot;
      exitX=positions[slot].x<displayWidth/2-halfScout?-scoutWidth:displayWidth;
    }
    if(entering && offset==capacity-1){
      positions[slot].x=exitX;
      positions[slot].y=lane<2?150:188;
      positions[slot].known=true;
    }
    Activity a=routine(slot);
    auto &clip=clips[id-40];
    int step=a==Sleep||a==Rest?0:frame+slot;
    int x=62+shift(a,slot);
    if(lane&1)x=320-x;
    if(a==Eat)x=58+(lane%2)*54;
    if(a==Inspect)x+=(px[focus]-x)/3;
    if(x<halfScout)x=halfScout;
    if(x>displayWidth-halfScout)x=displayWidth-halfScout;
    walkers[count++]={clip.frames[step%clip.count],x-halfScout,
      (lane<2?150:188)+bounce(a),x>160,slot,a,0};
  }
  // Pick a visible companion, favouring past friends but occasionally meeting others.
  source=-1; pal=partner=0;
  if(!count)return;
  int actor=(now/8000)%(count+1);
  auto action=actor?walkers[actor-1].act:leader;
  if(action!=Chat && action!=Play && action!=Trick && action!=Work)return;
  int from=actor?walkers[actor-1].slot:0;
  int best=-200;
  for(int i=0;i<=count;i++){
    if(i==actor)continue;
    int to=i?walkers[i-1].slot:0;
    auto other=i?walkers[i-1].act:leader;
    if(other==Sleep||other==Eat)continue;
    int score=bonds[from][to]+int(mix(now/8000+to)%5);
    if(score>best){best=score;pal=to;partner=i;}
  }
  if(best==-200)return;
  source=from;
  static uint32_t encounter=UINT32_MAX;
  if(encounter!=now/8000){
    encounter=now/8000;
    int v=bonds[from][pal]+(action==Trick?-4:1);
    bonds[from][pal]=bonds[pal][from]=v>8?8:v<-8?-8:v;
    dirty=true;
  }
  int center=actor?walkers[actor-1].left+halfScout:160+shift(leader,0);
  if(partner){
    Walker &w=walkers[partner-1];
    w.act=action;
    w.left=center-halfScout+(center<160?54:-54);
    w.mirrored=center<160;
  }else{
    leader=action;
    walkers[actor-1].left=160+shift(leader,0)-halfScout+(center<160?-58:58);
  }
}
// Apply after care, encounters and solo jobs have set all destinations.
void walk(int &cx,int &cy,int dragged,bool falling){
  positions[0].approach(cx,cy,stride,dragged==0 || falling);
  for(int i=0;i<count;i++){
    auto &w=walkers[i];
    auto &pos=positions[w.slot];
    int before=pos.x;
    bool leaving=w.slot==departing && dragged!=w.slot && !falling;
    if(leaving){
      w.left=exitX;
      w.feet=pos.y;
    }
    moving[i]=pos.approach(w.left,w.feet,stride,dragged==w.slot || falling) || leaving;
    if(moving[i]){
      if(w.left!=before)w.mirrored=w.left<before;
      auto &clip=clips[localCamp::game.scouts[w.slot-1]-40];
      w.pixels=clip.frames[(life::frame+w.slot)%clip.count];
    }
  }
}
void paint(uint16_t *row,int y,bool (*solo)(uint16_t*,int,int)=nullptr){
  for(int i=0;i<count;i++){
    auto &w=walkers[i];
    if(!moving[i] && solo && solo(row,y,i))continue;
    if(w.fall>=24){
      int pivot=w.feet-21;
      constexpr int reach=scoutHeight-21;
      if(y<pivot-halfScout || y>pivot+reach)continue;
      for(int dx=-reach;dx<=halfScout;dx++){
        int dest=w.left+halfScout+dx;
        if(dest<0 || dest>=displayWidth)continue;
        int u=dx,v=y-pivot;
        care::rotate(u,v,w.fall);
        u+=halfScout;v+=scoutHeight-21;
        if(u<0 || u>=scoutWidth || v<0 || v>=scoutHeight)continue;
        int col=w.mirrored?walkW-1-u/2:u/2;
        auto color=w.pixels[(v/2)*walkW+col];
        if(color!=petTransparent)row[dest]=color;
      }
      continue;
    }
    int dy = y - (w.feet - scoutHeight);
    if (dy < 0 || dy >= scoutHeight) continue;
    int sy = dy / 2;
    for(int x=0;x<walkW;x++){
      auto color=w.pixels[sy*walkW+(w.mirrored?walkW-1-x:x)];
      if(color!=petTransparent) {
        int dx = w.left + 2*x;
        if(unsigned(dx)<displayWidth)row[dx]=color;
        if(unsigned(dx+1)<displayWidth)row[dx+1]=color;
      }
    }
  }
}
}
