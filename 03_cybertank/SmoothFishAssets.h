#pragma once
#include <stdint.h>

// 2 amplitude sets (calm/feeding), 16 tail phases each, 38x22.
// The source is the exact original 19x11 clownArt, Scale2x upscaled, with
// the original tail bend applied per source column. No new colors or shapes.
extern const uint16_t SMOOTH_FISH_COLOR[26752];
extern const uint8_t  SMOOTH_FISH_ALPHA[26752];
