namespace nearby {
// Local coordinates for a 640 pixel clearing with Ant on the left.
void goblin(int x,int y,bool cat,int stride) {
  if(x < -30 || x>350) return;
  uint16_t green=0x9708;
  screen.fillEllipse(x,130,19,3,0x1164);
  for(int d : {-1,1}) {
    screen.fillRect(x+d*(7+stride)-4,y-8,8,9,0x8224);
    screen.fillTriangle(x+10*d,y-33,x+26*d,y-39,x+12*d,y-22,green);
    if(cat) screen.fillTriangle(x+14*d,y-35,x+13*d,y-54,x+2*d,y-39,0xfab3);
    else {
      screen.drawLine(x+5*d,y-40,x+11*d,y-51,TFT_WHITE);
      screen.fillCircle(x+11*d,y-51,3,TFT_YELLOW);
    }
  }
  screen.fillRoundRect(x-11,y-23,22,17,4,cat?0xb275:0x351b);
  screen.fillRoundRect(x-15,y-42,31,24,6,green);
  for(int d : {-1,1}) screen.fillRect(x+7*d-2,y-34,4,7,TFT_BLACK);
  screen.drawFastHLine(x-3,y-23,7,TFT_BLACK);
}
void animate() {
  static uint32_t last;
  if(!link.paired || fault || millis()-last<95) return;
  last=millis();
  int t=link.out.step, stride=t%4<2?2:-2;
  screen.fillRect(0,52,320,137,panel);
  screen.fillRect(0,116,320,26,0x3367);
  screen.setTextColor(TFT_WHITE,panel);
  for(int i=0;i<7;i++) {
    int x=(i*48+320-(link.out.mode==Quest?t*4:0))%320;
    screen.fillTriangle(x-18,115,x,65+i%3*10,x+18,115,0x12c7);
  }
  String caption;
  if(link.out.mode==AntVisits || link.out.mode==CatVisits) {
    int offset=campSeat==1?0:320;
    int travel=min(30,min(t,90-t))*9;
    bool ant=link.out.mode==AntVisits;
    goblin(160-offset+(ant?travel:0),128,false,ant?stride:0);
    goblin(480-offset-(ant?0:travel),128,true,ant?0:stride);
    caption=t==90?"Home again":t<30?"Off to visit":t<60?"Campfire stories":"Heading home";
  } else if(link.out.mode==Quest) {
    goblin(64+t,126+stride,false,stride);
    goblin(118+t,126-stride,true,-stride);
    screen.fillRect(270,98,36,30,0x99e4);
    screen.drawRect(270,98,36,30,TFT_YELLOW);
    if(t>=75) screen.fillCircle(288,88,9,TFT_YELLOW);
    caption=t==90?String("Shared star #")+(1+link.seed()%32):t<40?"Crossing Pine Hollow":t<75?"Following the tracks":"Opening the star chest";
  } else {
    int a=0,c=0;
    for(int i=0;i<min(7,t/10);++i) {
      if(link.seed()&(1u<<i)) ++a; else ++c;
    }
    bool attack=link.seed()&(1u<<min(6,t/10));
    int lunge=t>=70?0:14*(5-abs(t%10-5));
    goblin(78+(attack?lunge:0),128,false,stride);
    goblin(242-(attack?0:lunge),128,true,-stride);
    if(lunge>=56) screen.fillCircle(160,93,9,TFT_YELLOW);
    caption=String("Ant  ")+a+"  -  "+c+"  Cat";
    if(t>=70) caption+=a>c?"    Ant wins!":"    Cat wins!";
  }
  screen.drawCentreString(caption,160,157,2);
}
}
