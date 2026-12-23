#include "nearby.h"
#include <assert.h>
using namespace nearby;
int main(){
  for(int m=AntVisits;m<=Duel;++m){
    Link a,b;
    a.open(123,0,Mode(m));
    b.open(456,0,Mode(m));
    for(unsigned now=0;now<30000;now+=110){
      ++a.out.sequence;
      ++b.out.sequence;
      if(now%3) b.receive(a.out,now);
      if(now%7) a.receive(b.out,now);
      a.tick(now);
      b.tick(now);
      assert(a.out.step<=b.out.step+1 && b.out.step<=a.out.step+1);
      if(a.out.step<finish) assert(!a.reward());
    }
    assert(a.out.step==finish && b.out.step==finish);
    assert(a.seed()==b.seed() && a.reward()==b.reward());
    assert(bool(a.reward())==(m==Quest));
    assert(!a.receive(a.peer,32000));
    assert(!a.live(33000));
    Packet old=b.out;
    b.open(789,0);
    a.open(987,a.reward());
    assert(!a.receive(old,34000));
    ++a.out.sequence;
    b.receive(a.out,34100);
    ++b.out.sequence;
    assert(a.receive(b.out,34200));
    ++a.out.sequence;
    assert(b.receive(a.out,34300));
    assert((b.peer.badges|b.peer.badges)==a.out.badges);
    assert(!b.paired);
  }
}
