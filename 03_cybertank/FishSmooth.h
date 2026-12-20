#pragma once
#include "Feeding.h"
#include "SmoothFishAssets.h"

namespace tide {

inline uint16_t smoothFishBlend(uint16_t dst, uint16_t src, uint8_t a) {
  if (a == 0) return dst;
  if (a == 255) return src;
  int dr = (dst >> 11) & 31, dg = (dst >> 5) & 63, db = dst & 31;
  int sr = (src >> 11) & 31, sg = (src >> 5) & 63, sb = src & 31;
  int r = dr + ((sr - dr) * a) / 255;
  int g = dg + ((sg - dg) * a) / 255;
  int b = db + ((sb - db) * a) / 255;
  return (uint16_t)((r << 11) | (g << 5) | b);
}

// Draw the exact original clownfish art at 2x logical resolution.
// Scale2x smooths diagonal edges; the old width, tilt, tail and palette stay.
inline void drawSmoothFish(uint16_t *frame) {
  const int W = 38, H = 22;
  for (int a = 3; a < 6; ++a) {
    int i = a - 3;
    int set = foodFishTarget(i) >= 0 ? 1 : 0;
    int ff = (int)(tailBeat[i] * 16.0f / 6.2831853f + 0.5f) & 15;
    const uint16_t *col = SMOOTH_FISH_COLOR + (set * 16 + ff) * W * H;
    const uint8_t *alp = SMOOTH_FISH_ALPHA + (set * 16 + ff) * W * H;

    int turn = fishTurn[i] >= 0 ? 1 : -1;
    float width = .48f + .52f * fabsf(fishTurn[i]);
    float tilt = limitTo(fishVY[i] * .009f, -.42f, .42f);
    int cx = (int)(ax[a] + .5f), cy = (int)(ay[a] + .5f);

    for (int sy = 0; sy < H; ++sy) {
      for (int sx = 0; sx < W; ++sx) {
        uint8_t a8 = alp[sy * W + sx];
        if (!a8) continue;
        int dx = sx - W / 2;
        int px = cx + turn * (int)(dx * width);
        int py = cy + (sy - H / 2) + (int)(dx * tilt);
        if (px < 0 || px >= 240 || py < 0 || py >= 240) continue;
        frame[py * 240 + px] = smoothFishBlend(frame[py * 240 + px], col[sy * W + sx], a8);
      }
    }
  }
}

} // namespace tide
