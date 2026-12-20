#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace tide {
static uint8_t light[240 * 240];
static uint16_t colors[256];
static int ink; // -1: full palette, 0..3: 64-level banks for the tank
static float ox, oy, co, si, lastX, lastY;
inline void erase() { memset(light, 0, sizeof(light)); }
// shared
inline int ramp(int a, int b, int u) {
  return (a * (64-u) + b * u) >> 6;
}
inline void palette(int ray) {
  for (int i=0; i<256; ++i) {
    int u=i&63;
    int a=ray ? 0x052858 : 0x271561;
    int b=ray ? 0x087bc8 : 0x9640e8;
    int c=ray ? 0x21f5de : 0xff72bb;
    int lo=i<64 ? 0 : i<128 ? a : i<192 ? b : c;
    int hi=i<64 ? a : i<128 ? b : i<192 ? c : 0xffffff;
    int r=ramp(lo>>16,hi>>16,u);
    int g=ramp((lo>>8)&255,(hi>>8)&255,u);
    int blue=ramp(lo&255,hi&255,u);
    colors[i]=((r>>3)<<11)|((g>>2)<<5)|(blue>>3);
  }
}
inline void pose(float x,float y,float angle) {
  ox=x; oy=y; co=cosf(angle); si=sinf(angle);
}
// Peak blending keeps the same brightness at the joins of a curve.
inline void spot(float x,float y,float radius,float power) {
  int l=int(x-radius), r=int(x+radius), top=int(y-radius), bot=int(y+radius);
  float gain=power/(radius*radius);
  for(int j=top<0?0:top; j<=bot && j<240; ++j) {
    float row=power-(y-j)*(y-j)*gain;
    if(row<=0) continue;
    for(int i=l<0?0:l; i<=r && i<240; ++i) {
      float v=row-(x-i)*(x-i)*gain;
      int index=j*240+i;
      if(ink<0) {
        if(v>light[index]) light[index]=int(v>255?255:v);
      } else if(v>3 && v>((light[index]&63)<<2)) {
        light[index]=(ink<<6)|(int(v>255?255:v)>>2);
      }
    }
  }
}
inline void bead(float x,float y,float radius,float power) {
  float a=ox+x*co-y*si, b=oy+y*co+x*si;
  spot(a,b,radius*2.8f,power*.31f);
  spot(a,b,radius,power);
}
inline void move(float x,float y) {
  lastX=ox+x*co-y*si; lastY=oy+y*co+x*si;
}
inline void trace(float x,float y,float power,float width) {
  float a=ox+x*co-y*si, b=oy+y*co+x*si;
  float dx=a-lastX, dy=b-lastY;
  float major=fabsf(dx)>fabsf(dy)?fabsf(dx):fabsf(dy);
  int n=1+int(major*1.12f);
  for(int k=1;k<=n;k++) {
    float t=float(k)/n, sx=lastX+dx*t, sy=lastY+dy*t;
    if(power>94 && (k&1)) spot(sx,sy,width*2.7f,power*.24f);
    spot(sx,sy,width,power);
  }
  lastX=a; lastY=b;
}
inline void plankton(float phase) {
  for(int i=0;i<54;i++) {
    int hash=(i*113+i*i*31)%997;
    float x=5+(hash*41)%230+3*sinf(phase+i);
    float y=fmodf(240+(hash*19)%240-240*phase/6.2831853f,240.f);
    float v=48+28*sinf(phase*2+i*7);
    spot(x,y,i%6==0?1.7f:1.1f,v);
    if(i%9==0) spot(x,y,3,v*.34f);
  }
}
}
