#include "local_tribe.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
using namespace tribe;

int main() {
  Save a, b;
  a.leader = 1;
  a.checksum = a.digest();
  assert(a.valid(1) && !a.valid(2));
  assert(newest(a,b,1) == 0 && newest(a,b,2) == -1);
  b = a;
  b.revision++;
  b.checksum = b.digest();
  assert(newest(a,b,1) == 1);
  b.scouts[3] ^= 1;
  assert(newest(a,b,1) == 0);
  b.checksum = b.digest();
  assert(!b.valid(1));
  b = a;
  b.format = 255;
  b.checksum = b.digest();
  assert(!b.valid(1));
  Save trial = a;
  assert(trial.depart(1) && trial.advance() && trial.advance(true) && !trial.gold);
  for (int roll=0; roll<11; ++roll) {
    trial = a;
    assert(trial.depart(1) && trial.advance() && !trial.gold);
    assert(trial.advance(false,roll) && trial.gold==15+roll && trial.format==2);
    trial.checksum = trial.digest();
    Save resumed = trial;
    assert(resumed.valid(1) && resumed.advance() && resumed.gold==15+roll);
  }
  Merchant shop;
  shop.observe(30000,true);
  shop.open=true;
  trial.phase=Home;
  assert(!shop.buy(trial,0));
  trial.gold=400;
  trial.scouts[1]=lost|41;
  for(int i=0;i<3;i++) {
    int count=trial.party();
    assert(shop.buy(trial,i) && trial.party()==count+1 && trial.scouts[1]==(lost|41));
    trial.checksum=trial.digest();
    assert(trial.valid(1));
    shop.open=false;
    shop.observe(31000,true);
    shop.open=true;
  }
  assert(!shop.buy(trial,0) && trial.gold==100);
  shop.open=false;
  shop.observe(60000,true);
  assert(shop.left==3 && !shop.buy(trial,0));
  shop.open=true;
  assert(shop.buy(trial,0) && !trial.gold);
  assert(a.next() == 0 && a.depart(2) && a.duration() == 90000);
  assert(a.advance(true) && a.party() == 1);
  assert(a.depart(0) && a.advance() && a.advance());
  assert(a.scouts[0] == 42 && !a.advance(true) && a.advance());
  assert(a.depart(0) && a.advance(true) && a.party() == 1);
  assert(a.depart(4) && a.advance() && a.advance() && a.advance());
  assert(a.scouts[0] == 42);
  for (int n = 2; n <= slots; ++n) {
    assert(a.party() == n);
    assert(a.depart(n) && !a.depart(n));
    assert(a.duration() == 90000u + 10000u * (n - 1));
    if (n == 4) assert(a.target == 5);
    assert(bosses[a.target].required <= n);
    for (int i = 0; i < slots; ++i) {
      assert(strlen(bosses[i].room) < 32 && strlen(bosses[i].enemy) < 32);
      if (!a.scouts[i] && bosses[i].required <= n)
        assert(bosses[i].required <= bosses[a.target].required);
      for (int j = 0; j < i; ++j) assert(strcmp(bosses[i].id, bosses[j].id));
    }
    for (int phase = Journey; phase <= Return; ++phase) {
      assert(a.phase == phase);
      if (phase == Battle) assert(a.duration() == 24000);
      if (phase == Return) assert(a.duration() == 15000);
      a.checksum = a.digest();
      memcpy(&b, &a, sizeof(a));
      assert(b.valid(1) && b.advance());
      a = b;
    }
    assert(!a.advance() && a.party() == n+1);
  }
  assert(a.next() == -1 && !a.depart(0));
  unsigned balance=a.gold;
  assert(!shop.buy(a,0) && a.gold==balance);
  puts("65 rescues, retreats, phase recovery and save validation passed");
}
