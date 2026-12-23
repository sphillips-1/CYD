#pragma once
#include <stdint.h>
#include <stdlib.h>

namespace care {
struct WalkHome {
  int x=0,y=0;
  uint32_t dropped=0, duration=0;
  void begin(int feetX,int feetY,uint32_t now,int targetX=160,int targetY=187){
    x=feetX; y=feetY; dropped=now;
    duration=600+24*(abs(x-targetX)+abs(y-targetY));
  }
  // Blend into the current routine so resuming it doesn't jump a frame.
  void position(int &homeX,int &homeY,uint32_t now){
    if(!duration)return;
    uint32_t elapsed=now-dropped;
    if(elapsed<600){homeX=x;homeY=y;return;}
    int t=elapsed-600;
    if(elapsed-600>=duration){duration=0;return;}
    int span=duration;
    int bend=12*(span-abs(2*t-span))/span;
    homeX=x+(homeX-x)*t/span+(x<160?bend:-bend);
    homeY=y+(homeY-y)*t/span-((t/160)%2)*2;
  }
};
struct Stroke {
  int distance=0;
  bool lift(int dx,int dy,uint32_t elapsed){
    int travel=abs(dx)+abs(dy);
    if(travel>distance)distance=travel;
    return distance>24 || (elapsed>420 && distance<9);
  }
  bool pet()const{return distance>=9;}
};
constexpr int flippedAt=80;
// Move both rows together. Keep the upper row clear of the screen edge.
inline int fallingFeet(int feet,int fall){
  int distance=feet-46;
  if(distance>104)distance=104;
  return feet-distance*fall/112;
}
// Map the whole bubble, including its tail, to the opposite edge of the clearing.
inline int bannerRow(int y,int height,bool flipped){
  int row=flipped?height-1-y:y;
  return row>=0 && row<40?row:-1;
}
// Inverse quarter turns about the torso, independent of transparent padding.
inline void rotate(int &x,int &y,int fall){
  int old=x;
  if(fall>=flippedAt){x=-x;y=-y;}
  else if(fall>=24){x=y;y=-old;}
}
enum Event : uint8_t { None, Pet, Lift, Drop, Berry, Soup, Nap, WakeUp, Swing, Dizzy, Tilt };
constexpr int buttonWidth=80;
inline Event menuAction(int x){
  const Event actions[]={Pet,Berry,Soup,None};
  return x>=0 && x<320?actions[x/buttonWidth]:None;
}
struct Memory { uint8_t love, last; };
struct Friend {
  Memory memory{};
  Event event=None;
  uint32_t since=0;
  bool favoriteSoup(int slot,int seat) const { return (slot+seat)%2; }
  void react(Event e,uint32_t now,int slot,int seat){
    event=e;
    since=now;
    if(e==Pet || e==Berry || e==Soup || e==Nap || e==Dizzy || e==Drop){
      memory.last=e;
      int reward=e==Pet?2:e==Nap?1:e==Soup||e==Berry?
        ((e==Soup)==favoriteSoup(slot,seat)?4:1):0;
      memory.love=memory.love+reward>100?100:memory.love+reward;
    }
  }
  void tick(uint32_t now){
    if(event==Nap && now-since>=24000) {event=WakeUp; since=now;}
    else if(event!=Nap && event!=Lift && now-since>=6000)event=None;
  }
  life::Activity behavior(life::Activity base,uint32_t now){
    tick(now);
    switch(event){
      case Nap:return life::Sleep;
      case WakeUp:return life::Wake;
      case Soup:case Berry:return life::Eat;
      case Dizzy:return life::Rest;
      case Pet:case Drop:case Lift:return life::Play;
      default:return base==life::Wander && memory.love>=20?life::Play:base;
    }
  }
};
struct Motion {
  int side=0, impulses=0, fall=0, speed=0;
  bool inverted=false;
  uint32_t first=0, shake=0;
  Event landscape(int x,int y,int z,uint32_t now){
    // LCD-2 landscape: right edge down gives positive X, upright gives positive Y.
    return sample(x,y,z,now);
  }
  // +/-4g, 8192 counts/g. Landscape right and up are positive.
  Event sample(int right,int up,int z,uint32_t now){
    if(now-first>650){first=now;impulses=0;}
    int magnitude=(right/64)*(right/64)+(up/64)*(up/64)+(z/64)*(z/64);
    if(magnitude>210*210 && !(impulses&1))++impulses;
    if(magnitude<155*155 && (impulses&1))++impulses;
    if(impulses>=5 && now-shake>1800){shake=now;impulses=0;return Dizzy;}
    bool old=inverted;
    // Enter only near upside down. Release before reaching either side.
    inverted=up<(old?-4000:-6100) &&
             (old ? -up>abs(right) : -up>2*abs(right));
    int before=side;
    side=right>4200?1:right< -4200?-1:0;
    if(inverted&&!old)return Swing;
    return side && !before && !inverted?Tilt:None;
  }
  void step(){
    speed+=inverted?5:-5;
    fall+=speed;
    if(fall>=112){fall=112; speed=-abs(speed)/3;}
    if(fall<=0){fall=0; speed=abs(speed)/3;}
  }
};
}
