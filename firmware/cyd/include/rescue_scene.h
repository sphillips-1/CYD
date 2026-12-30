#pragma once
namespace rescue {
// Reserve the right edge behind the enemy. Sample the actual captives' SD
// walk poses with a small breathing motion, leaving faces above the bindings.
void paint(uint16_t *row,int y,int tick,int step,const danger::Event &event,const tribe::Save &game){
  for(int i=0;i<event.count;i++){
    const int center=280+(i%2)*10-step*12;
    int feet=148-(event.count-1-i)*43+(tick/7+i)%2;
    int dy=feet-1-y;
    if(dy<0 || dy>=45)continue;
    auto &clip=clearing::clips[tribe::artClass(game.scouts[event.slots[i]])-40];
    int sy=37-dy*2/3;
    auto pixels=clip.frames[step>=3?tick%clip.count:0]+36*sy;
    for(int dx=-27;dx<27;dx++){
      auto c=pixels[35-(dx+27)*2/3];
      if(c!=petTransparent)row[center+dx]=c;
    }
    if(step>=3)continue;
    // Two coils, dark outlines, braided highlights and a side knot.
    int h=dy+step*4;
    for(int dx=-13;dx<=13;dx++){
      int d=h-(dx*dx/72);
      if(d>=8 && d<=14)
        row[center+dx]=(d==8 || d==11 || d==14)?0x4101:
                       ((dx+d+16)%4==0?0xb4a6:0xff32);
    }
    if(h>=8 && h<=14)
      for(int dx=7;dx<=13;dx++)
        row[center+dx]=(dx==7 || dx==13 || h==8 || h==14)?0x4101:0xe609;
  }
}
}
