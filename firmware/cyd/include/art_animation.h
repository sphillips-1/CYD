#pragma once
namespace artAnimation {
struct Strip {
  uint8_t frames, feet, top, height;
  const uint16_t *rows, *pixels;
};
struct Cache {
  const uint16_t *ant, *cat;
  Strip walk[18], primary[18], hurt[18], special[11];
  const uint8_t *alternate;
  size_t bytes;
};
static Cache active{};

inline bool validAlternates(const uint8_t *p, size_t n, bool complete) {
  if (n < 4 || memcmp(p,"ATK1",4)) return false;
  uint8_t counts[18]{};
  p += 4;
  n -= 4;
  while (n) {
    if (n < 8) return false;
    size_t bytes = 2u*p[2]*p[5]*p[6];
    if (p[0]>=18 || p[1]>4 || p[1]!=++counts[p[0]] || p[7] ||
        !bytes || p[3]+p[5]>100 || p[4]+p[6]>100 || bytes>n-8) return false;
    p += 8+bytes;
    n -= 8+bytes;
  }
  constexpr uint8_t expected[] = {1,1,2,2,1,1,2,0,3,2,2,2,2,1,2,2,2,2};
  return !complete || !memcmp(counts,expected,sizeof counts);
}

inline bool strip(const uint8_t *&p, size_t &n, Strip &s, bool walk=false) {
  if (n<8) return false;
  uint32_t bytes;
  memcpy(&bytes,p+4,4);
  s = {p[0],p[1],p[2],p[3],nullptr,reinterpret_cast<const uint16_t*>(p+8)};
  if (!s.frames || !s.height || s.feet>=100 || s.top+s.height>100 ||
      bytes>n-8 || (bytes&1)) return false;
  n -= bytes+8;
  p += bytes+8;
  if (walk) return bytes==2u*36*38*s.frames && !s.top && s.height==38;
  size_t rows = s.frames*s.height;
  if (bytes/2<=rows) return false;
  s.rows = s.pixels;
  s.pixels += rows;
  size_t words = bytes/2-rows;
  for (size_t i=0;i<rows;++i) {
    size_t pos = s.rows[i];
    if (pos>=words) return false;
    int left=s.pixels[pos]>>8, right=s.pixels[pos]&255;
    if (left>right || right>100 || pos+right-left>=words) return false;
  }
  return true;
}

inline bool parse(const uint8_t *p, size_t n, Cache &c) {
  constexpr size_t leaders=4+30*(37*29+62*48);
  if (n<leaders || memcmp(p,"ANI1",4)) return false;
  c.ant=reinterpret_cast<const uint16_t*>(p+4);
  c.cat=c.ant+15*37*29;
  p+=leaders;
  n-=leaders;
  for (auto &s:c.walk) if (!strip(p,n,s,true)) return false;
  for (auto &s:c.primary) if (!strip(p,n,s) || s.height!=100) return false;
  for (auto &s:c.hurt) if (!strip(p,n,s)) return false;
  for (auto &s:c.special) if (!strip(p,n,s)) return false;
  c.alternate=p;
  c.bytes=n;
  return validAlternates(p,n,true);
}

// Upload checks never publish pointers. Boot retains one immutable PSRAM block.
inline bool readCache(File &file, uint32_t length, bool retain) {
  if (!length || length>2u*1024*1024) return false;
  auto data=static_cast<uint8_t*>(ps_malloc(length));
  if (!data) return false;
  Cache candidate{};
  bool ok=file.read(data,length)==length && parse(data,length,candidate);
  if (ok && retain) active=candidate;
  else free(data);
  return ok;
}
inline bool validate(File &file, uint32_t, uint32_t length) {
  return readCache(file,length,false);
}
}
