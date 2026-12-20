#pragma once
#include "Light.h"
#include "Food.h"

namespace tide {

// Remaining shared state for the original aquarium motion.  Fish feeding is
// implemented separately in Food.h; there are no shark/ray food arrays here.
static float ax[6];
static float ay[6];
static float phase[6];
static float rate[6];
static float speedGoal[6];
static float depthGoal[6];
static float depthShift[6];
static float changeIn[6];
static float fishTurn[3];
static float fishVX[3];
static float fishVY[3];
static float tailBeat[3];
static int guest = -1, nest = 0;
static float visitIn = 0, stay = 0;
static int rngState = 1;
static float facing = 0;
static float bellClock[2];
static float pursuit[2];
static float bellVX[2];
static float bellVY[2];
static float trail[2];

inline float pulseAngle(float angle) {
  return angle - .42f * sinf(angle - 1.55f);
}

inline float between(float lo, float hi) {
  rngState = (rngState * 25173 + 13849) & 65535;
  return lo + (hi - lo) * (rngState / 65536.f);
}

inline float limitTo(float x, float lo, float hi) {
  return x < lo ? lo : x > hi ? hi : x;
}

inline void startTank(int seed) {
  rngState = seed & 65535;
  facing = 0;
  guest = -1;
  nest = 0;
  stay = 0;
  visitIn = 3 + (rngState % 40) * .05f;
  resetFood();
  for (int a = 0; a < 6; ++a) {
    ax[a] = a == 0 ? 58 : a == 1 ? 194 : 122;
    ay[a] = a == 0 ? 51 : a == 1 ? 82 : 156;
    phase[a] = between(0, .24f);
    rate[a] = 1;
    changeIn[a] = 0;
    speedGoal[a] = 1;
    depthGoal[a] = 0;
    depthShift[a] = 0;
    pursuit[a] = 0;
    if (a == 1) {
      bellClock[a] = a * 2.5f + phase[a];
      bellVX[a] = 0;
      bellVY[a] = 0;
      trail[a] = 0;
    }
    if (a >= 3) {
      fishTurn[a - 3] = a == 3 ? 1 : -1;
      fishVX[a - 3] = 12 * fishTurn[a - 3];
      fishVY[a - 3] = 0;
      tailBeat[a - 3] = a;
      ax[a] = a == 3 ? 44 : a == 4 ? 182 : 84;
      ay[a] = a == 3 ? 123 : a == 4 ? 175 : 199;
    }
  }
}

// The jellyfish ignores food and just drifts around its own corner.
inline void driftBell(int a, float dt, float homeX, float homeY) {
  pursuit[a] += (0.0f - pursuit[a]) * dt * 2.0f;
  float tempo = 2.47f * (.62f + .38f * rate[a]);
  bellClock[a] = fmodf(bellClock[a] + tempo * dt, 6.2831853f);
  float beat = pulseAngle(bellClock[a]);
  float dx = homeX - ax[a], dy = homeY - ay[a];
  float speed = 15.0f * (1 + .24f * sinf(beat));
  float gain = limitTo(speed / (sqrtf(dx * dx + dy * dy) + .01f), 0, 1.2f);
  float response = dt * 2.3f;
  bellVX[a] += (dx * gain - bellVX[a]) * response;
  bellVY[a] += (dy * gain - bellVY[a]) * response;
  trail[a] += (bellVX[a] - trail[a]) * dt * 1.8f;
  ax[a] = limitTo(ax[a] + dt * bellVX[a], 30, 210);
  ay[a] = limitTo(ay[a] + dt * bellVY[a], 32, 112);
}

inline void stepFlow(float dt) {
  stepFood(dt);
  for (int a = 0; a < 6; ++a) {
    // Fish also use changeIn to choose new waypoints; the old loop only
    // updated the non-fish slots, which left the fish parked forever.
    changeIn[a] -= dt;
    if (a >= 3) continue;
    if (changeIn[a] <= 0) {
      changeIn[a] = between(3, 7);
      speedGoal[a] = between(.68f, 1.26f);
      depthGoal[a] = between(-16, 16);
    }
    rate[a] += (speedGoal[a] - rate[a]) * dt * .75f;
    depthShift[a] += (depthGoal[a] - depthShift[a]) * dt * .58f;
    phase[a] = fmodf(phase[a] + dt * rate[a] * (a == 2 ? .2617994f : .5235988f), 6.2831853f);
  }
  driftBell(1, dt, 168 + 30 * sinf(phase[1] + .9f),
            73 + 11 * sinf(2 * phase[1] + 1) + depthShift[1]);
}

} // namespace tide
