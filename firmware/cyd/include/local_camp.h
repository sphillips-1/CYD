#include "rescue.h"
// Included by camp_client.cpp after the shared display and input declarations.
// All local storage and TFT work runs on the loop task, sharing one SPI bus.
namespace localCamp {
using namespace tribe;
Preferences storage;
Save game;
Merchant merchant;
unsigned winnings = 0;
int active = -1;
bool blocked = false, roster = false;
uint32_t started = 0, lastSecond = UINT32_MAX;
const char *message = "";

unsigned distancePct() {
  return min(100u, unsigned((millis()-started)*100 / game.duration()));
}

bool commit(Save candidate) {
  candidate.revision++;
  candidate.checksum = candidate.digest();
  const char *key = active == 0 ? "b" : "a";
  Save check;
  if (storage.putBytes(key, &candidate, sizeof(candidate)) != sizeof(candidate) ||
      storage.getBytes(key, &check, sizeof(check)) != sizeof(check) ||
      memcmp(&candidate, &check, sizeof(check)) || !check.valid(campSeat)) return false;
  game = check;
  active = active == 0 ? 1 : 0;
  started = millis();
  return true;
}

bool begin() {
  if (!storage.begin(campSeat == 1 ? "tribe-ant" : "tribe-cat")) return false;
  Save records[2];
  bool existing = false;
  for (int i = 0; i < 2; ++i) {
    const char *key = i ? "b" : "a";
    if (!storage.isKey(key)) continue;
    existing = true;
    // Do not overwrite newer saves after an OTA downgrade.
    if (storage.getBytesLength(key) != sizeof(Save) ||
        storage.getBytes(key, &records[i], sizeof(Save)) != sizeof(Save) ||
        records[i].format > 2 || records[i].catalog > 1) return false;
  }
  if (!existing) {
    game.leader = campSeat;
    return commit(game);
  }
  active = newest(records[0], records[1], campSeat);
  if (active < 0) return false;
  game = records[active];
  started = millis();
  return true;
}

danger::Event event;
uint32_t phaseAt=0, remaining=0;
bool warning(){
  return event.phase==danger::Warning && game.phase==Home && game.party()>1;
}
bool fighting(){return event.phase==danger::Attack;}
bool occupied(){return event.phase>=danger::Attack;}
bool saveEvent(const danger::Event &next){
  if(!next.valid(game) || storage.putBytes("danger1",&next,sizeof next)!=sizeof next){
    blocked=true;
    lastSecond=UINT32_MAX;
    return false;
  }
  if(next.phase!=event.phase) phaseAt=millis();
  event=next;
  lastSecond=UINT32_MAX;
  return true;
}
bool loadEvent(){
  phaseAt=millis();
  if(!storage.isKey("danger1")) return saveEvent(event);
  return storage.getBytesLength("danger1")==sizeof event &&
    storage.getBytes("danger1",&event,sizeof event)==sizeof event && event.valid(game);
}
void updateDanger(){
  static uint32_t checked=UINT32_MAX;
  uint32_t now=millis();
  if(checked!=UINT32_MAX && now-checked<200) return;
  checked=now;
  auto next=event;
  time_t utc=time(nullptr);
  tm local{};
  bool synced=utc>1700000000 && localtime_r(&utc,&local);
  if(synced){
    uint32_t day=local.tm_year*366+local.tm_yday;
    next.calendar(day,local.tm_hour*3600+local.tm_min*60+local.tm_sec,
                  day!=event.day?esp_random():0);
  }
  uint32_t age=now-phaseAt;
  if(fighting() && age>=10000) next.phase=danger::Missing;
  if(event.phase==danger::Rescue){
    remaining=danger::rescueSeconds-min(uint32_t(age/1000),danger::rescueSeconds);
    if(synced){
      if(!next.deadline) next.deadline=utc+remaining;
      remaining=utc>=next.deadline?0:min(remaining,uint32_t(next.deadline-utc));
    }
    if(!remaining){
      next.finish();
      message="Everyone is home!";
    }
  }
  if(memcmp(&event,&next,sizeof event)) saveEvent(next);
}

void describe(Player &p, unsigned seconds) {
  p.revision = game.revision;
  strlcpy(p.name, campSeat == 1 ? "Pipmere" : "Iriwick", sizeof(p.name));
  if (blocked) {
    strcpy(p.lines, "Save unavailable. Progress paused.\nCheck storage or firmware.\n");
    return;
  }
  if (game.phase == Home) {
    if(occupied()){
      const char *names[]={"Minotaur","Flame Golem","Demon"};
      if(event.phase==danger::Missing){
        snprintf(p.lines,sizeof p.lines,"%s took %u scout(s)!\nRescue the whole group in 15 minutes.\n",
                 names[event.monster],event.count);
        p.options[p.count++]=Option{"rescue","Rescue scouts"};
      }else if(event.phase==danger::Rescue){
        p.onExpedition=true;
        rescue::describe(p.card,event,game,seconds);
        const char *titles[]={"Follow the trail","Rescue","Freeing scouts","Heading home"};
        snprintf(p.lines,sizeof p.lines,"%s - %s - %u:%02u\n",
                 titles[rescue::stage(seconds)],names[event.monster],seconds/60,seconds%60);
      }
      return;
    }
    if (nearby::visible) return nearby::describe(p);
    if (roster) {
      String lines = String("Tribe of ") + game.party() + "  /  Leader " + petLabel + "\n";
      for (int i = 0; i < slots; ++i) {
        auto id = game.scouts[i];
        if (id && !(id & lost))
          lines += String(i + 1) + " " + classes[id - 40] + " - " + bosses[i].name + "\n";
      }
      strlcpy(p.lines, lines.c_str(), sizeof(p.lines));
      p.options[p.count++] = Option{"back", "Back"};
      p.options[p.count++] = Option{"near","Nearby"};
      return;
    }
    if(warning()){
      p.options[p.count++]=Option{"danger","DANGER"};
      p.options[p.count++]=Option{"tribe","Tribe"};
      return;
    }
    if (merchant.open) {
      p.options[p.count++] = Option{"buy", "Buy goblin - 100 gold"};
      p.options[p.count++] = Option{"close", "Leave"};
      return;
    }
    int i = game.next();
    String lines = String("Tribe of ") + game.party() + "  /  " + (game.party()-1) + " rescued\n";
    if (i >= 0) {
      lines += String("Floor ") + (1 + i/5) + " - " + bosses[i].name + "\n";
      auto &go = p.options[p.count++];
      go = Option{"go", "Dungeon"};
      snprintf(go.label,sizeof go.label,"Dungeon | %u gold",unsigned(game.gold));
    } else lines += "All scouts rescued!\n";
    lines += String(message) + "\n";
    strlcpy(p.lines, lines.c_str(), sizeof(p.lines));
    if (merchant.present) p.options[p.count++] = Option{"shop","Evil merchant"};
    auto &tribeButton = p.options[p.count++];
    tribeButton = Option{"tribe", "Tribe"};
    if (i<0) snprintf(tribeButton.label,sizeof tribeButton.label,"Tribe | %u gold",unsigned(game.gold));
    return;
  }
  const auto &boss = bosses[game.target];
  auto &card = p.card;
  p.onExpedition = true;
  card.party = game.party();
  card.returning = game.phase == Return;
  if (!card.returning) p.options[p.count++] = Option{"leave", "Retreat"};
  const char *phase = card.returning ? "Returning" : game.phase == Battle ? "Boss" : "Journey";
  snprintf(p.lines, sizeof(p.lines), "%s - %u:%02u\nFloor %d - %s\n",
           phase, seconds/60, seconds%60, 1 + game.target/5,
           packs::names[game.target][0]?packs::names[game.target]:boss.name);
  if (game.phase == Battle) {
    card.encounter=game.target+1;
    strcpy(card.room, boss.room);
    strcpy(card.enemy, boss.enemy);
    card.progress = 100;
  } else {
    snprintf(card.room, sizeof(card.room), "floor-%u", boss.artFloor);
    unsigned progress = distancePct();
    card.progress = progress;
    if (!card.returning)
      strcpy(card.enemy, progress >= 18 && progress < 29 ? "Hellbat" :
             progress >= 46 && progress < 57 ? "Hellhound" :
             progress >= 74 && progress < 85 ? "Lava Slime" : "");
  }
}

void tick() {
  static Snapshot result{};
  Command cmd{};
  bool received = xQueueReceive(commands, &cmd, 0) == pdTRUE;
  if(!blocked) updateDanger();
  if (blocked || occupied() || warning() || roster || game.phase != Home) {
    if (merchant.open || merchant.present) lastSecond = UINT32_MAX;
    merchant.open = merchant.present = false;
  }
  bool due = !blocked && game.phase != Home && millis()-started >= game.duration();
  if (!blocked && (received || due)) {
    Save candidate = game;
    bool changed = false;
    if (due) {
      changed = candidate.advance(false, esp_random());
      if (game.phase == Battle) winnings = candidate.gold - game.gold;
      message = "Scout rescued!";
    } else if (cmd.revision == game.revision) {
      if (!strcmp(cmd.action,"shop") && merchant.present) merchant.open = true;
      if (!strcmp(cmd.action,"close")) merchant.open = false;
      if (!strcmp(cmd.action,"buy")) changed = merchant.buy(candidate,esp_random());
      if (roster && game.phase==Home) nearby::action(cmd.action,storage);
      if(!strcmp(cmd.action,"danger") && warning() && !roster){
        auto next=event;
        next.start(game,esp_random);
        saveEvent(next);
      }
      if(!strcmp(cmd.action,"rescue") && event.phase==danger::Missing){
        auto next=event;
        next.phase=danger::Rescue;
        remaining=danger::rescueSeconds;
        time_t utc=time(nullptr);
        if(utc>1700000000) next.deadline=utc+remaining;
        saveEvent(next);
      }
      if (!strcmp(cmd.action, "go") && !occupied() && !warning()) changed = candidate.depart(esp_random());
      if (!strcmp(cmd.action, "leave")) {
        changed = candidate.advance(true);
        message = game.party() > 1 ? "Retreated. One scout lost." : "Retreated.";
      }
      if (!strcmp(cmd.action, "tribe")) roster = true;
      if (!strcmp(cmd.action, "back")) roster = false;
    }
    if (changed && !commit(candidate)) blocked = true;
  }
  unsigned seconds = blocked || game.phase == Home ? 0 :
      (game.duration() - min(game.duration(), uint32_t(millis()-started)) + 999)/1000;
  if(event.phase==danger::Rescue) seconds=remaining;
  if (wifi.getConfigPortalActive() && nearby::visible) {
    nearby::visible=false;
    lastSecond=UINT32_MAX;
  }
  if (nearby::service(storage)) lastSecond=UINT32_MAX;
  if (!received && !due && seconds == lastSecond) return;
  lastSecond = seconds;
  if (received && cmd.action[0]) ++result.completed;
  result.status = Status::Online;
  memset(&result.player, 0, sizeof(Player));
  describe(result.player, seconds);
  xQueueOverwrite(updates, &result);
}
} // namespace localCamp
