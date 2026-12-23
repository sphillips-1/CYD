#pragma once
namespace anim6 {
bool scout(uint16_t *row,int y,int index){
  if(!artAnimation::active.ant)return false;
  using namespace dungeonParty;
  const auto &w=clearing::walkers[index];
  if(interlude::scene!=interlude::Paired || w.slot!=slot || tick<6 || tick>=34)
    return anim3::paint(row,y,index);
  int id=localCamp::game.scouts[slot-1];
  int beat=tick-6;
  int h=w.feet-1-y;
  if(kind!=Drill && !(kind==Spar && (beat/7)%2)){
    if(kind==Chat)return false;
    for(const auto &s:anim4::specials){
      if(s.id!=id || s.action!=(kind==Visit?anim4::Heal:anim4::Block))continue;
      int frame=kind==Visit?beat*s.clip.frames/28:beat%7*s.clip.frames/7;
      if(h>=0)s.clip.draw(row,h,frame,319-center,clearing::scoutWidth,true,320);
      return true;
    }
    return false;
  }
  const auto *clip=&attacks[id-40];
  int sy=clip->feet-h/2;
  if(h<0 || unsigned(sy)>=100)return true;
  int frame=beat%7*clip->frames/7;
  auto line=clip->pixels+clip->offsets[frame*100+sy];
  int first=*line>>8, end=*line&255;
  for(int sx=first;sx<end;sx++){
    int x=center-2*(sx-50);
    auto pixel=line[1+sx-first];
    if(pixel!=petTransparent && x>0 && x<displayWidth)row[x-1]=row[x]=pixel;
  }
  return true;
}
}
