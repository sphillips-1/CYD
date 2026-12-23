#pragma once
namespace anim2 {
struct Clip {
  uint8_t frames, left, top, w, h;
  const uint16_t *pixels;
  const uint16_t *line(int beat, int duration, int y) const {
    if (y < top || y >= top+h) return nullptr;
    int frame = min(int(frames)-1, (beat*(frames-1)+(duration-1)/2)/(duration-1));
    return pixels + (frame*h+y-top)*w;
  }
};
static Clip clips[18][4];
static uint8_t counts[18];

inline bool parse(const uint8_t *p, size_t n) {
  if (!artAnimation::validAlternates(p,n,false)) return false;
  p += 4;
  n -= 4;
  while (n) {
    if (n < 8) return false;
    int id=p[0], j=p[1], frames=p[2], x=p[3], y=p[4], w=p[5], h=p[6];
    size_t bytes = 2*frames*w*h;
    if (id>=18 || j!=counts[id]+1 || j>4 || !bytes || x+w>100 || y+h>100 || bytes>n-8) return false;
    clips[id][counts[id]++] = {p[2],p[3],p[4],p[5],p[6],reinterpret_cast<const uint16_t*>(p+8)};
    n -= bytes+8;
    p += bytes+8;
  }
  return true;
}

// Loaded once before rendering. Keep all SD access off the scanline path.
inline void loadCard() {
  File file = SD.open("/GoblinCamp/anim2_attacks.bin", FILE_READ);
  if (!file || !file.size() || file.size()>2*1024*1024) return;
  size_t size = file.size();
  auto data = static_cast<uint8_t*>(ps_malloc(size));
  if (!data) return;
  if (file.read(data,size)!=size || !parse(data,size)) {
    memset(counts,0,sizeof(counts));
    free(data);
  }
}
inline void begin() {
  File file;
  uint32_t offset, length;
  if (artPack::open(artPack::Animation,file,offset,length) &&
      artAnimation::readCache(file,length,true)) {
    parse(artAnimation::active.alternate,artAnimation::active.bytes);
    return;
  }
  loadCard();
}
inline const Clip *pick(int id, int cycle) {
  int j = cycle % (counts[id]+1);
  return j ? &clips[id][j-1] : nullptr;
}
}
