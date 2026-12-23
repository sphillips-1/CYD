#pragma once
#include "camp_care.h"
#include "lift.h"
namespace care {
Friend friends[66];
Memory saved[66];
Motion motion;
Stroke stroke;
WalkHome walks[66];
int pickupX,pickupY;
uint8_t imu;
int selected=0, cx=160, cy=187, fingerX, fingerY, originX, originY;
bool down, dragging, menu, writable, dirty;
uint32_t start, changed, lastSample, lastTalk;
TFT_eSprite banner(&screen);
uint16_t *pixels;
bool show;
bool holdScouts(){
  if(down && selected)return true;
  for(int i=0;i<clearing::count;i++)
    if(walks[clearing::walkers[i].slot].duration)return true;
  return false;
}

bool readReg(uint8_t reg,uint8_t n){
  Wire.beginTransmission(imu);
  Wire.write(reg);
  return !Wire.endTransmission(false) && Wire.requestFrom(imu,n)==n;
}
bool writeReg(uint8_t reg,uint8_t value){
  Wire.beginTransmission(imu);
  Wire.write(reg); Wire.write(value);
  return !Wire.endTransmission();
}
void begin(){
  pixels=(uint16_t*)banner.createSprite(320,40);
  auto &db=localCamp::storage;
  writable=!db.isKey("care1") || (db.getBytesLength("care1")==sizeof saved &&
    db.getBytes("care1",saved,sizeof saved)==sizeof saved);
  if(writable)for(int i=0;i<66;i++)friends[i].memory=saved[i];
  for(uint8_t addr:{0x6a,0x6b}){
    imu=addr;
    if(readReg(0,1)&&Wire.read()==5&&writeReg(8,0)&&writeReg(2,0x40)&&
       writeReg(3,0x16)&&writeReg(8,1))break;
    imu=0;
  }
  Serial.printf("LCD-2 QMI8658 address 0x%02x (0 absent)\n",imu);
}
void react(Event e,uint32_t now){
  auto &f=friends[selected];
  f.react(e,now,selected,campSeat);
  lastTalk=now;
  if(memcmp(&saved[selected],&f.memory,sizeof(Memory))){
    saved[selected]=f.memory;
    dirty=true;changed=now;
  }
}
int axis(){
  int lo=Wire.read();
  return int16_t(lo|(Wire.read()<<8));
}
void poll(uint32_t now,bool active){
  static ::Lift lift;
  static uint32_t sampled;
  if(!dimmed.load()) lift=::Lift{};
  else if(imu && now-sampled>=80){
    sampled=now;
    if(readReg(0x35,6)){
      int x=axis(),y=axis(),z=axis();
      if(lift.sample(x,y,z)) wakeBacklight();
    }else lift=::Lift{};
  }
  if(dirty && writable && now-changed>=1500){
    changed=now;
    dirty=localCamp::storage.putBytes("care1",saved,sizeof saved)!=sizeof saved;
  }
  if(!active){
    if(dragging)friends[selected].event=None;
    menu=down=dragging=false;
    motion=Motion{};
    return;
  }
  if(!imu||now-lastSample<32)return;
  lastSample=now;
  if(!readReg(0x35,6)){imu=0;motion=Motion{};return;}
  int x=axis(),y=axis(),z=axis();
  Event e=motion.landscape(x,y,z,now);
  if(e!=None&&!down&&!menu && (e!=Tilt||now-lastTalk>3000)){
    selected=0;
    react(e,now);
  }
}
int contact(int x,int y,uint32_t now){
  if(!down){
    if(!menu){
      int hit=abs(x-cx)<=23 && abs(y-cy+21)<=25?0:-1;
      for(int i=0;i<clearing::count;i++){
        auto &w=clearing::walkers[i];
        if(abs(x-w.left-clearing::halfScout)<21&&abs(y-w.feet+20)<24){
          hit=w.slot;pickupX=w.left+clearing::halfScout;pickupY=w.feet;
        }
      }
      if(hit<0)return -1;
      selected=hit;
    }
    stroke=Stroke{};
    down=true;start=now;originX=x;originY=y;
  }
  fingerX=constrain(x,38,282);
  fingerY=constrain(y+12,90,190);
  if(!menu && !dragging && stroke.lift(x-originX,y-originY,now-start)){
    dragging=true;react(Lift,now);
  }
  return 16;
}
void release(uint32_t now){
  if(menu){
    if(originY<40){
      Event action=menuAction(originX);
      if(action!=None)react(action,now);
    }
    menu=false;
  }else if(dragging){
    if(selected)walks[selected].begin(fingerX,fingerY,now,pickupX,pickupY);
    else walks[0].begin(fingerX,fingerY,now);
    react(Drop,now);
  }
  else if(stroke.pet())react(Pet,now);
  else menu=true;
  down=dragging=false;
}
const char *speech(Friend &f,bool asleep,uint32_t now){
  if(asleep)return now/3000%2?"Zzz... flying pies!":"Zzz... giant berry!";
  switch(f.event){
    case Pet:return "<3 More scritches!";
    case Lift:return "!! I can fly!";
    case Drop:return "Boing! Again?";
    case Soup:case Berry:return (f.event==Soup)==f.favoriteSoup(selected,campSeat)?"<3 My favorite!":"Mmm, thanks!";
    case WakeUp:return "*yawn* Five more?";
    case Swing:return "Help! Sky floor!";
    case Tilt:return "Whoa! Slippery!";
    case Dizzy:return "@_@ Need a rest...";
    default:break;
  }
  if(now%16000>=4000)return nullptr;
  if(now/16000%3==1)return "I dig shovel jokes.";
  if(now/16000%3==2)return f.memory.last==Pet?"More pats, please?":
    f.memory.last==Dizzy?"Gentle today?":f.memory.love>=10?"<3 Missed you!":"Hug?";
  return f.favoriteSoup(selected,campSeat)?"Soup, please?":"Berries, please?";
}
void prepare(uint32_t now){
  motion.step();
  life::leader=friends[0].behavior(life::leader,now);
  cx=160+life::shift(life::leader,0)+motion.side*19;
  cy=187+life::bounce(life::leader)-motion.fall;
  if(dragging&&!selected){cx=fingerX;cy=fingerY;}
  else walks[0].position(cx,cy,now);
  bool visible=!selected, asleep=life::leader==life::Sleep;
  for(int i=0;i<clearing::count;i++){
    auto &w=clearing::walkers[i];
    w.act=friends[w.slot].behavior(w.act,now);
    if(w.slot==selected){visible=true;asleep=w.act==life::Sleep;}
    if(dragging && w.slot==selected){
      w.left=fingerX-clearing::halfScout;w.feet=fingerY;
    }else{
      w.fall=motion.fall;
      int center=w.left+clearing::halfScout;
      walks[w.slot].position(center,w.feet,now);
      w.feet=fallingFeet(w.feet,w.fall);
      w.left=constrain(center-clearing::halfScout,0,displayWidth-clearing::scoutWidth);
    }
  }
  if(!visible&&!menu&&!down){selected=0;asleep=life::leader==life::Sleep;}
  auto &f=friends[selected];
  auto line=speech(f,asleep,now);
  show=pixels&&(menu||line);
  if(!show)return;
  banner.fillSprite(0x2105);
  banner.setTextDatum(MC_DATUM);
  banner.setTextColor(0xff97);
  if(menu){
    const char *labels[]={"Pet","Berry","Soup","Back"};
    for(int i=0;i<4;i++){
      banner.drawRoundRect(i*buttonWidth,1,buttonWidth-1,38,6,0xad4a);
      banner.drawString(labels[i],buttonWidth/2+i*buttonWidth,20,2);
    }
  }else{
    banner.fillRoundRect(5,3,310,31,9,0xff97);
    banner.fillTriangle(145,33,160,39,165,33,0xff97);
    banner.setTextColor(0x2105);
    banner.drawString(line,160,18,2);
    if(f.event==Pet)for(int i=0;i<2;i++){
      int x=22+i*270,y=20-life::frame%7;
      banner.fillCircle(x-3,y,4,0xe92b);banner.fillCircle(x+3,y,4,0xe92b);
      banner.fillTriangle(x-7,y,x+7,y,x,y+9,0xe92b);
    }
  }
}
void overlay(uint16_t *row,int y){
  if(!clearing::live)return;
  if(show){
    const bool flipped=!menu && motion.fall>=flippedAt;
    const int sy=bannerRow(y,actionTop,flipped);
    if(sy>=0)for(int x=0;x<320;x++)
      row[x]=__builtin_bswap16(pixels[sy*320+(flipped?319-x:x)]);
  }
  if(motion.inverted&&motion.fall>=100&&y>=0){
    if(y>=40&&(!dragging||selected)&&y<cy-35)row[cx]=row[cx+1]=0xc509;
    for(int i=0;i<clearing::count;i++){
      auto &w=clearing::walkers[i];
      int x=w.left+clearing::halfScout;
      if(w.fall>=100 && y<w.feet-35 && (w.feet<75 || y>=40))row[x]=row[x+1]=0xc509;
    }
  }
}
}
