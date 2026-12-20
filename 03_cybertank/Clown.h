#pragma once
#include "Feeding.h"
#include "Habitat.h"

namespace tide {

static float waypointX[3];
static float waypointY[3];

inline void visitAnemone(float dt) {
  visitIn -= dt;
  if (guest < 0) {
    if (visitIn > 0 || foodActiveCount() > 0) return;
    nest = between(0, 1) < .5f ? 0 : 1;
    float best = 1000;
    for (int a = 3; a < 6; a++) {
      float cost = fabsf(ax[a] - nestX(nest)) + fabsf(ay[a] - nestY(nest)) + between(0, 95);
      if (cost < best) { best = cost; guest = a; }
    }
    stay = 0;
  }
  if (stay <= 0) {
    if (fabsf(ax[guest] - nestX(nest)) < 6 && fabsf(ay[guest] - nestY(nest) + 12) < 4)
      stay = between(2.4f, 4.6f);
    return;
  }
  stay -= dt;
  if (stay <= 0) {
    changeIn[guest] = 0;
    guest = -1;
    stay = 0;
    visitIn = between(7, 15);
  }
}

// Fish motion now asks the new Food module for its target.  The rest of the
// wander/turn/tail behaviour is unchanged.
inline void swimClown(int i, float dt) {
  int a = i + 3;
  int id = foodTargetForFish(i, ax[a], ay[a]);
  float turn = fishTurn[i];
  if (a == guest) {
    waypointX[i] = nestX(nest) + 2.2f * sinf(phase[a] * 2);
    waypointY[i] = nestY(nest) - 12 - 1.9f * cosf(phase[a] * 3);
    speedGoal[a] = 32;
  } else if (changeIn[a] <= 0 && id < 0) {
    float sign = between(0, 1) < .6f ? -1 : 1;
    if (turn < 0) sign = -sign;
    if (ax[a] < 53) sign = 1;
    if (ax[a] > 187) sign = -1;
    waypointX[i] = limitTo(ax[a] + sign * between(34, 112), 19, 221);
    waypointY[i] = between(90, 142) + i * 33;
    changeIn[a] = between(1.7f, 4.4f);
    speedGoal[a] = between(17, 35);
  }
  float dx = waypointX[i] - ax[a], dy = waypointY[i] - ay[a];
  float speed = speedGoal[a];
  if (id >= 0) {
    const FoodPellet &p = foodPellets[id];
    dx = p.x - ax[a];
    dy = p.y - ay[a];
    float lead = limitTo((fabsf(dx) + fabsf(dy)) * .004f, .07f, .34f);
    dy += p.vy * lead;
    speed = 74;
  }
  float face = turn < 0 ? -1 : 1;
  if (fabsf(dx) > 4) face = dx < 0 ? -1 : 1;
  turn += limitTo(face - turn, -dt * 5.4f, dt * 5.4f);
  fishTurn[i] = turn;
  if (id >= 0) dx -= 14 * turn;
  float dist = sqrtf(dx * dx + dy * dy) + .001f;
  float gain = limitTo(speed / dist, 0, id >= 0 ? 7.f : 2.f);
  float drive = limitTo(turn * face, 0, 1);
  float vx = dx * gain * drive, vy = dy * gain;
  if (id < 0 && a != guest) {
    vy += 5 * sinf(phase[a] * 3 + i) + 7 * (1 - drive);
  }
  float response = limitTo(dt * (id >= 0 ? 10.f : 5.f), 0, 1);
  fishVX[i] += (vx - fishVX[i]) * response;
  fishVY[i] += (vy - fishVY[i]) * response;
  ax[a] = limitTo(ax[a] + fishVX[i] * dt, 13, 226);
  ay[a] = limitTo(ay[a] + fishVY[i] * dt, 24, 218);
  float effort = limitTo((fabsf(fishVX[i]) + fabsf(fishVY[i])) / 65.f, 0, 1);
  phase[a] = fmodf(phase[a] + dt, 6.2831853f);
  tailBeat[i] = fmodf(tailBeat[i] + dt * (6 + 14 * effort + 4 * (1 - drive)), 6.2831853f);
  if (id >= 0) {
    foodTryEat(i, id, ax[a] + 14 * turn, ay[a] + limitTo(fishVY[i] * .064f, -3, 3));
    if (foodFishTarget(i) < 0) changeIn[a] = 0;
  }
}

} // namespace tide
