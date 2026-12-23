#pragma once
// Transient choreography. Use the final actor coordinates for both painting and taps.
namespace interlude {
enum Scene { Quiet, Chase, Dance, Roast, Stars, Story, Paired };
Scene scene=Quiet;
uint32_t touched;
int tick, x, feet;
bool wet;
bool available(life::Activity a){
  return a!=life::Sleep && a!=life::Wake && a!=life::Eat && a!=life::Inspect;
}
}
#include "anim6_pairs.h"
namespace interlude {
Scene choose(unsigned turn,int season,int light,bool precipitation,bool audience){
  if(precipitation)return audience?Story:Dance;
  if(light==2 && turn%2==0)return Stars;
  if(light || season==3)return turn%2 && audience?Story:Roast;
  return turn%2?Dance:Chase;
}
void prepare(uint32_t now,bool enabled,int &cx,int &cy){
  scene=Quiet;
  if(!enabled){touched=now;anim6::claimed=false;return;}
  uint32_t elapsed=now-touched;
  if(elapsed<12000 || !available(life::leader) || life::event || life::focus>=0){
    anim6::finished=true;
    return;
  }
  elapsed-=12000;
  if(elapsed%20000>=10000)return;
  tick=(elapsed%20000)/120;
  unsigned turn=elapsed/20000+life::seed;
  // Short local showers, shared by the scenery and scene selector.
  wet=life::mix(turn/3+life::seed)%6==0;
  bool audience=false;
  for(int i=0;i<clearing::count;i++)audience|=available(clearing::walkers[i].act);
  if(turn%3==0 && clearing::count && clearing::walkers[0].slot){
    if(anim6::prepare(now,now-elapsed%20000,cx,cy))scene=Paired;
    return;
  }
  scene=choose(turn,life::season,life::light,wet,audience);
  int blend=min(8,min(tick,83-tick));
  auto approach=[&](int &v,int target){v+=(target-v)*blend/8;};
  int hop=8-abs(life::wave(tick*2,8));
  approach(cx,scene==Chase?160+life::wave(tick*3,34):
              scene==Dance?160+life::wave(tick,8):scene==Stars?160:128);
  approach(cy,scene==Dance?186-hop:scene==Chase?183-hop/2:
              scene==Stars?182:158+(scene==Story?life::wave(tick,3):0));
  x=cx; feet=cy;
  for(int i=0;i<clearing::count;i++){
    auto &w=clearing::walkers[i];
    if(!available(w.act))continue;
    if(scene==Dance)w.feet-=((w.slot&1)?hop:8-hop)*blend/8;
    if(scene==Story || scene==Roast){
      const int seats[]={199,68,252,170};
      approach(w.left,seats[i]-clearing::halfScout);
      approach(w.feet,i==3?188:155+(scene==Story && tick%24>19?-5:0));
      w.mirrored=seats[i]>128;
    }
  }
}
void paint(uint16_t *row,int y){
  if(scene==Quiet)return;
  if(scene==Paired){anim6::paint(row,y);return;}
  auto dot=[&](int a,int b,int size,uint16_t color){
    if(y>=b && y<b+size)
      for(int i=a;i<a+size;i++)if(unsigned(i)<320)row[i]=color;
  };
  auto sparkle=[&](int a,int b,int r){
    for(int j=-r;j<=r;j++){
      dot(a+j,b,2,0xff6d);dot(a,b+j,2,0xff6d);
    }
    dot(a,b,2,0xffff);
  };
  if(wet){
    for(int i=0;i<18;i++){
      int a=(i*73+tick)%316,b=(i*41+tick*(life::season==3?2:6))%190;
      dot(a,b,2,0xc71f);
      if(life::season==3)dot(a+1,b+1,2,0xffff);
      else dot(a-1,b+2,2,0x867f);
    }
  }
  if(scene==Chase){
    int a=x+life::wave(tick*2+11,25),b=feet-56+life::wave(tick,7);
    for(int side=-1;side<=1;side+=2){
      int spread=2+abs(life::wave(tick*2,3));
      dot(a+side*spread-2,b-4,5,life::season==2?0xfb41:0xf9ba);
      dot(a+side*3-1,b+1,4,0xff86);
    }
    dot(a,b-2,2,0x2004);dot(a,b,2,0x2004);dot(a,b+2,2,0x2004);
  }else if(scene==Dance){
    for(int i=0;i<3;i++){
      int a=x-36+i*34,b=feet-40-(tick+i*11)%32;
      uint16_t c=i==1?0xff88:0x67ff;
      dot(a,b,5,c);dot(a+3,b-6,2,c);dot(a+3,b-4,2,c);
      dot(a+3,b-2,2,c);dot(a+5,b-6,3,c);
    }
  }else if(scene==Stars){
    for(int i=0;i<6;i++)sparkle(68+i*36,35+(i*37)%55,1+abs(life::wave(tick+i*5,3)));
    int a=40+tick*3;
    for(int i=1;i<=7;i++)dot(a-i*3,32+tick-i,2,0x95bf);
    sparkle(a,32+tick,4);
  }else{
    // A small fire ring with rising sparks and a pulsing two-tone flame.
    for(int i=-12;i<=12;i++){
      dot(160+i,162-abs(i)/4,3,0x6202);
      int h=16-abs(i)*2+life::wave(tick+i/3,3);
      if(y>=158-h && y<=158)row[160+i]=y>162-h/2?0xffcb:0xfa41;
    }
    dot(158+life::wave(tick,4),142-tick%13,2,0xff68);
    if(scene==Roast){
      int b=feet-16+life::wave(tick,4);
      for(int i=0;i<20;i++)dot(x+13+i,feet-13+(b-feet+13)*i/20,2,0x8203);
      dot(x+29,b-4,8,0xbb65);dot(x+30,b-4,6,tick<50?0xffff:0xff30);
    }else{
      int b=feet-65+life::wave(tick,3);
      dot(x+12,b+12,3,0xffff);dot(x+17,b+8,4,0xffff);
      // The teller conjures a floating ghost that blinks at the audience.
      int a=x+28+life::wave(tick,5);
      for(int i=-8;i<=8;i++)
        if(y>=b-9+i*i/12 && y<=b+6+(i&2))row[a+i]=0xdfff;
      if(tick%18>2){dot(a-4,b-3,3,0x20e7);dot(a+2,b-3,3,0x20e7);}
      dot(a-1,b+2,3,0x4129);
    }
  }
}
}
