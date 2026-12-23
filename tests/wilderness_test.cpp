#include "wilderness.h"
#include <assert.h>
#include <string.h>

int main() {
  unsigned combinations = 0;
  for (int revision=1; revision<=4096; ++revision) {
    wild::Trail t;
    t.begin(revision,1,revision%65);
    int start=t.start();
    combinations |= 1u << (4*t.biome()+(&t.event()-wild::events));
    assert(!t.act(0,1) && !t.act(start,1));
    assert(t.bonus()==0 && !strcmp(t.story(start+25),t.event().pass));
    assert(t.act(start-10,1) && !t.act(start-10,1));
    assert(t.bonus()==2 && !strcmp(t.story(start-9),wild::finds[t.biome()]));
    auto other=t;
    assert(t.act(start,2) && !t.act(start,3));
    assert(other.act(start+24,3));
    assert(strcmp(t.story(start+25),other.story(start+25)));
    assert(t.bonus()==4 && (other.bonus()==3 || other.bonus()==5));
    assert(22500-other.bonus()*1000 > 22500*75/100);
    auto seed=t.seed;
    t.begin(revision,1,revision%65);
    assert(t.seed==seed && t.bonus()==0);
  }
  assert(combinations==65535);
}
