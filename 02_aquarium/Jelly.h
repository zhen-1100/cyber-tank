#pragma once
#include "Light.h"
namespace tide {
// shared
inline void jelly(float p) {
  float beat=4*p, pulse=cosf(beat);
  float w=54+7*pulse, h=44-5*pulse;
  pose(120+20*sinf(p),89+9*sinf(2*p)-6*sinf(beat),.14f*cosf(p));
  // Long filaments and shorter, ruffled oral arms. The wave travels down.
  for(int i=-5;i<=5;i++) {
    float root=i*.157f, length=110-30*root*root+11*cosf(i*3.9f);
    int frill=(i==-1 || i==1);
    if(frill) length=77;
    move(root*w,0);
    for(int k=1;k<=38;k++) {
      float u=k/38.f, wave=beat-6*u;
      float drift=16*sinf(2*p-4*u+i*.42f)-18*cosf(p-1.8f*u);
      float x=root*(54+7*cosf(beat-u*4))+u*drift+(2+6*u)*sinf(wave+i*1.8f)*u;
      if(frill) x+=4*u*sinf(beat-31*u+i);
      float y=u*(length+4*sinf(wave+i));
      float v=139+53*cosf(wave+i*1.27f)+25*cosf(i*2.2f)-31*u;
      trace(x,y,frill?185-70*u:v,frill?3.4f-2*u:1.5f-.48f*u);
      if((k+i*2)%15==0) bead(x,y,1.5f,v+47);
    }
  }
  // Draw translucent tissue as a set of curved parallels.
  for(int j=0;j<=50;j++) {
    float s=j/50.f, r=w*sqrtf(1-s*s);
    move(-r,-s*h);
    for(int k=1;k<=12;k++) {
      float u=k/6.f-1;
      float v=39+48*s*s+24*u*u+25*cosf(s*6+beat)*s;
      trace(u*r,-h*s+8*(1-u*u)*(1-s),v,1.36f);
    }
  }
  for(int i=-3;i<=3;i++) {
    float q=i/3.f;
    move(0,-h);
    for(int k=1;k<=25;k++) {
      float t=k*.062832f, x=q*w*sinf(t);
      trace(x,-h*cosf(t)+7*(1-q*q)*sinf(t),i*i==9?243:124+22*cosf(t*4+i),i*i==9?1.9f:1.13f);
    }
  }
  // Four luminous lobes inside the bell.
  for(int i=0;i<4;i++) {
    float angle=i*1.5707963f+.26f*sinf(p);
    for(int k=0;k<=22;k++) {
      float a=angle+k*.2855993f;
      float x=w*(.22f*cosf(angle)+.144f*cosf(a));
      float y=h*(-.34f+.16f*sinf(angle)+.107f*sinf(a));
      if(k==0) move(x,y); else trace(x,y,200+22*sinf(beat+a),1.62f);
    }
  }
  for(int i=0;i<=88;i++) {
    float a=i*.03569992f, t=sinf(a);
    float x=-w*cosf(a), y=t*(9+2*cosf(a*16)+1.2f*sinf(beat-a*5));
    if(!i) move(x,y); else trace(x,y,228+23*t,1.75f);
    if(i%4==0) bead(x,y-4*t,1.5f,236);
  }
  for(int i=1;i<=28;i++) {
    float a=i*2.4f, s=.33f+.57f*((i*13)%29)/29.f;
    bead(.87f*w*cosf(a)*sqrtf(1-s*s),-s*h,1.37f,175+57*sinf(beat+i));
  }
}
}
