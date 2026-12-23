#pragma once
namespace maintenance {
WiFiServer server(8749);
WiFiClient peer;
IPAddress bound;
uint8_t key[32], request[104], block[2048];
size_t received, left, total;
uint32_t last;
bool authorized, verifying;
bool restoreSleep;
size_t artWritten;
File file;
mbedtls_sha256_context sha;
char title[packs::label];

bool mac(const uint8_t *data,size_t n,uint8_t *tag){
  return !mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),
                           key,sizeof key,data,n,tag);
}
void stop(){
  if(restoreSleep){WiFi.setSleep(true);restoreSleep=false;}
  file.close();
  mbedtls_sha256_free(&sha);
  peer.stop();
  received=left=0;
  verifying=authorized=false;
}
void finish(bool success){
  // Include the client's fresh nonce in the signed reply.
  memcpy(block,request+16,16);
  unsigned variants = 0;
  for (auto count : anim2::counts) variants += count;
  int n=snprintf((char*)block+16,512,
    "{\"ok\":%s,\"seat\":%u,\"tribe\":%d,\"saveOK\":%d,\"phase\":%d,"
    "\"signal\":%d,\"imu\":%u,\"card\":%d,\"dimmed\":%d,"
    "\"clockMinute\":%d,\"batteryMv\":%d,\"uptimeMs\":%lu,"
    "\"bright\":%u,\"dim\":%u,\"idle\":%u,\"ota\":%d,\"attackVariants\":%u,\"bank\":%u,"
    "\"danger\":%u,\"captives\":%u,\"artFormat\":1,\"artWritten\":%u,\"animationLoaded\":%d,\"artReady\":%d,\"artRunning\":%u,\"artSelected\":%u,\"artPrevious\":%u,\"artPending\":%d,\"artFallback\":%d}",
    success?"true":"false",campSeat,localCamp::game.party(),!localCamp::blocked,
    localCamp::game.phase,int(WiFi.RSSI()),care::imu,packs::ready,dimmed.load(),
    idleClock::displayed,idleClock::batteryMv,(unsigned long)millis(),
    backlight.bright,backlight.dim,backlight.idleSeconds,cydOta::otaActive,variants,
    request[33]<tribe::slots?packs::banks[request[33]]:0,
    unsigned(localCamp::warning()?1:localCamp::event.phase==danger::Warning?0:localCamp::event.phase),
    unsigned(localCamp::event.count),unsigned(artWritten),artAnimation::active.ant!=nullptr,artPack::ready,artPack::running.version,artPack::selected.current.version,
    artPack::selected.previous.version,artPack::pending,artPack::fallback);
  if(n>0 && n<512 && mac(block,n+16,block+n+16))peer.write(block+16,n+32);
  stop();
}
bool power(){
  BacklightSettings s;
  s.bright=request[36];s.dim=request[37];
  s.idleSeconds=request[38]|(request[39]<<8);
  Preferences p;
  if(!s.bright || s.bright>100 || s.dim>s.bright || s.idleSeconds>3600 ||
     !p.begin(configNamespace) || p.putBytes("backlight-v1",&s,sizeof s)!=sizeof s)return false;
  backlight=s;
  wakeBacklight();
  setBacklight(false);
  return true;
}
void dispatch(){
  uint8_t tag[32];
  if(!mac(request,72,tag) || mbedtls_ct_memcmp(tag,request+72,32) ||
     request[34]!=1 || request[35]!=campSeat)return stop();
  int slot=request[33];
  switch(request[32]){
    case 0:return finish(true);
    case 1:return finish(power());
    case 2:wakeBacklight();return finish(true);
  }
  if(!packs::ready || slot>=tribe::slots)return finish(false);
  if(request[32]==3){
    bool ok=packs::selectBank(slot,0,"");
    if(ok){cardRaid.update({});redraw=true;}
    return finish(ok);
  }
  if(request[32]==6)return finish(artPack::rollback());
  bool art=request[32]==5;
  uint32_t size;
  memcpy(&size,request+36,4);
  if(art ? (!artPack::ready || artPack::pending || size<=sizeof(artPack::Header) || size>artPack::Limit)
         : (request[32]!=4 || !packs::validSize(size)))return finish(false);
  if(!SD.exists("/GVUpdates") && !SD.mkdir("/GVUpdates"))return finish(false);
  file=SD.open(art ? artPack::path(artPack::staging()) : packs::path(slot,packs::banks[slot]==1?2:1),FILE_WRITE);
  if(!file)return finish(false);
  left=total=size;
  if(art){
    artWritten=0;
    restoreSleep=WiFi.getSleep() && WiFi.setSleep(false);
  }
  authorized=true;
}
void transfer(){
  int slot=request[33], bank=packs::banks[slot]==1?2:1;
  size_t n=min(left,sizeof block);
  if(!verifying){
    int avail=peer.available();
    if(avail<=0)return;
    int got=peer.read(block,min(n,size_t(avail)));
    if(got<=0 || file.write(block,got)!=size_t(got))return finish(false);
    last=millis();
    left-=got;
    if(request[32]==5)artWritten=total-left;
    if(left)return;
    file.close();
    file=SD.open(request[32]==5 ? artPack::path(artPack::staging()) : packs::path(slot,bank));
    mbedtls_sha256_init(&sha);
    if(!file || file.size()!=total || mbedtls_sha256_starts_ret(&sha,0))return finish(false);
    verifying=true;
    left=total;
    return;
  }
  if(file.read(block,n)!=n || mbedtls_sha256_update_ret(&sha,block,n))return finish(false);
  if(left==total && request[32]==4){
    memcpy(title,block,sizeof title);
    if(!packs::validName(title))return finish(false);
  }
  last=millis();
  left-=n;
  if(left)return;
  uint8_t digest[32];
  if(mbedtls_sha256_finish_ret(&sha,digest) || mbedtls_ct_memcmp(digest,request+40,32))return finish(false);
  if(request[32]==5)return finish(artPack::install(file,digest));
  file.close();
  if(!packs::selectBank(slot,bank,title))return finish(false);
  cardRaid.update({});
  redraw=true;
  finish(true);
}
bool privateIP(IPAddress ip){
  return ip[0]==10 || (ip[0]==192 && ip[1]==168) ||
         (ip[0]==172 && ip[1]>=16 && ip[1]<=31);
}
void poll(){
  IPAddress ip=WiFi.localIP();
  if(!cydOta::otaActive || WiFi.getMode()!=WIFI_STA || !privateIP(ip))ip=IPAddress();
  if(bound!=ip){
    stop();
    if(bound)server.end();
    bound=IPAddress();
    if(!ip)return;
    Preferences p;
    if(!p.begin("cyd-ota",true))return;
    String secret=p.getString("key","");
    if(!cydOta::validOtaKey(secret))return;
    const char *domain="Goblin-LCD-admin-v1";
    if(mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),
       (const uint8_t*)secret.c_str(),64,(const uint8_t*)domain,strlen(domain),key))return;
    server.begin();
    if(!server)return;
    bound=ip;
  }
  if(!ip)return;
  if(!received){
    peer=server.available();
    if(!peer)return;
    IPAddress remote=peer.remoteIP(),mask=WiFi.subnetMask();
    if(!privateIP(remote) || (uint32_t(remote)&uint32_t(mask))!=(uint32_t(ip)&uint32_t(mask)))return stop();
    esp_fill_random(request,16);
    if(peer.write(request,16)!=16)return stop();
    received=16;last=millis();
    return;
  }
  if(!peer.connected() || millis()-last>(authorized ? 30000u : 5000u))return stop();
  if(authorized){
    // Drain buffered data in bounded bursts between display updates.
    for(int i=0;i<4 && authorized;i++){
      transfer();
      if(!verifying && (!authorized || peer.available()<=0))break;
    }
    return;
  }
  if(peer.available()<=0)return;
  int n=peer.read(request+received,sizeof request-received);
  if(n<=0)return stop();
  received+=n;
  if(received==sizeof request)dispatch();
}
}


