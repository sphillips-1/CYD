#pragma once
#include "camp_danger.h"

namespace rescue {
constexpr unsigned homeward=30, untying=4, approach=10;
enum Stage { Approach, Fight, Freeing, Homeward };
inline Stage stage(unsigned seconds){
  if(seconds>danger::rescueSeconds-approach)return Approach;
  if(seconds>homeward+untying)return Fight;
  return seconds>homeward?Freeing:Homeward;
}

inline tribe::Save formation(const tribe::Save &game,const danger::Event &event,unsigned seconds){
  auto party=game;
  if(event.phase==danger::Rescue && stage(seconds)!=Homeward)
    for(int i=0;i<event.count;i++) party.scouts[event.slots[i]]=0;
  return party;
}

template<class View>
void describe(View &card,const danger::Event &event,const tribe::Save &game,unsigned seconds){
  const char *rooms[]={"cratebreaker-room","clinker-room","chainbone-room"};
  const char *enemies[]={"Minotaur","Flame Golem","Demon D"};
  const char *roads[]={"floor-1","floor-3","floor-2"};
  auto phase=stage(seconds);
  card.returning=phase==Homeward;
  card.party=formation(game,event,seconds).party();
  card.progress=100*(danger::rescueSeconds-seconds)/danger::rescueSeconds;
  card.rescue=phase==Fight || phase==Freeing;
  card.freeStep=phase==Freeing ? homeward+untying+1-seconds : 0;
  strcpy(card.room,(card.rescue?rooms:roads)[event.monster]);
  strcpy(card.enemy,phase==Fight?enemies[event.monster]:"");
}
}
