#pragma once
#include <stdint.h>
#include <stdlib.h>

namespace campMotion {
// Coordinates are the rendered anchor, never the next activity's destination.
struct Position {
  int x=0,y=0;
  bool known=false;
  bool approach(int &tx,int &ty,int step,bool direct=false){
    if(known && !direct){
      int dx=tx-x,dy=ty-y;
      int distance=abs(dx)>abs(dy)?abs(dx):abs(dy);
      if(distance>step){
        tx=x+dx*step/distance;
        ty=y+dy*step/distance;
        x=tx;y=ty;
        return true;
      }
    }
    known=true;x=tx;y=ty;
    return false;
  }
};

struct Clock {
  uint32_t previous=0,age=0,remainder=0;
  int advance(uint32_t now,bool hold){
    uint32_t elapsed=now-previous;
    previous=now;
    if(elapsed>150)elapsed=150;
    if(!hold)age+=elapsed;
    remainder+=elapsed*72;
    int step=remainder/1000;
    remainder%=1000;
    return step;
  }
};
}
