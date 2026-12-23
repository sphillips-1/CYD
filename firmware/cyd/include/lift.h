#pragma once
#include <stdint.h>
struct Lift {
  int x=0,y=0,z=0;
  unsigned hits=0;
  bool ready=false;
  bool sample(int a,int b,int c){
    // 8192 counts/g. Track slow drift but hold the baseline during a lift.
    if(!ready){x=a;y=b;z=c;ready=true;return false;}
    int dx=a-x,dy=b-y,dz=c-z;
    if(int64_t(dx)*dx+int64_t(dy)*dy+int64_t(dz)*dz>1400*1400)
      return ++hits>=2;
    hits=0;x+=dx/16;y+=dy/16;z+=dz/16;
    return false;
  }
};
