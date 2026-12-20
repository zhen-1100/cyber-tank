#pragma once
#include <math.h>
#include <stdint.h>

// New feeding system.  Pellets are owned here, apart from the old shark/ray
// feeding arrays, and are always rendered on top of the fish layer.
namespace tide {

static const int FOOD_MAX = 15;

struct FoodPellet {
  float x, y, vy, phase;
  bool active;
  uint8_t radius;
};

static FoodPellet foodPellets[FOOD_MAX];
static int foodTargets[3] = {-1, -1, -1};

inline void resetFood() {
  for (int i = 0; i < FOOD_MAX; ++i) foodPellets[i].active = false;
  for (int i = 0; i < 3; ++i) foodTargets[i] = -1;
}

inline int foodActiveCount() {
  int n = 0;
  for (int i = 0; i < FOOD_MAX; ++i) if (foodPellets[i].active) ++n;
  return n;
}

// All five grains enter the visible tank immediately.  There is deliberately
// no negative-y "delayed entry": one API call must produce visible food now.
inline int feedFood() {
  int n = 0;
  for (int i = 0; i < FOOD_MAX && n < 5; ++i) {
    if (foodPellets[i].active) continue;
    FoodPellet &p = foodPellets[i];
    p.active = true;
    p.x = 94.0f + n * 13.0f + (float)random(-4, 5);
    p.y = -12.0f + n * 2.0f + (float)random(0, 2);
    p.vy = 17.0f + n * 1.4f;
    p.phase = (float)random(0, 628) / 100.0f;
    p.radius = (n == 0 || n == 3) ? 3 : 2;
    ++n;
  }
  for (int i = 0; i < 3; ++i) foodTargets[i] = -1;
  return n;
}

inline void stepFood(float dt) {
  for (int i = 0; i < FOOD_MAX; ++i) {
    FoodPellet &p = foodPellets[i];
    if (!p.active) continue;
    p.y += p.vy * dt;
    p.x += sinf(p.phase + p.y * 0.047f) * 5.0f * dt;
    if (p.x < 24.0f) p.x = 24.0f;
    if (p.x > 216.0f) p.x = 216.0f;
    if (p.y > 236.0f) p.active = false;
  }
  for (int f = 0; f < 3; ++f) {
    int id = foodTargets[f];
    if (id >= 0 && !foodPellets[id].active) foodTargets[f] = -1;
  }
}

inline bool foodClaimedByOther(int id, int fish) {
  for (int f = 0; f < 3; ++f) {
    if (f != fish && foodTargets[f] == id) return true;
  }
  return false;
}

inline int foodTargetForFish(int fish, float x, float y) {
  int id = foodTargets[fish];
  if (id >= 0 && (!foodPellets[id].active || foodClaimedByOther(id, fish))) id = -1;
  if (id < 0) {
    float best = 1.0e18f;
    for (int i = 0; i < FOOD_MAX; ++i) {
      if (!foodPellets[i].active || foodClaimedByOther(i, fish)) continue;
      float dx = foodPellets[i].x - x;
      float dy = foodPellets[i].y - y;
      float d = dx * dx + dy * dy;
      if (d < best) { best = d; id = i; }
    }
  }
  foodTargets[fish] = id;
  return id;
}

inline int foodFishTarget(int fish) {
  int id = foodTargets[fish];
  return (id >= 0 && foodPellets[id].active) ? id : -1;
}

inline void foodTryEat(int fish, int id, float mx, float my) {
  if (id < 0 || !foodPellets[id].active) return;
  float dx = foodPellets[id].x - mx;
  float dy = foodPellets[id].y - my;
  float r = 4.0f + foodPellets[id].radius;
  if (dx * dx + dy * dy > r * r) return;
  foodPellets[id].active = false;
  foodTargets[fish] = -1;
}

// The last compositing pass.  Nothing in the tank is allowed to cover the
// pellets: the fish and the purple coral are drawn first.
inline void drawFood(uint16_t *frame) {
  for (int i = 0; i < FOOD_MAX; ++i) {
    const FoodPellet &p = foodPellets[i];
    if (!p.active) continue;
    int cx = (int)(p.x + 0.5f);
    int cy = (int)(p.y + 0.5f);
    int r = p.radius;
    int r2 = r * r;
    for (int dy = -r; dy <= r; ++dy) {
      for (int dx = -r; dx <= r; ++dx) {
        int d = dx * dx + dy * dy;
        if (d > r2) continue;
        int x = cx + dx, y = cy + dy;
        if (x < 0 || x >= 240 || y < 0 || y >= 240) continue;
        uint16_t c = (d == 0) ? 0xfff4 : (d <= r2 / 3) ? 0xffc0 : 0xfdaa;
        frame[y * 240 + x] = c;
      }
    }
  }
}

} // namespace tide
