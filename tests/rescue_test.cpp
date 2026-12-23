#include "animation_fixture.h"
#include "rescue.h"
#include "rescue_scene.h"
struct View {
  char room[32],enemy[32];
  bool returning,rescue;
  int party,progress,freeStep;
};
void preview(const danger::Event &event,const tribe::Save &game){
  auto room=fopen(".pio/cyd-sd-v1/GoblinCamp/dungeon/chainbone-room.rgb565","rb");
  auto foe=fopen(".pio/cyd-sd-v1/GoblinCamp/tiny-rpg-enemies/Demon D-attack.rgb565","rb");
  auto output=fopen(".pio/rescue-preview.raw","wb");
  assert(room && foe && output);
  fseek(foe,0,SEEK_END);
  int width=ftell(foe)/200;
  for(int y=0;y<168;y++){
    uint16_t line[320]={};
    fseek(room,2*((75+y/2)*320+128),SEEK_SET);
    for(int x=0;x<160;x++){
      int hi=fgetc(room),lo=fgetc(room);
      line[x*2]=line[x*2+1]=(hi<<8)|lo;
    }
    if(y>=30 && y<162){
      for(int x=0;x<80;x++){
        fseek(foe,2*((14+((y/2-15)/2)*64/40)*width+87-(x/2)*64/40),SEEK_SET);
        int hi=fgetc(foe),lo=fgetc(foe);
        if((hi<<8|lo)!=0xf81f)line[140+2*x]=line[141+2*x]=(hi<<8)|lo;
      }
    }
    rescue::paint(line,y,13,0,event,game);
    fwrite(line,2,320,output);
  }
  fclose(output);fclose(room);fclose(foe);
}
int main(){
  loadAnimation();
  tribe::Save game;
  game.leader=1;
  for(int i=0;i<6;i++)game.scouts[i]=40+i%3;
  auto original=game.digest();
  danger::Event ev;
  ev.phase=danger::Rescue;
  for(int i=0;i<3;i++)ev.slots[i]=2*i;
  for(int n=1;n<=3;n++){
    ev.count=n;
    for(int m=0;m<3;m++){
      ev.monster=m;
      for(int t=900;t>=0;t--){
        View v{};
        rescue::describe(v,ev,game,t);
        assert(v.returning==(t<=30));
        assert(v.party==(t<=30?7:7-n));
        assert(v.rescue==(t<=890 && t>30));
        assert(bool(*v.enemy)==(t<=890 && t>34));
        auto party=rescue::formation(game,ev,t);
        for(int j=0;j<6;j++)assert(bool(party.scouts[j])==(t<=30 || !ev.captured(j)));
        assert(v.progress==100*(900-t)/900);
      }
    }
    for(int step=0;step<=4;step++){
      int coils=0;
      for(int y=0;y<168;y++){
        uint16_t row[322]={};
        rescue::paint(row+1,y,13,step,ev,game);
        assert(!row[0] && !row[321]);
        for(auto c:row)coils+=c==0xff32;
      }
      assert(step<3?coils>=n*30:coils==0);
    }
  }
  preview(ev,game);
  assert(original==game.digest());
  puts("All rescue stages, monsters, party membership, ropes and save checks passed");
}
