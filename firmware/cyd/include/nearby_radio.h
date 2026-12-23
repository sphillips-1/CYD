#pragma once
namespace nearby {
Link link;
QueueHandle_t inbox;
bool visible=false, fault=false;
uint32_t badges=0, sent=0, selected=0;
const uint8_t other[] = {0xb8,0x1f,0x3f,campSeat==1?0xc8:0xc9,
                         campSeat==1?0x33:0x13,campSeat==1?0x28:0x98};
const char *const titles[]={"Nearby","Ant visits Cat","Cat visits Ant","Co-op expedition","Friendly duel"};

void incoming(const uint8_t *mac,const uint8_t *data,int len) {
  if(len==sizeof(Packet) && !memcmp(mac,other,6)) xQueueOverwrite(inbox,data);
}
bool radio() {
  if(!inbox) inbox=xQueueCreate(1,sizeof(Packet));
  if(!inbox) return false;
  if(esp_now_is_peer_exist(other)) return true;
  esp_now_peer_info_t p{};
  memcpy(p.peer_addr,other,6);
  p.ifidx=WIFI_IF_STA;
  return esp_now_init()==ESP_OK && esp_now_register_recv_cb(incoming)==ESP_OK &&
         esp_now_add_peer(&p)==ESP_OK;
}
void choose(Mode mode) {
  link.open(esp_random(),badges,mode);
  selected=millis();
}
void action(const char *key,Preferences &store) {
  if(!strcmp(key,"near")) {
    visible=true;
    fault=!radio();
    badges=store.getUInt("badges-v1",0);
    choose(Lobby);
  } else if(!strcmp(key,"home")) visible=false;
  else if(!strcmp(key,"cancel")) choose(Lobby);
  else if(!strcmp(key,"ant")) choose(AntVisits);
  else if(!strcmp(key,"cat")) choose(CatVisits);
  else if(!strcmp(key,"coop")) choose(Quest);
  else if(!strcmp(key,"duel")) choose(Duel);
}
bool service(Preferences &store) {
  uint32_t now=millis();
  if(!visible || fault || now-sent<(campSeat==1?103u:113u)) return false;
  sent=now;
  Packet p;
  uint32_t merged=badges;
  if(xQueueReceive(inbox,&p,0) && link.receive(p,now)) merged|=p.badges;
  if((link.paired && !link.live(now)) ||
     (!link.paired && link.out.mode && now-selected>45000)) choose(Lobby);
  link.tick(now);
  merged|=link.reward();
  // Publish only durable rewards. Union also repairs a missed final packet.
  if(merged!=badges) {
    if(store.putUInt("badges-v1",merged)!=4 || store.getUInt("badges-v1",0)!=merged)
      return fault=true;
    badges=link.out.badges=merged;
  }
  ++link.out.sequence;
  esp_now_send(other,reinterpret_cast<const uint8_t*>(&link.out),sizeof(Packet));
  return true;
}
void describe(Player &p) {
  if(fault) {
    strcpy(p.lines,"Nearby unavailable. Reopen to retry.\n");
    p.options[p.count++]=Option{"home","Back"};
    return;
  }
  bool live=link.live(millis());
  if(!link.out.mode) {
    snprintf(p.lines,sizeof(p.lines),"Nearby   /   Star badges %d of 32\n%s\n%s\nChoose the same trip on both screens.\n",
      __builtin_popcount(badges),live?(campSeat==1?"Cat found":"Ant found"):"Open Tribe > Nearby on both camps",
      live?titles[link.peer.mode]:"Use the same Wi-Fi channel");
    p.options[p.count++]=Option{"home","Back"};
    if(live) {
      p.options[p.count++]=Option{"coop","Co-op expedition"};
      p.options[p.count++]=Option{"ant","Ant visits Cat"};
      p.options[p.count++]=Option{"cat","Cat visits Ant"};
      p.options[p.count++]=Option{"duel","Friendly duel"};
    }
  } else {
    snprintf(p.lines,sizeof(p.lines),"%s\n%s\n",titles[link.out.mode],
      link.paired?"": "Choose this trip on the other camp");
    p.options[p.count++]=Option{"cancel","Return home"};
  }
}
}
