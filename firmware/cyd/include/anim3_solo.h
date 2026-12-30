#pragma once
// Home only. Borrow the cached battle strips without starting combat.
namespace anim3 {
enum Job { Target, Chop, Patrol, Drill, Bless, Cast, Conjure };
constexpr Job jobs[] = {
  Target, Chop, Patrol, Drill, Drill, Bless, Drill, Target, Cast,
  Chop, Patrol, Chop, Drill, Drill, Chop, Patrol, Conjure, Patrol
};
static_assert(sizeof(jobs)/sizeof(Job)==sizeof(tribe::classes)/sizeof(*tribe::classes),"Scout jobs");
struct Pose { int id, beat; Job job; };
Pose poses[clearing::capacity];

void prepare(bool enabled){
  using namespace clearing;
  for(int i=0;i<count;i++){
    poses[i]={-1,0,Patrol};
    auto &w=walkers[i];
    if(!enabled || w.fall || w.slot==source || (source>=0 && w.slot==pal) ||
       (w.act!=life::Work && w.act!=life::Wander))continue;
    int id=tribe::artClass(localCamp::game.scouts[w.slot-1])-40;
    if(unsigned(id)>=sizeof(jobs)/sizeof(Job))continue;
    int training=localCamp::training.role[w.slot-1];
    constexpr Job drills[]={Drill,Target,Cast,Drill};
    Job job=training && training<=4 ? drills[training-1] : jobs[id];
    int phase=(life::frame+w.slot*13)%54;
    if(job==Patrol){
      int step=(life::frame+9*w.slot)%36;
      w.mirrored=(step>=18) != (w.left+halfScout>160);
    }else if(phase<24){
      // Keep the prop planted for two repetitions, easing back onto the route.
      int blend=min(4,min(phase,23-phase));
      w.left+=( (w.mirrored?258:62)-halfScout-w.left)*blend/4;
      poses[i]={id,phase%12,job};
    }
  }
}

bool paint(uint16_t *row,int y,int i){
  if(!artAnimation::active.ant)return false;
  const auto pose=poses[i];
  if(pose.id<0)return false;
  const auto &w=clearing::walkers[i];
  int x=w.left+clearing::halfScout, d=w.mirrored?-1:1;
  int h=w.feet-1-y, t=pose.beat;
  auto span=[&](int a,int b,int height,int size,uint16_t color){
    if(h<height || h>=height+size)return;
    for(int j=a;j<=b;j++){
      int dest=x+j*d;
      if(unsigned(dest)<displayWidth)row[dest]=color;
    }
  };
  Job job=pose.job;
  if(job==Chop){
    span(25,43,0,14,0x6202); span(28,31,1,12,0x9b85);
    span(24,44,12,4,0xed30); span(30,38,13,2,0xba87);
    if(t>=5)span(36+t,38+t,16+(t-5)*(11-t),3,0xff68);
  }else if(job==Target || job==Drill){
    span(34,38,0,31,0x8203);
    if(job==Drill)span(27,45,20,5,0xed30);
    else {
      int v=abs(h-23);
      if(v<=10){
        int r=min(10,14-v);
        span(36-r,36+r,h,1,0xff97);
        if(v<=6)span(31,41,h,1,0xca24);
        if(v<=2)span(34,38,h,1,0xffff);
      }
    }
  }else{
    int a=27+life::wave(t,3), b=24+t*2;
    int r=2+min(t,11-t);
    uint16_t tint=job==Bless?0xff68:job==Cast?0x87ff:0xcaff;
    span(a-r,a+r,b,2,tint); span(a-1,a+1,b-r,2*r,tint);
    span(a-1,a+1,b-1,3,0xffff);
  }
  const auto &clip=dungeonParty::attacks[pose.id];
  int sy=clip.feet-h/2;
  if(h<0 || unsigned(sy)>=100)return true;
  int frame=min(9,t)*clip.frames/10;
  auto line=clip.pixels+clip.offsets[100*frame+sy];
  int first=*line>>8,last=*line&255;
  for(int sx=first;sx<last;sx++){
    auto pixel=line[1+sx-first];
    int dx=2*(sx-50);
    if(pixel!=petTransparent)span(dx,dx+1,h,1,pixel);
  }
  return true;
}
}
