#pragma once
#include "Light.h"
namespace tide {
// shared
inline void manta(float p) {
  float flap=3*p, turn=.51f*cosf(p)-.23f;
  pose(119+14*sinf(p),108+13*sinf(2*p+.4f)+5*cosf(flap),turn);
  move(0,32);
  for(int k=1;k<=36;k++) {
    float u=k/36.f;
    float lag=32*(cosf(p)-cosf(p-1.7f*u));
    trace(u*(lag+13*sinf(flap-5*u)),32+72*u,213-93*u,2.28f-1.25f*u);
  }
  for(int side=-1;side<=1;side+=2) {
    // One spanwise wave drives both edges, veins and spotted markings.
    float x0=0, front0=-38, back0=43;
    for(int k=0;k<=100;k++) {
      float u=k*.01f, wave=flap-3.9f*u+side*.41f*sinf(p);
      float lift=sinf(wave);
      float x=side*u*(98-14*lift*lift+side*5*sinf(p));
      float bend=29*u*u*lift;
      float front=-38+43*u*u+8*u+bend;
      float back=43-60*u+30*u*u+bend+10*u*(1-u)*sinf(wave-1.8f);
      move(x,front);
      trace(x,back,37+40*cosf(wave)*cosf(wave)+24*(1-u),1.55f);
      if(k>0) {
        move(x0,front0); trace(x,front,245-22*u,1.86f);
        move(x0,back0); trace(x,back,155+60*u,1.48f);
        for(int j=1;j<=3;j++) {
          float f=.24f*j;
          move(x0,front0+f*(back0-front0));
          trace(x,front+f*(back-front),100+34*sinf(wave+j),1.08f);
        }
      }
      if(k>=21 && k<84 && k%7==0) {
        bead(x,front+(back-front)*(.18f+.09f*sinf(k)),1.95f-.6f*u,234);
        bead(x,front+(back-front)*(.5f+.1f*cosf(k)),1.46f,189);
      }
      x0=x; front0=front; back0=back;
    }
    // Cephalic fins, eyes, shoulder arcs.
    move(side*19,-35);
    trace(side*17,-46,231,2.6f); trace(side*19,-54,239,2.1f);
    trace(side*12,-49,182,1.57f); trace(side*9,-38,179,1.72f);
    bead(side*20,-32,3.25f,255);
    move(side*20,-31);
    for(int j=1;j<=30;j++) {
      float t=j/30.f;
      trace(side*(20*(1-t)+5*sinf(5*t)),-31+67*t,202-88*t,1.62f);
    }
    for(int j=0;j<5;j++) bead(side*(9-j),-21+j*7,1.65f,207-j*14);
  }
  move(0,-27); trace(0,35,124,1.94f);
}
}
