#pragma once
namespace anim4 {
enum Action { Block, Summon, Heal };
struct Clip {
  const uint16_t *rows;
  const uint16_t *pixels;
  int top, height, frames, feet;

  void draw(uint16_t *row, int dy, int frame, int center, int width, bool returning, int limit=160) const {
    int sy = feet - dy * clearing::walkW / width - top;
    if (frame>=frames || sy < 0 || sy >= height) return;
    auto line = pixels + rows[frame * height + sy];
    int left=*line>>8, right=*line&255;
    for (int dx = (left-50)*width/clearing::walkW-1; dx <= (right-50)*width/clearing::walkW+1; ++dx) {
      int sx = 50 + dx*clearing::walkW/width;
      int x = center + dx;
      if (sx < left || sx >= right || x < 0 || x >= limit) continue;
      auto pixel = line[1+sx-left];
      if (pixel != petTransparent) row[returning ? 319-x : x] = pixel;
    }
  }
};
struct Special { int id; Action action; Clip clip; };
static Special specials[] = {
  {44,Block,{}}, {50,Block,{}}, {51,Block,{}}, {55,Block,{}}, {57,Block,{}},
  {44,Summon,{}}, {47,Summon,{}}, {52,Summon,{}}, {53,Summon,{}}, {56,Summon,{}},
  {45,Heal,{}}
};

// Guard finishes as the rotating hit reaction starts. Travel clips play once.
inline const Clip *selectClip(int id, bool battle, bool returning, bool entering,
                                int tick, int rank, int count, int &frame) {
  if (battle) {
    if (tick % 16 < 7 || tick % 16 > 10 || !count || tick / 16 % count != rank) return nullptr;
    frame = tick % 16 - 7;
  } else {
    if (!entering || tick >= 13) return nullptr;
    frame = tick;
  }
  Action action = battle ? Block : returning ? Heal : Summon;
  for (const auto &s : specials)
    if (id == s.id && action == s.action && frame < s.clip.frames) return &s.clip;
  return nullptr;
}
}
