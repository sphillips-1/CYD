#pragma once
#include <time.h>
namespace life {
enum Activity { Sleep, Wake, Eat, Work, Rest, Wander, Chat, Play, Trick, Seasonal, Inspect };
const char *verbs[]={"Sleeping","Waking","Eating","Working","Relaxing","Exploring","Chatting","Playing","Pranking","Foraging","Investigating"};
const char *seasonJobs[]={"Picking buds","Berry hunt","Raking leaves","Snowball fight"};
const char *finds[]={"Bluebell","Sunstone","Amber acorn","Ice crystal"};
const char *events[]={"","Shooting star","Visitor","Merchant","Odd tracks"};
const int px[]={18,38,299,160,278}, py[]={132,170,123,113,172};
const char *objects[]={"Tree","Rock","Bush","Bonfire","Pond"};
int season,hour,event,focus=-1,light,people;
uint32_t frame,stamp,seed;
bool found;
Activity leader;
int8_t bonds[66][66];
// Store each unordered pair once to keep the optional NVS record below one page.
int8_t history[66*65/2];
void transfer(bool load){
  int k=0;
  for(int i=1;i<66;i++)for(int j=0;j<i;j++){
    if(load)bonds[i][j]=bonds[j][i]=history[k];
    else history[k]=bonds[i][j];
    ++k;
  }
}
bool dirty;
uint32_t saved;
unsigned mix(unsigned v){
  v ^= v>>16; v*=0x7feb352dU; v^=v>>15; return v;
}
void tap(int index,uint32_t now){
  stamp=now; focus=index; found=mix(now+index)%4==0;
}
int hit(int x,int y){
  int best=401,id=-1;
  for(int i=0;i<5;i++){
    int d=(x-px[i])*(x-px[i])+(y-py[i])*(y-py[i]);
    if(d<best){best=d;id=i;}
  }
  return id;
}
constexpr bool bedtime(int h){return h>=20 || h<8;}
static_assert(!bedtime(19) && bedtime(20) && bedtime(23) && bedtime(0) &&
              bedtime(7) && !bedtime(8), "Local sleep hours");
Activity routine(int slot){
  if(bedtime(hour))return Sleep;
  if(hour==8)return Wake;
  int h=(hour+slot%3+23)%24;
  if(h==7||h==12||h==18)return Eat;
  if(focus>=0)return Inspect;
  if(h>=20)return Rest;
  unsigned roll=mix(seed+slot*991+frame/64)%10;
  if(h<12 && roll<7)return Work;
  if(roll<3)return Wander;
  if(roll<5)return Seasonal;
  if(roll<7)return people>1?Chat:Wander;
  return roll==7?Trick:Play;
}
void update(uint32_t now,int population){
  people=population; frame=now/120;
  if(now-stamp>=3500)focus=-1;
  // Unsynced devices start in spring. One minute per hour, seven days per season.
  unsigned day=now/1440000;
  hour=(9+now/60000)%24; season=day/7%4;
#ifdef ARDUINO
  time_t utc=time(nullptr);
  if(utc>1700000000){
    tm t={}; localtime_r(&utc,&t);
    hour=t.tm_hour; season=((t.tm_mon+10)%12)/3;
    day=utc/86400;
  }
  static bool loaded=false;
  if(!loaded){
    if(localCamp::storage.getBytesLength("friends1")==sizeof history &&
       localCamp::storage.getBytes("friends1",history,sizeof history)==sizeof history)transfer(true);
    loaded=true;
  }
  if(dirty && now-saved>=900000){
    saved=now;
    transfer(false);
    if(localCamp::storage.putBytes("friends1",history,sizeof history)==sizeof history)dirty=false;
  }
#endif
  seed=day*37+localCamp::game.leader*107;
  light=hour<6||hour>=20?2:hour<8||hour>=18?1:0;
  unsigned surprise=mix(seed+now/30000+231)%32;
  event=now%30000<9000 && surprise<4?surprise+1:0;
  if(event==1 && light!=2)event=4;
#ifdef ARDUINO
  auto &shop = localCamp::merchant;
  bool wasPresent = shop.present;
  shop.observe(now,event==3 && !localCamp::blocked && !localCamp::roster &&
               localCamp::game.phase==tribe::Home && !localCamp::occupied() && !localCamp::warning());
  if (shop.present != wasPresent) localCamp::lastSecond=UINT32_MAX;
#endif
  leader=routine(0);
}
int wave(int phase,int amplitude){
  int n=phase%(4*amplitude);
  return n<2*amplitude?n-amplitude:3*amplitude-n;
}
int shift(Activity a,int slot){
  if(a==Sleep||a==Rest)return 0;
  if(a==Inspect)return px[focus]<160?-18:18;
  if(a==Eat)return -18;
  return wave(frame+slot*9,a==Play?18:9);
}
int bounce(Activity a){
  return a==Play||a==Trick||a==Wake? -abs(wave(frame,3)):0;
}
}
