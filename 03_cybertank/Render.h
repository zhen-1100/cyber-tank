#pragma once
#include "Jelly.h"
#include "Manta.h"
#include "Tank.h"
namespace tide {
// shared
inline void render(int ray,float cycle) {
  erase();
  float p=cycle*6.2831853f;
  if(ray==2) { tank(p); return; }
  ink=-1; palette(ray);
  plankton(p);
  if(ray) manta(p); else jelly(p);
}
}
