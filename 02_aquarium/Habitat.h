#pragma once
#include "Light.h"
namespace tide {
// shared
inline void bank(int group,int low,int mid,int high) {
  for(int i=0;i<64;i++) {
    int a=i<20?0:i<47?low:mid, b=i<20?low:i<47?mid:high;
    int t=i<20?int(i*3.2f):i<47?int((i-20)*2.37f):(i-47)*4;
    int r=ramp(a>>16,b>>16,t), g=ramp((a>>8)&255,(b>>8)&255,t);
    int v=ramp(a&255,b&255,t);
    colors[group*64+i]=((r>>3)<<11)|((g>>2)<<5)|(v>>3);
  }
}
// The same travelling current bends the leaves and carries bubbles sideways.
inline float current(float x,float p) {
  return .72f*sinf(p*2-x*.025f)+.28f*sinf(p*3+x*.043f);
}
inline void fronds(float x,float y,float size,float p,float intensity) {
  pose(x,y,0);
  float flow=current(x,p), back=intensity<.6f?1.f:0.f;
  for(int i=-2;i<=2;i++) {
    float h=size*(1-.14f*fabsf(i)+.13f*sinf(4*i+x));
    float lean=i*size*.175f, phase=2*p-x*.025f+i*.55f;
    float edge=i*1.6f-.3f, prevY=0;
    move(i*1.6f,0);
    int steps=1+int(h*.62f);
    for(int k=1;k<=steps;k++) {
      float t=float(k)/steps, ripple=sinf(phase-t*5.2f);
      float bend=.14f*flow*t*t+.11f*ripple*t+.042f*t*t*sinf(4*p-7*t+i);
      float a=i*1.6f+lean*t*t+size*bend;
      float b=-h*t+size*bend*bend*.64f;
      float width=.66f+size*(.036f-.018f*back)*sinf(3.14159f*t);
      trace(a,b,intensity*(68+46*t+16*ripple),width);
      if(!back) {
        move(edge,prevY);
        edge=a-.5f*width; prevY=b;
        trace(edge,b,intensity*(99+49*t+18*ripple),1.08f);
        move(a,b);
      }
    }
  }
}
inline void bubbles(float p,int nearLayer) {
  ink=3;
  int count=nearLayer?8:14;
  for(int i=0;i<count;i++) {
    float seed=i*2.39996f+nearLayer;
    float source=nearLayer?(i<4?32.f:207.f):16.f+(i*83)%208;
    float speed=nearLayer?(i%3==0?3.f:2.f):1.f;
    float offset=nearLayer?.28f*int(i/2)+.054f*(i%2):i*.381966f;
    float u=fmodf(offset+speed*p/6.2831853f,1.f);
    float t=u*(.84f+.16f*u);
    float x=source+4*cosf(seed)+6*sinf(seed+13*t)+9*t*current(source,p);
    float y=221-224*t;
    float fade=1-(1-u)*(1-u)*(1-u)*(1-u);
    fade=(fade*3<1?fade*3:1)*((1-u)*9<1?(1-u)*9:1);
    float r=(nearLayer?2.65f+.62f*(i%3):1.15f+.34f*(i%3))*(.82f+.32f*t);
    if(!nearLayer) {
      spot(x,y,r,fade*(52+13*sinf(3*p+seed)));
      spot(x-.4f*r,y-.4f*r,.96f,fade*99);
      continue;
    }
    float ry=r*(.94f+.085f*sinf(6*p+seed));
    pose(x,y,0); move(r,0);
    for(int j=1;j<=16;j++) {
      float angle=.39269908f*j, sn=sinf(angle), cs=cosf(angle);
      trace(r*cs,ry*sn,fade*(96-30*(sn+cs)),.97f);
    }
    spot(x-.58f*r,y-.68f*ry,1.28f,fade*214);
    spot(x+.46f*r,y+.77f*ry,.97f,fade*134);
  }
}
inline float nestX(int n) { return n==0?72.f:165.f; }
inline float nestY(int n) { return n==0?229.f:226.f; }
// Short foreground tentacles can cross bright white stripes, unlike peak blending.
inline void tentacleDot(float x,float y,float radius,int shade) {
  int cx=int(x+.5f), cy=int(y+.5f);
  for(int j=cy-2;j<=cy+2;j++) for(int k=cx-2;k<=cx+2;k++) {
    float r=(x-k)*(x-k)+(y-j)*(y-j);
    if(r<radius*radius && j>=0 && j<240 && k>=0 && k<240)
      light[j*240+k]=shade-(r>1.3f?2:r>.52f?1:0);
  }
}
inline void anemones(float p,int front) {
  // Unused plant shades between the leaves and the clownfish palette.
  colors[45]=0x3069; colors[46]=0x50cc; colors[47]=0x70f0;
  colors[48]=0x9952; colors[49]=0xb9d4; colors[50]=0xda77;
  colors[51]=0xeb39; colors[52]=0xfc1b; colors[53]=0xfd1c; colors[54]=0xfe5e;
  for(int n=0;n<2;n++) {
    float cx=nestX(n), cy=nestY(n), flow=current(cx,p);
    int count=front?4:5;
    for(int j=-count;j<=count;j++) {
      float u=float(j)/count, seed=j*2.4f+3*n+front;
      float height=(front?13:22)+3*sinf(seed)-5*u*u;
      float angle=2*p+seed, sway=3*flow+2*sinf(angle);
      for(int k=0;k<=20;k++) {
        float t=k*.05f;
        float x=cx+u*(7+10*t)+t*(sway*t+2.4f*sinf(angle-4*t));
        float y=cy-height*t+t*1.35f*cosf(angle+2*t)-2*u*u;
        int shade=(front?49:47)+int(3*t);
        tentacleDot(x,y,k==20?1.96f:1.7f-.51f*t,k==20?shade+2:shade);
      }
    }
  }
}
inline void habitat(float p) {
  bank(0,0x064346,0x1aded0,0xc2ffe8);
  bank(1,0x192c57,0x77abdf,0xf4fcff);
  bank(2,0x282470,0x9d84ff,0xffdfff);
  bank(3,0x072e78,0x12cffa,0xc4ffff);
  ink=3;
  plankton(p);
  bubbles(p,0);
  fronds(32,225,74,p,.44f); fronds(78,226,29,p,.35f);
  fronds(157,227,34,p,.36f); fronds(199,223,69,p,.45f);
  ink=0;
  fronds(18,226,55,p,1); fronds(52,231,26,p,.87f);
  fronds(219,228,65,p,1); fronds(185,230,30,p,.92f);
  fronds(132,234,16,p,.83f);
  for(int j=0;j<3;j++) {
    pose(0,0,0); move(0,226+6*j);
    for(int k=1;k<=48;k++) {
      float x=5*k,y=226+6*j+3*sinf(x*.049f+j*4)+2*sinf(x*.12f);
      trace(x,y,41-7*j,1.15f);
    }
  }
  for(int i=0;i<81;i++) {
    float x=(i*79)%241, y=228+(i*17)%11+3*sinf(x*.06f);
    ink=i%3==0?3:0;
    spot(x,y,1+(i%4)*.46f,60+(i*29)%62);
  }
  bubbles(p,1);
}
}
