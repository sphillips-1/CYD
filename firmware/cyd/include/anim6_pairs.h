#pragma once
// Called after care has resolved the actual visible slots for this frame.
namespace anim6 {
enum Kind { Spar, Drill, Visit, Chat };
Kind kind;
int slot, tick, center;
unsigned nextKind;
uint32_t window, start;
bool claimed, finished;

bool prepare(uint32_t now,uint32_t opening,int &cx,int &cy){
  if(!claimed || window!=opening){
    claimed=true;
    window=opening;
    finished=false;
    slot=0;
  }
  if(finished)return false;
  if(!slot){
    // A rotating roster needs enough time to finish before the next page.
    if(now-opening>5000 || (localCamp::game.party()>5 && now%8000>3100))return false;
    for(int i=0;i<clearing::count;i++){
      auto &w=clearing::walkers[(i+nextKind)%clearing::count];
      if(w.slot && interlude::available(w.act) && !w.fall){
        slot=w.slot;
        if(nextKind%4!=Visit || localCamp::game.scouts[slot-1]==45)break;
      }
    }
    if(!slot)return false;
    kind=Kind(nextKind++%4);
    start=now;
  }
  tick=(now-start)/120;
  for(int i=0;i<clearing::count && tick<40;i++){
    auto &w=clearing::walkers[i];
    if(w.slot!=slot || !interlude::available(w.act) || w.fall)continue;
    int blend=min(6,min(tick,39-tick));
    int t=(tick-6)/7, beat=(tick-6)%7;
    int pulse=blend==6?3-abs(beat-3):0;
    int lead=0,guest=0;
    if(kind==Spar){
      lead=(t%2? -1:4)*pulse;
      guest=(t%2?4:-1)*pulse;
    }
    auto approach=[&](int &v,int target){v+=(target-v)*blend/6;};
    approach(cx,128+lead);
    approach(cy,174-(kind==Drill?2:kind==Chat && t%2?0:1)*pulse);
    approach(w.left,192-guest-clearing::halfScout);
    approach(w.feet,174-(kind==Drill?2:kind==Chat && !(t%2)?0:1)*pulse);
    w.mirrored=true;
    center=w.left+clearing::halfScout;
    if(blend==6){
      auto &clip=clearing::clips[tribe::artClass(localCamp::game.scouts[slot-1])-40];
      w.pixels=clip.frames[kind==Drill?beat%clip.count:0];
    }
    return true;
  }
  finished=true;
  slot=0;
  return false;
}

void paint(uint16_t *row,int y){
  if(tick<6 || tick>=34)return;
  int t=tick-6, beat=t%7;
  auto box=[&](int x,int top,int width,int height,uint16_t color){
    if(y>=top && y<top+height)
      for(int i=x;i<x+width;i++)if(unsigned(i)<320)row[i]=color;
  };
  if(kind==Chat){
    int x=(t/7)%2?center:128;
    box(x-10,110,20,11,0xffff);
    box(x-3,121,4,3,0xffff);
    for(int i=0;i<=beat/3;i++)box(x-6+i*5,114,3,3,0x2105);
  }else if(kind==Visit){
    for(int i=-1;i<=1;i++){
      int h=126-((t+7+i*3)%7)*3,x=128+i*13;
      box(x-4,h,10,2,0x77f2);box(x,h-4,2,10,0x77f2);
    }
  }else if(beat>=2 && beat<=4){
    int r=beat==3?8:4;
    for(int x=kind==Drill?145:160;x<=175;x+=30){
      box(x-r,151,2*r,2,0xff68);box(x,151-r,2,2*r,0xff68);
      box(x-1,150,4,4,0xffff);
    }
  }
}
}
