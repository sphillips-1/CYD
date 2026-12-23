#include "../firmware/cyd/include/lift.h"
#include <assert.h>
int main(){
  Lift l;
  for(int i=0;i<100;i++)assert(!l.sample(i%2*250,8192,0));
  assert(!l.sample(5000,8192,0));
  assert(!l.sample(0,8192,0));
  assert(!l.sample(0,6000,4000));
  assert(l.sample(0,5800,4100));
}
