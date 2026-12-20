#pragma once
#include "Feeding.h"
#include "Clown.h"
#include "Shark.h"
namespace tide {
// shared
// Ease into each turn without discontinuities at the loop boundary.
inline float heading(float q) {
  return q-.29f*sinf(2*q)+.08f*sinf(q+.45f);
}
inline void fin(float dir,float span,float beat,float roll,float power,int side) {
  float gain=.84f+.16f*side*dir;
  float a0=dir*17, b0=-dir*20;
  float front0=-4*span, back0=4*span;
  for(int k=1;k<=42;k++) {
    float u=k/42.f, w=1-u;
    // The trailing edge follows the leading edge. Both meet at the tip.
    float wave=beat-1.2f*u-1.22f*u*u+.12f*side*span;
    float lift=power*u*(.42f+.58f*u);
    float bend=sinf(wave), bank=side*roll*u;
    float across=side*43*u*span*(1-.12f*bend*bend*u);
    float sweep=-19*u*u-4*u*u*u*cosf(wave);
    float a=dir*(sweep+17*w*(1+u))+across;
    float b=dir*(sweep-20*w*w)+across;
    float depth=4*span*w*(1+u);
    float front=bank+lift*bend-depth;
    float back=bank+lift*sinf(wave-1.35f*w)+depth+3*u*w;
    // Fade out the roots where both wings project across the torso.
    float rim=u*(2-u);
    move(a,front); trace(b,back,gain*(32+67*rim),1.19f);
    move(a0,front0); trace(a,front,gain*(81+173*rim),1.44f);
    move(b0,back0); trace(b,back,gain*(58+130*rim),1.23f);
    if(k%6==0 && k<38) bead(.69f*a+.31f*b,.69f*front+.31f*back,1.18f,gain*(60+158*rim));
    a0=a; b0=b; front0=front; back0=back;
  }
}
inline float strokeAngle(float p) {
  return 7*p+.66f*sinf(2*p+.5f)+.25f*cosf(3*p);
}
inline float course(float p) {
  return p-.075f*sinf(2*p)+.08f*sinf(p+.6f)-.014f*cosf(strokeAngle(p)-.5f);
}
inline void stepTank(float dt) {
  stepFlow(dt);
  swimShark(dt);
  float p=phase[2], q=course(p), stroke=strokeAngle(p);
  float beat=stroke-.35f*sinf(stroke-1.6f);
  float y=149+13*sinf(2*q+.27f)+7*cosf(q+.6f)+2*sinf(beat-1.7f);
  forage(2,dt,120+65*sinf(q),y+depthShift[2],heading(q+.065f));
  visitAnemone(dt);
  for(int i=0;i<3;i++) swimClown((leadFish+i)%3,dt);
}
inline void glider(float p) {
  float stroke=strokeAngle(p);
  float beat=stroke-.35f*sinf(stroke-1.6f);
  float q=course(p);
  float dir=cosf(facing), span=sinf(facing);
  float roll=7+8*span*span+3*sinf(3*q-.85f);
  float power=17+4*cosf(2*q-.35f)+3*sinf(3*p);
  float pitch=.21f*cosf(2*q+.64f)-.09f*sinf(q)+.04f*cosf(beat-.8f);
  pose(ax[2],ay[2],pitch*dir);
  float size=.95f+.1f*cosf(q);
  co*=size; si*=size;
  // Accumulate earlier headings along the flexible tail.
  float tx=-21*dir, ty=1;
  move(tx,ty);
  for(int j=1;j<=24;j++) {
    float t=j/24.f;
    tx-=1.73f*cosf(facing+heading(q+.065f-.85f*t)-heading(q+.065f));
    ty+=.21f+.44f*sinf(5*p-4*t)+.52f*t*cosf(2*q-1.7f*t);
    trace(tx,ty,150-54*t,1.38f-.4f*t);
  }
  fin(dir,span,beat,roll,power,-1);
  // Keep the back and belly below the moving wing highlights.
  float half=sqrtf(23*23*dir*dir+11*11*span*span);
  for(int i=-26;i<=26;i++) {
    float t=i/26.f, r=sqrtf(1-t*t), x=half*t;
    float y=-6.6f*r*(1+.66f*t*dir), base=4.2f*r*(1+.7f*t*dir);
    move(x,y); trace(x,base,42+10*t*dir,1.2f);
    spot(ox+x*co-y*si,oy+x*si+y*co,1.13f,94+18*t*dir);
    spot(ox+x*co-base*si,oy+x*si+base*co,1.14f,111+20*t*dir);
  }
  fin(dir,span,beat,roll,power,1);
  for(int i=-1;i<=1;i+=2) {
    float x=18*dir+i*7*span;
    move(x,-1+i*.8f); trace(x+7*dir+i*2*span,-2+i*1.7f,140,1.42f);
    trace(x+10*dir+i*span,-5+i*1.9f,181,1.25f);
    bead(x-2*dir,-4+i*.55f,1.48f,226);
  }
}
}
