#include <assert.h>
#include <stdint.h>
namespace life { enum Activity {Sleep,Wake,Eat,Rest,Wander,Play}; }
#include "camp_care.h"
int main(){
  using namespace care;
  const int rows[]={150,188};
  for(int feet : rows){
    assert(fallingFeet(feet,0)==feet);
    assert(fallingFeet(feet,24)<=feet-22);
    assert(fallingFeet(feet,80)<=feet-74);
    assert(fallingFeet(feet,112)==feet-104);
  }
  WalkHome walk;
  uint32_t start=UINT32_MAX-300;
  walk.begin(38,90,start);
  int x=160,y=187;
  walk.position(x,y,start+599);
  assert(x==38 && y==90);
  x=160;y=187;
  walk.position(x,y,start+600+walk.duration/2);
  assert(x>99 && x<160 && y>90 && y<187);
  walk.begin(282,190,5000);
  walk.position(x,y,5000);
  assert(x==282 && y==190);
  x=160;y=187;
  walk.position(x,y,5600+walk.duration/2);
  assert(x>160 && x<221);
  x=153;y=185;
  walk.position(x,y,5600+walk.duration);
  assert(x==153 && y==185 && !walk.duration);
  WalkHome scouts[2];
  scouts[0].begin(282,90,100,62,150);
  scouts[1].begin(38,190,200,258,188);
  x=62;y=150;
  scouts[0].position(x,y,300);
  assert(x==282 && y==90);
  x=258;y=188;
  scouts[1].position(x,y,300);
  assert(x==38 && y==190);
  assert(scouts[0].duration>scouts[1].duration);
  assert(menuAction(0)==Pet && menuAction(79)==Pet);
  assert(menuAction(80)==Berry && menuAction(159)==Berry);
  assert(menuAction(160)==Soup && menuAction(239)==Soup);
  assert(menuAction(240)==None && menuAction(319)==None);
  for(int y=0;y<196;y++){
    assert(bannerRow(y,196,false)==(y<40?y:-1));
    assert(bannerRow(y,196,true)==(y>=156?195-y:-1));
  }
  Stroke s;
  assert(!s.lift(0,0,50)&&!s.pet());
  assert(!s.lift(12,0,100)&&!s.lift(0,0,200)&&s.pet());
  assert(s.lift(32,0,300)&&Stroke{}.lift(0,0,450));
  x=10;y=0;
  rotate(x,y,45);
  assert(x==0&&y==-10);
  rotate(x,y,112);
  assert(x==0&&y==10);
  Friend f;
  f.react(Soup,0,0,1);
  assert(f.memory.love==4 && f.behavior(life::Rest,1)==life::Eat);
  f.react(Berry,2,0,1);
  assert(f.memory.love==5);
  f.react(Nap,100,0,1);
  assert(f.behavior(life::Play,200)==life::Sleep);
  assert(f.behavior(life::Rest,24100)==life::Wake);
  for(int i=0;i<60;i++)f.react(Pet,i,0,1);
  assert(f.memory.love==100 && f.behavior(life::Wander,7000)==life::Play);
  f.react(Dizzy,8000,0,1);
  assert(f.memory.love==100 && f.behavior(life::Play,8100)==life::Rest);
  Motion board;
  assert(board.landscape(0,8192,0,100)==None && !board.inverted);
  assert(board.landscape(8192,0,0,200)==Tilt && board.side==1 && !board.inverted);
  board.step();
  assert(board.fall==0);
  assert(board.landscape(5000,-6400,0,250)!=Swing && !board.inverted);
  assert(board.landscape(0,-8192,0,300)==Swing && board.inverted);
  for(int i=0;i<30;i++)board.step();
  assert(board.fall==112);
  board.landscape(0,8192,0,350);
  for(int i=0;i<30;i++)board.step();
  assert(!board.inverted && board.fall==0);
  board.landscape(-8192,0,0,400);
  assert(board.side==-1 && !board.inverted);
  Motion m;
  assert(m.sample(0,0,8192,100)==None);
  assert(m.sample(7000,0,0,200)==Tilt);
  assert(m.sample(0,-8192,0,300)==Swing);
  for(int i=0;i<30;i++)m.step();
  assert(m.fall==112);
  m.sample(0,8192,0,1500);
  for(int i=0;i<30;i++)m.step();
  assert(!m.fall);
  for(int i=0;i<4;i++)assert(m.sample(0,0,i%2?8000:20000,3000+i*60)==None);
  assert(m.sample(0,0,20000,3240)==Dizzy);
}
