#include "animation_fixture.h"
#define PROGMEM
namespace original {
#include "camp_walkers.h"
using dungeonParty::Attack;
#include "scout_attacks.inc"
namespace injury {
using dungeonParty::anim1::Hurt;
#include "anim1_hurt.inc"
}
using namespace dungeonParty::anim4;
struct OldClip {
  const uint16_t *rows;
  const uint8_t *pixels;
  const uint16_t *palette;
  int top,height,frames,feet;
};
struct Special { int id; Action action; OldClip clip; };
#include "anim4_data.inc"
}
void compare(const dungeonParty::Attack &a,const dungeonParty::Attack &b,int height){
  assert(a.frames==b.frames && a.feet==b.feet);
  for(int i=0;i<a.frames*height;i++){
    auto line=a.pixels+a.offsets[i];
    assert(!memcmp(line,b.pixels+b.offsets[i],2*(1+(*line&255)-(*line>>8))));
  }
}
int main(){
  loadAnimation();
  const auto &cache=artAnimation::active;
  for(int i=0;i<18;i++){
    auto w=original::clips[i];
    assert(w.count==clearing::clips[i].count);
    assert(!memcmp(w.frames,clearing::clips[i].frames,w.count*sizeof(*w.frames)));
    compare(original::attacks[i],dungeonParty::attacks[i],100);
    auto h=original::injury::hurts[i], loaded=dungeonParty::anim1::hurts[i];
    assert(h.height==loaded.height && h.top==loaded.top);
    compare(h.clip,loaded.clip,h.height);
  }
  for(int i=0;i<11;i++){
    auto old=original::specials[i];
    auto now=dungeonParty::anim4::specials[i];
    assert(old.id==now.id && old.action==now.action);
    auto a=old.clip;
    auto b=now.clip;
    assert(a.frames==b.frames && a.top==b.top && a.height==b.height && a.feet==b.feet);
    for(int j=0;j<a.frames*a.height;j++){
      auto line=a.pixels+a.rows[j];
      auto row=b.pixels+b.rows[j];
      assert(*row==line[0]*256+line[1]);
      for(int x=0;x<line[1]-line[0];x++)assert(row[x+1]==a.palette[line[x+2]]);
    }
  }
  auto file=SD.files[1];
  artAnimation::Cache candidate{};
  auto body=file.p+sizeof(Header);
  size_t n=file.len-sizeof(Header);
  assert(!artAnimation::parse(body,n-1,candidate));
  assert(artAnimation::parse(body,n,candidate));
  auto rows=const_cast<uint16_t*>(candidate.primary[0].rows);
  auto saved=*rows;
  *rows=65535;
  assert(!artAnimation::parse(body,n,candidate));
  *rows=saved;
  assert(cache.primary[0].rows[0]==saved);
  auto atk=const_cast<uint8_t*>(cache.alternate);
  size_t bytes=cache.bytes;
  assert(artAnimation::validAlternates(atk,bytes,false));
  assert(!artAnimation::validAlternates(atk,bytes-1,false));
  assert(rollback());
  boot();
  assert(!running.version);
  artAnimation::active={};
  memset(anim2::counts,0,sizeof anim2::counts);
  SD.legacy={atk,bytes};
  anim2::begin();
  dungeonParty::bindAnimation();
  assert(anim2::counts[8]==3 && petArt[0]==still);
  tribe::Save save;
  save.scouts[0]=48;
  dungeonParty::Formation party;
  party.prepare(save);
  for(int pass=0;pass<2;pass++){
    unsigned ink=0;
    for(int tick=0;tick<48;tick++)for(int y=0;y<160;y++){
      uint16_t row[322]={};
      party.draw(row+1,y,tick,true,false);
      assert(!row[0] && !row[321]);
      for(auto p:row)ink+=p!=0;
    }
    assert(ink);
    memset(anim2::counts,0,sizeof anim2::counts);
    SD.legacy={};
    anim2::begin();
  }
  puts("ANI1 scanline parity, corruption, rollback, ATK1 and missing-card fallback passed");
}
