#pragma once
namespace life {
namespace art {
#include "goblin_tiles.h"
#ifdef ARDUINO
extern const uint8_t data[] asm("_binary_goblin_camp_bin_start");
#else
uint8_t data[artBytes];
#endif

// One display row at a time. The first palette index is transparent.
struct Scanline {
  uint16_t *row;
  int y;
  void draw(const Tile &tile,int left,int top,int size,int index=0) const {
    if(y<top || y>=top+size)return;
    int side=tile.height;
    auto src=data+tile.pixels+(y-top)*side/size*tile.width+index*side;
    auto colors=data+tile.palette;
    for(int i=max(0,-left);i<size && left+i<320;i++){
      int p=2*src[size==side?i:i*side/size];
      if(p)row[left+i]=colors[p]|(colors[p+1]<<8);
    }
  }
};
}
uint16_t tint(uint16_t c){
  if(light==2)return ((c&0xe79c)>>2)+0x1069;
  if(light==1)return ((c&0xf7de)>>1)+(hour<8?0x61a5:0x7804);
  return c;
}
void landscape(uint16_t *row,int y){
  using namespace art;
  Scanline s{row,y};
  auto bar=[&](int x,int w,uint16_t c){
    for(int i=max(0,x);i<x+w&&i<320;i++)row[i]=c;
  };
  // Grass verge enclosing a worn path down the middle of the camp.
  int ty=y/32;
  for(int tx=0;tx<10;tx++){
    const Tile *tile=&spr_grass_188;
    if(tx>=1 && tx<=8 && ty>=1 && ty<=5){
      if(ty==1)tile=tx==1?&spr_mud_corner_tl:tx==8?&spr_mud_corner_tr:&spr_mud_top;
      else if(ty==5)tile=tx==1?&spr_mud_corner_bl:tx==8?&spr_mud_corner_br:&spr_mud_bottom;
      else tile=tx==1?&spr_mud_down_l:tx==8?&spr_mud_down_r:&spr_mud_1;
    }
    s.draw(*tile,tx*32,ty*32,32);
  }
  for(int x=0;x<320;x++){
    uint16_t c=row[x];
    if(((c>>5)&63)>(c>>11)*2){
      if(season==3)row[x]=0x9d55+((c&0xe79c)>>2);
      if(season==2)row[x]=0x91c0+((c&0xf7de)>>1);
    }
  }
  for(int x=-8;x<320;x+=42)s.draw(camp_fence,x,0,48);
  for(int x=0;x<320;x+=288){
    s.draw(spr_grass_3,x,42,26);
    s.draw(spr_grass_3,x,163,30);
  }
  s.draw(Goblin_Tent_1,112,1,96);
  if(people>=2)s.draw(Goblin_Tent_4,14,1,100);
  if(people>=3)s.draw(Goblin_Tent_3,204,1,100);
  if(people>=5)s.draw(wep_rack_1,248,53,48);
  if(people>=7)s.draw(Meat_Drying_Rack,22,57,60);
  if(people>=9)s.draw(War_Drum,80,62,36);
  if(people>=12)s.draw(Totem,281,14,52);
  s.draw(goblin_banner_1,85,12,48);
  s.draw(goblin_banner_2,184,12,48);
  s.draw(barrel,192,49,44);
  s.draw(mushroom_basket,93,64,40);
  s.draw(spr_rock,px[1]-16+(focus==1?wave(frame,2):0),py[1]-16,32);
  int tree=px[0]+(focus==0?wave(frame,3):0);
  int d=py[0]-y;
  if(d>=0&&d<27){
    bar(tree-4,9,0x18c2);
    bar(tree-3,6,0x61e4);
    bar(tree-2,2,0x9366);
  }
  const uint16_t canopy[]={0x75a7,0x5485,0xc3c4,0xb6bd};
  // Staggered leaf clusters with a dark rim and dappled highlights.
  auto crown=[&](int x,int h,int radius){
    int v=h-d;
    if(abs(v)>=radius)return;
    int w=radius-v*v/(radius+2);
    bar(x-w,2*w+1,0x18e2);
    for(int u=1-w;u<w;u++){
      uint16_t c=canopy[season];
      int shade=2*v+u+int(mix(97*x+u+37*y)%9);
      if(shade>7)c=((c&0xf7de)>>1)+0x0860;
      else if(shade<-7)c+=0x2102;
      if(x+u>=0 && x+u<320)row[x+u]=c;
    }
  };
  crown(tree,22,12);
  crown(tree-9,18,8);
  crown(tree+8,19,9);
  crown(tree,29,10);
  s.draw(spr_grass_3,tree-13,py[0]-12,17);
  s.draw(spr_grass_3,px[2]-16+(focus==2?wave(frame,3):0),py[2]-16,32);
  int water=abs(y-py[4]);
  if(water<10){
    int w=23-water*water/5+wave(y,2);
    bar(px[4]-w,2*w,0x2229);
    bar(px[4]-w+1,2*w-2,0x8b88);
    bar(px[4]-w+3,2*w-6,0x1152);
    if(water<8)bar(px[4]-w+5,2*w-10,0x249f);
    if(water==1)bar(px[4]-12+wave(frame/3,4),7,0x761f);
    if(water==4)bar(px[4]-6+wave(frame/2,5),10,0xbf3f);
  }
  s.draw(spr_rock,283,151,23);
  s.draw(spr_rock,252,171,16);
  if(event==4&&y>104&&y%6<3)bar(23+(y%12)+y-104,4,0x4183);
  for(int x=0;x<320;x++){
    // Cool reflections keep the pond blue even in warm sunrise/sunset light.
    if(light==1 && water<10 && abs(x-px[4])<24 && (row[x]&31)>=18)
      row[x]=((row[x]&0xf7de)>>1)+0x104a;
    else row[x]=tint(row[x]);
  }
  if(light && y>=70 && y<91){
    int w=4+(y-68)/4;
    bar(160-w,2*w,0xa2a3);
    bar(160-w+2,2*w-4,0xfce5);
  }
  s.draw(cooking_pot_1_strip9,px[3]-32,py[3]-42,64,(frame/2)%9);
  if(event==1&&y>=5&&y<20)bar((frame*5)%200+2*(y-5),5,0xffff);
  if(event==2||event==3){
    const auto &clip=clearing::clips[event==2?5:8];
    auto pixels=clip.frames[frame%clip.count];
    int sy=y-114+clearing::walkH;
    int age=clearing::lastFrame%30000;
    int travel=min(1600,min(age,9000-age));
    int x=320+(223+wave(frame,9)-320)*travel/1600;
    if(sy>=0 && sy<clearing::walkH){
      for(int i=0;i<clearing::walkW;i++){
        auto c=pixels[sy*clearing::walkW+(age<1600?clearing::walkW-1-i:i)];
        if(c!=petTransparent && x+i<320)row[x+i]=c;
      }
    }
    if(event==3)s.draw(barrel,x+15,87,30);
  }
}
void effects(uint16_t *row,int y){
  // Activity props beside the leader, kept above the feet and below the face.
  int x=160+shift(leader,0)+22;
  int d=179-y;
  if(leader==Eat && d>=0 && d<6){
    for(int i=-3-d;i<=3+d;i++)row[x+i]=d==5?0xff65:0xa306;
  }
  if(leader==Work && d>=0 && d<16){
    int ax=x+d*wave(frame,3)/6;
    row[ax]=row[ax+1]=0x8202;
    if(d>11)for(int i=-5;i<=5;i++)row[ax+i]=0xc638;
  }
  if(leader==Seasonal && abs(d-10-wave(frame,5))<=3)
    for(int i=-3;i<=3;i++)row[x+i]=season==3?0xffff:season==1?0xf907:season==0?0xfa1f:0xfc00;
  if(focus>=0){
    int r=6+frame%13;
    for(int x=max(0,px[focus]-r);x<=px[focus]+r&&x<320;x++){
      int a=x-px[focus],b=y-py[focus]+4;
      if(abs(a*a+b*b-r*r)<r*2)row[x]=found?0xffe0:0xffff;
    }
  }
}
}
