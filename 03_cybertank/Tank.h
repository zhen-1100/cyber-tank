#pragma once
#include "Habitat.h"
#include "Glider.h"
#include "Clown.h"
namespace tide {
// shared
inline void moon(int a,float s) {
  float beat=pulseAngle(bellClock[a]), drift=phase[a]+a*2.1f;
  float w=s*(18+3.7f*cosf(beat)), h=s*(15-2.4f*cosf(beat));
  float lean=.008f*bellVX[a]+.055f*sinf(drift*2);
  float bob=(5.6f-2.6f*pursuit[a])*cosf(beat-.42f);
  pose(ax[a],ay[a]+bob,lean);
  // All seven strands share the same delayed bell widths.
  float widths[19];
  for(int k=1;k<=18;k++) widths[k]=s*(18+3.7f*cosf(pulseAngle(bellClock[a]-2.6f*k/18.f)))*.26f;
  for(int j=-3;j<=3;j++) {
    float root=w*j*.26f, len=s*(38+6*cosf(j*2.4f)-j*j);
    move(root,0);
    for(int k=1;k<=18;k++) {
      float t=k/18.f, lag=bellClock[a]-2.6f*t;
      float wave=lag-2.4f*t+j*1.4f;
      float dx=4*sinf(wave)-5*cosf(drift-1.8f*t)+2*sinf(lag-10*t+j)-.24f*trail[a]*t;
      float delayed=widths[k]*j;
      float stretch=t*(2.3f*sinf(lag)-.12f*bellVY[a]);
      float v=163+37*cosf(wave)-37*t;
      trace(delayed+s*t*dx,len*t+stretch+1.6f*t*sinf(wave),v,j%2==0?1.07f:1.39f);
    }
  }
  for(int i=-18;i<=18;i++) {
    float u=i/18.f, r=sqrtf(1-u*u);
    move(w*u,-h*r); trace(w*u,2*r,57+36*u*u,1.27f);
  }
  for(int j=-2;j<=2;j++) {
    move(0,-h);
    for(int k=1;k<=15;k++) {
      float a=k*.10471976f;
      trace(.5f*j*w*sinf(a),-h*cosf(a)+(4-j*j)*.62f*sinf(a),j*j==4?238:150,j*j==4?1.55f:1.06f);
    }
  }
  move(-w,0);
  for(int i=1;i<=36;i++) {
    float a=i*.08726646f;
    trace(-w*cosf(a),(2.8f+cosf(12*a))*sinf(a),245,1.32f);
    if(i%6==3) bead(-w*cosf(a),-3*sinf(a),1.28f,225);
  }
}
inline void tank(float orbit) {
  float p=fmodf(2*orbit,6.2831853f);
  habitat(p);
  ink=2; moon(1,.79f);
  ink=3;
  anemones(p,0);
}

// The front anemones are the purple foreground coral. They must cover the
// fish, so this pass runs after the new fish sprites have been composited.
inline void drawFrontAnemones(uint16_t *frame, float orbit) {
  float p = fmodf(2 * orbit, 6.2831853f);
  // The two front anemones only live in this bottom strip. Clear/composite
  // just that region instead of touching the whole 240x240 light buffer.
  const int x0 = 16, y0 = 176, w = 216, h = 64;
  for (int y = y0; y < y0 + h; ++y) {
    memset(light + y * 240 + x0, 0xff, w);
  }
  ink = 3;
  anemones(p, 1);
  for (int y = y0; y < y0 + h; ++y) {
    for (int x = x0; x < x0 + w; ++x) {
      int i = y * 240 + x;
      if (light[i] != 0xff) frame[i] = colors[light[i]];
    }
  }
}
}
