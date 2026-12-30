#include "tribe_training.h"
#include <assert.h>
#include <stdio.h>
using namespace tribe;

int main(){
  Save save;
  save.leader=1;
  save.format=roleSave;
  save.scouts[0]=save.scouts[1]=save.scouts[2]=baseGoblin;
  Training t;
  assert(t.start(save,0,Warrior,1000000000));
  assert(!t.start(save,0,Ranger,1000000000));
  assert(!t.start(save,3,Mage,0) && !t.start(save,-1,Mage,0));
  assert(!t.advance(9,1000000009) && t.left[0]==51);
  assert(t.advance(1,1000000010) && t.left[0]==50);
  assert(t.start(save,1,Mage,1000000010));
  assert(t.start(save,2,Rogue,0));
  t.checksum=t.digest();
  assert(t.valid());
  Training reboot=t;
  // A synchronized deadline credits time while powered off.
  assert(reboot.advance(0,1000000060));
  assert(reboot.left[0]==0 && reboot.left[1]==10);
  assert(reboot.left[2]==60 && reboot.deadline[2]==1000000120);
  assert(reboot.advance(10,1000000070) && reboot.left[1]==0 && reboot.left[2]==50);
  assert(train(save,0,reboot.role[0]-1));
  reboot.clear(0);
  assert(save.scouts[0]==roleClasses[Warrior]);
  assert(!reboot.start(save,0,Ranger,0));
  Training offline;
  assert(offline.start(save,1,Ranger,0));
  assert(offline.advance(20,0) && offline.left[1]==40);
  offline.checksum=offline.digest();
  assert(offline.valid());
  offline.role[1]=5;
  offline.checksum=offline.digest();
  assert(!offline.valid());
  puts("Concurrent training, checkpoints, deadlines and graduation passed");
}
