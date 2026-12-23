ButtonPosition trailButton(int i) {
  return {i ? 4+(i-1)*106 : 216,198,100};
}

void drawTrail(const Player &player) {
  const auto &route = localCamp::trail;
  int p = player.card.progress, b = route.biome();
  constexpr uint16_t ground[] = {0x2246,0x1927,0x1249,0x49E6};
  constexpr uint16_t path[] = {0xAC67,0x6350,0x54F2,0xC50B};
  screen.fillRect(0,28,320,126,ground[b]);
  screen.fillRect(0,154,320,86,panel);
  screen.setTextColor(TFT_WHITE,panel);
  String timer(player.lines);
  screen.drawCentreString(String(wild::names[b])+"  /  "+timer.substring(0,timer.indexOf('\n')),160,6,2);
  int y=90, leader=90;
  for(int i=0;i<40;++i) {
    uint32_t r=wild::mix(route.seed+i);
    int x=i*8;
    y=constrain(y+int(r%3)*4-4,74,108);
    screen.fillRect(x,y-10,8,24,path[b]);
    if(i==p/2+1) leader=y;
    if(i%3!=1) continue;
    for(int side=0;side<2;++side,r>>=8) {
      int base=side ? 138+r%14 : 58+r%6;
      int h=15+(r>>4)%15;
      if(b==0) {
        screen.fillRect(x-2,base-9,5,10,0x8244);
        screen.fillTriangle(x,base-h,x-11,base-6,x+11,base-6,0x4509);
        screen.fillTriangle(x,base-h,x-6,base-11,x+6,base-11,0x874A);
      } else if(b==1) {
        screen.fillTriangle(x-8,base,x+8,base,x+4,base-h,0x6438);
        screen.fillTriangle(x,base,x+8,base,x+4,base-h,0xAFFF);
      } else if(b==2) {
        screen.fillEllipse(x,base-4,10,4,0x65A6);
        screen.fillRect(x,base-h,2,h,0xAD49);
        screen.fillRect(x-1,base-h,4,7,0xE408);
      } else {
        for(int j=0;j<h/6;++j) screen.fillRect(x-6,base-j*6,13,5,0x94B2);
        screen.fillRect(x-9,base-h/6*6,19,5,0xCE36);
      }
    }
  }
  int x=(p/2+1)*8;
  screen.fillRect(x-5,leader,11,9,0x8028);
  screen.fillRect(x-9,leader-10,19,5,0x9746);
  screen.fillRect(x-6,leader-11,13,12,0x9746);
  for(int eye : {-2,4}) screen.fillRect(x+eye,leader-7,2,4,TFT_BLACK);
  screen.drawCentreString(route.story(p),160,157,2);
  String hint = route.meeting(p) ? "Wait to pass by" : route.cache(p) ? "Search before it slips away" : "Party "+String(player.card.party);
  if(route.bonus()) hint += String("   Shortcut -")+route.bonus()+"s";
  screen.drawCentreString(hint,160,180,1);
}
