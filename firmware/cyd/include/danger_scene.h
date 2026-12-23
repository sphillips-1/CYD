#pragma once
namespace defense {
// Read v1 RGB565 strips once, before the TFT takes the shared SPI bus.
struct Strip {
  uint8_t *pixels=nullptr;
  int frames=1,width=0,height=0,anchor=0,feet=0,reference=1;
  void clear(){ free(pixels); pixels=nullptr; frames=1; }
  bool load(File &file,size_t bytes,int w,int h,int center,int bottom,int ref){
    clear();
    if(!file || !bytes || bytes%(2*w*h) || bytes>16u*2*w*h) return false;
    pixels=static_cast<uint8_t*>(ps_malloc(bytes));
    if(!pixels || file.read(pixels,bytes)!=bytes){clear();return false;}
    frames=bytes/(2*w*h);
    width=w;height=h;anchor=center;feet=bottom;reference=ref;
    return true;
  }
  void draw(uint16_t *row,int y,int x,int bottom,int size,int index,bool mirror=false) const {
    if(!pixels)return;
    int h=bottom-1-y;
    int sy=feet-1-(h<0 ? -1-(-1-h)*reference/size : h*reference/size);
    if(sy<0 || sy>=height) return;
    auto src=pixels+2*width*(sy*frames+index%frames);
    for(int i=0;i<width;i++){
      uint16_t color=uint16_t(src[2*i])<<8 | src[2*i+1];
      if(color==0xf81f)continue;
      int a=mirror?anchor-i-1:i-anchor;
      for(int dx=a*size/reference;dx<(a+1)*size/reference;dx++){
        if(unsigned(x+dx)<320)row[x+dx]=color;
      }
    }
  }
};
Strip idle,strike,hero,run;
bool prepared=false;
#ifdef ARDUINO
void prepare(bool attack){
  if(prepared==attack)return;
  prepared=attack;
  if(!attack){
    idle.clear();strike.clear();hero.clear();run.clear();
    return;
  }
  if(packs::ready){
    int id=localCamp::event.monster;
    const char *names[]={"Minotaur","Flame Golem","Demon D"};
    const int centers[]={56,52,56},bottoms[]={58,57,58},sizes[]={20,28,24};
    for(int hit=0;hit<2;hit++){
      File foe=SD.open(String("/GoblinCamp/tiny-rpg-enemies/")+names[id]+
                       (hit?"-attack.rgb565":"-idle.rgb565"),FILE_READ);
      (hit?strike:idle).load(foe,foe?foe.size():0,100,100,centers[id],bottoms[id],sizes[id]);
      foe.close();
      const bool cat=campSeat==2;
      File leader;
      uint32_t offset=0,bytes=0;
      if(!artPack::open(1+2*cat+hit,leader,offset,bytes)){
        leader=SD.open(String("/GoblinCamp/tiny-rpg-roster/")+String(campSeat-1)+
                       (hit?"-Attack.rgb565":"-Walking.rgb565"),FILE_READ);
        bytes=leader?leader.size():0;
      }
      if(!leader || !leader.seek(offset))continue;
      if(hit) hero.load(leader,bytes,cat?264:156,cat?106:76,cat?129:75,cat?70:76,cat?57:60);
      else run.load(leader,bytes,cat?108:66,cat?73:67,cat?51:33,cat?70:64,cat?57:51);
    }
  }
  localCamp::phaseAt=millis();
}
#endif

void scout(uint16_t *row,int y,int slot,int x,int bottom,int tick,bool attack,bool left){
  int id=localCamp::game.scouts[slot]-40;
  int h=bottom-1-y;
  if(h<0) return;
  const auto &a=dungeonParty::attacks[id];
  if(attack && a.frames){
    int sy=a.feet-h/2;
    if(unsigned(sy)>=100) return;
    auto line=a.pixels+a.offsets[(tick%10)*a.frames/10*100+sy];
    int first=*line>>8,end=*line&255;
    for(int i=first;i<end;i++){
      int j=x+2*(i-50);
      auto c=line[1+i-first];
      if(c!=petTransparent && unsigned(j)<319) row[j]=row[j+1]=c;
    }
  }else if(h<76){
    auto &clip=clearing::clips[id];
    auto src=clip.frames[tick%clip.count]+(37-h/2)*36;
    for(int i=0;i<36;i++){
      int j=x-36+i*2;
      auto c=src[left?35-i:i];
      if(c!=petTransparent && unsigned(j)<319) row[j]=row[j+1]=c;
    }
  }
}

void paint(uint16_t *row,int y,int ms){
  using namespace localCamp;
  int tick=ms/100,beat=ms%1000;
  bool battle=ms>=1000 && ms<7000, flee=ms>=7000;
  int x=ms<1000?397-ms*140/1000:257-(ms-1000)/160;
  if(flee)x=220-(ms-7000)*115/1000;
  int feet=154+life::wave(tick,3);
  int recoil=battle?max(0,30-abs(beat-740)/5):0;
  const auto &foe=battle && strike.pixels?strike:idle;
  foe.draw(row,y,x,feet,86,battle?beat*foe.frames/1000:tick,true);
  if(!foe.pixels){
    int h=feet-y;
    for(int dx=-38;dx<=38;dx++){
      if(unsigned(x+dx)>=320 || h<0 || h>90)continue;
      int d=abs(dx);
      if((h<68 && (h>12 || d>6)) || (d>21 && d<36 && h<68+d/2))
        row[x+dx]=(h>43 && h<50 && d>6 && d<19)?0xff80:0x6906;
    }
  }
  if(recoil && abs(y-feet)<3){
    int edge=x-45-(beat-590)/2;
    for(int j=edge;j<edge+32;j++) if(unsigned(j)<320)row[j]=0xfe45;
  }
  for(int i=-1;i<clearing::count;i++){
    int slot=i<0?-1:clearing::walkers[i].slot-1;
    if(flee && slot>=0 && event.captured(slot)) continue;
    int id=i<0?(campSeat==1?40:52):game.scouts[slot];
    int release=anim5::release(id,false);
    int rank=i+1, lane=(rank*2)%5;
    int py=101+lane*21-recoil/2;
    int gap=(release>=0?157:70)+rank*6;
    int px=(flee?220:min(x,257))-gap-recoil;
    if(ms<1000) px+=(rank*58+35-px)*(1000-ms)/1000;
    if(flee) px-=max(0,ms-7000-(gap+44)*1000/115)*110/1000;
    if(battle && release<0)px+=max(0,28-abs(beat-430)/6);
    if(i<0){
      auto &clip=battle?hero:run;
      clip.draw(row,y,px,py,39,battle?beat*clip.frames/1000:tick,flee);
      if(!clip.pixels){
        int sy=y-py+petIdleFeet;
        if(unsigned(sy)<petArtHeight)for(int j=0;j<petArtWidth;j++){
          int dest=px+j-petArtWidth/2;
          uint16_t c=petArt[0][sy*petArtWidth+j];
          if(unsigned(dest)<320 && c!=petTransparent)row[dest]=c;
        }
      }
    }else scout(row,y,slot,px,py,tick,battle,flee);
    if(battle && release>=0)
      anim5::draw(row,y,beat-release,px+8,py-22,x-10,feet-44,id,false);
  }
  if(flee)for(int i=0;i<event.count;i++)
    scout(row,y,event.slots[i],x+18+24*i,feet-41,tick,false,true);
}
}
