#include "camp_danger.h"
#include "animation_fixture.h"
#include "camp_scene.h"
namespace localCamp { danger::Event event; }
#include "danger_scene.h"
uint32_t roll(){return 2;}
void loadStrip(defense::Strip &strip,const char *path,int w,int h,int center,int bottom,int size){
  FILE *src=fopen(path,"rb");
  assert(src);
  fseek(src,0,SEEK_END);
  size_t n=ftell(src);
  rewind(src);
  auto bytes=(uint8_t*)malloc(n);
  assert(fread(bytes,1,n,src)==n);
  fclose(src);
  File f={bytes,n};
  assert(strip.load(f,n,w,h,center,bottom,size));
  free(bytes);
}
int main(){
  using namespace localCamp;
  game.leader=1;
  event.calendar(1,72000,1);
  event.start(game,roll);
  assert(event.phase==danger::Warning);
  game.scouts[0]=tribe::lost|40;
  for(int i=1;i<=6;i++)game.scouts[i]=40;
  auto before=game.digest();
  event.start(game,roll);
  assert(event.valid(game) && event.count==3 && !event.captured(0));
  auto saved=event;
  event.start(game,roll);
  assert(!memcmp(&saved,&event,sizeof event));
  loadAnimation();
  clearing::prepare(100,true);
  assert(clearing::count==4);
  loadStrip(defense::hero,".pio/cyd-sd-v1/GoblinCamp/tiny-rpg-roster/0-Attack.rgb565",156,76,75,76,60);
  loadStrip(defense::run,".pio/cyd-sd-v1/GoblinCamp/tiny-rpg-roster/0-Walking.rgb565",66,67,33,64,51);
  const char *names[]={"Minotaur","Flame Golem","Demon D"};
  for(int m=0;m<3;m++){
    char path[160];
    for(int attack=0;attack<2;attack++){
      snprintf(path,sizeof path,".pio/cyd-sd-v1/GoblinCamp/tiny-rpg-enemies/%s-%s.rgb565",names[m],attack?"attack":"idle");
      loadStrip(attack?defense::strike:defense::idle,path,100,100,56,58,20);
    }
    event.monster=m;
    for(int ms=0;ms<10000;ms+=67){
      uint16_t row[322]={};
      for(int y=0;y<196;y++){
        defense::paint(row+1,y,ms);
        assert(!row[0] && !row[321]);
      }
    }
  }
  event.finish();
  event.calendar(1,86399,1);
  assert(event.phase==danger::Quiet);
  event.calendar(2,0,1);
  assert(event.first>=7*3600 && event.second>event.first);
  event.calendar(2,event.first,1);
  assert(event.phase==danger::Warning);
  event.finish();
  event.calendar(2,event.first,1);
  assert(event.phase==danger::Warning && !event.first);
  assert(game.digest()==before);
  puts("Danger schedule, captures, roster and 3 scenes passed");
}
