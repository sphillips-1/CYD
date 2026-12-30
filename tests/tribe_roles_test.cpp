#include "local_tribe.h"
#include <assert.h>
#include <stdio.h>
using namespace tribe;

int main(){
  Save old;
  old.leader=1;
  old.format=2;
  old.gold=321;
  for(int i=0;i<25;i++) old.scouts[i]=40+i%bosses[i].classCount;
  old.scouts[2]|=lost;
  old.scouts[20]|=lost;
  old.checksum=old.digest();
  assert(old.valid(1));
  Save s=old;
  s.phase=Journey;
  assert(!migrateRoles(s));
  s=old;
  assert(migrateRoles(s) && s.format==roleSave && s.gold==321);
  assert(s.party()==16 && s.scouts[2]==(lost|baseGoblin) &&
         s.scouts[20]==(lost|baseGoblin));
  assert(s.scouts[24]==0 && s.scouts[0]==baseGoblin);
  s.checksum=s.digest();
  assert(s.valid(1) && !s.valid(2));
  for(int r=0;r<4;r++){
    assert(train(s,4+r,r));
    assert(s.scouts[4+r]==roleClasses[r]);
  }
  assert(!train(s,2,Warrior) && !train(s,-1,Warrior) && !train(s,4,4));
  assert(!migrateRoles(s) && s.scouts[4]==roleClasses[0]);
  for(int i=0;i<4;i++){
    Save t;
    t.leader=2;
    t.format=roleSave;
    t.scouts[0]=baseGoblin;
    assert(train(t,0,i));
    t.checksum=t.digest();
    assert(t.valid(2)); // Roles can be chosen on any rescue floor.
  }
  Save fresh;
  fresh.leader=1;
  fresh.format=roleSave;
  assert(fresh.depart(0) && fresh.scouts[0]==(lost|baseGoblin));
  assert(fresh.advance() && fresh.advance() && fresh.advance());
  assert(fresh.scouts[0]==baseGoblin && fresh.format==roleSave);
  assert(train(fresh,0,Rogue));
  assert(fresh.depart(0) && fresh.advance(true));
  assert(fresh.scouts[0]==(lost|roleClasses[Rogue]));
  assert(fresh.depart(0) && fresh.advance() && fresh.advance() && fresh.advance());
  assert(fresh.scouts[0]==roleClasses[Rogue]);
  assert(artClass(baseGoblin)==41);
  puts("Tribe role migration, headcount, training and rescue recovery passed");
}
