#pragma once
#include "Feeding.h"
namespace tide {
// shared
inline void swimShark(float dt) {
  int previous=target[0], id=chooseFood(0);
  float x=ax[0], y=ay[0], p=phase[0];
  // Leave space for the glide into the bend, even during a fast stroke.
  float lead=limitTo(fabsf(sharkVX)*1.19f,14,36);
  int dir=sharkSide;
  float ty=55+14*sinf(p-.6f)+6*sinf(2*p)+.64f*depthShift[0];
  if(id>=0) {
    float gap=px[id]-x;
    // Keep the chosen approach while the pellet drifts past the snout.
    if(id!=previous && fabsf(gap)>12) dir=gap>0?1:-1;
    if(px[id]<70) dir=-1;
    if(px[id]>170) dir=1;
    ty=limitTo(py[id]+.14f*fall[id]-2,27,134);
  } else {
    if(x>188-lead) dir=-1;
    if(x<52+lead) dir=1;
    float nearBell=limitTo((80-fabsf(x-ax[1]))/45,0,1);
    ty-=nearBell*limitTo(ty+30-ay[1],0,22);
  }
  if(dir!=sharkSide) {
    // Reversing mid-bend must not flip the tail to the other side.
    if(sinf(sharkYaw)<.05f) sharkArc=y<56?1.f:-1.f;
    sharkSide=dir;
  }
  // Ease into the turn and brake before the new heading. Keep angular momentum
  // if a feeding target interrupts a patrol turn.
  float goal=dir>0?0:3.14159265f;
  float turnRate=id>=0?2.64f:1.32f+.24f*sharkDrive;
  float desired=limitTo((goal-sharkYaw)*(id>=0?3.6f:2.2f),-turnRate,turnRate);
  sharkSpin+=(desired-sharkSpin)*dt*(id>=0?8.f:5.6f);
  sharkYaw=limitTo(sharkYaw+dt*sharkSpin,0,3.14159265f);
  sharkSpine+=(sharkYaw-sharkSpine)*dt*4.6f;
  sharkTail+=(sharkSpine-sharkTail)*dt*3.7f;
  float d=cosf(sharkYaw), bank=sinf(sharkYaw);
  float drive=.5f+.5f*sinf(3*p+.4f*sinf(p));
  sharkDrive+=((id>=0?1.f:drive*drive)-sharkDrive)*dt*3;
  float vx=d*(14+10*sharkDrive)*rate[0]*(1-.17f*bank);
  float vy=limitTo((ty-y)*(id>=0?4.3f:1.2f),-32,32);
  if(id>=0) {
    float approach=limitTo(dir*d,0,1);
    float chase=limitTo((px[id]-26*dir-x)*3,-48,48);
    vx=vx*(1-approach)+chase*approach;
  } else {
    vy=vy*(1-.86f*bank)+sharkArc*15*bank;
  }
  float response=dt*(id>=0?6.f:2.5f);
  sharkVX+=(vx-sharkVX)*response;
  sharkVY+=(vy-sharkVY)*response;
  ax[0]=limitTo(x+dt*sharkVX,45,195); ay[0]=limitTo(y+dt*sharkVY,27,135);
  sharkPitch+=(limitTo(sharkVY*.016f,-.29f,.29f)-sharkPitch)*dt*4;
  sharkBeat=fmodf(sharkBeat+dt*(2.35f+2.75f*sharkDrive+.024f*fabsf(sharkVX)),6.2831853f);
  if(id>=0 && dir*d>.9f) {
    float tilt=d*sharkPitch+.12f*(cosf(sharkSpine)-d), snout=26*d;
    takeBite(0,id,ax[0]+snout*cosf(tilt)-2*sinf(tilt),ay[0]+2*cosf(tilt)+snout*sinf(tilt));
  }
}

// Project each curved pectoral separately so the far fin slips behind the belly.
inline void sharkFin(float d,float span,float beat,int side) {
  float lift=3*sinf(beat-.6f)+side*5*span;
  float power=148+73*side*d;
  float prevX=9*d, prevY=2;
  for(int j=1;j<=18;j++) {
    float t=j/18.f, w=1-t;
    float x=d*(9-14*t-9*t*t)+side*span*(4+17*t);
    float y=2+(6+5*side*d)*t+lift*t*t+2*sinf(3.14159f*t);
    move(x,y); trace(x-10*d*w*w,y+1.8f*w,power*.52f,1.23f);
    move(prevX,prevY); trace(x,y,power,1.26f);
    prevX=x; prevY=y;
  }
}
inline void shark() {
  float d=cosf(sharkYaw), span=sinf(sharkYaw), mid=cosf(sharkSpine), end=cosf(sharkTail);
  float beat=sharkBeat, amp=2.1f+3.8f*sharkDrive;
  float bend=5*(mid-d)+3*(end-mid)-6*span*sharkArc;
  float rootX=-14*(mid+end), rootY=amp*sinf(beat-3.2f)+bend;
  float tailLight=1-.56f*span*span;
  pose(ax[0],ay[0],d*sharkPitch+.12f*(mid-d));
  // The fork flexes a little later than the narrow tail stock.
  for(int s=-1;s<=1;s+=2) {
    float x0=rootX, y0=rootY;
    float sweep=(s<0?15:10)+2.2f*sinf(beat-4);
    for(int j=1;j<=17;j++) {
      float t=j/17.f;
      float x=rootX-end*t*(sweep+4*(1-t));
      float y=rootY+t*(s<0?-15:10)+t*2.2f*sinf(beat-4.3f);
      move(x,y); trace(x+end*16*t*(1-t),y+s*(1-t),124*tailLight,1.24f);
      move(x0,y0); trace(x,y,(200-36*t)*tailLight,1.22f);
      x0=x; y0=y;
    }
  }
  // A swept dorsal with a concave trailing edge.
  for(int j=0;j<=14;j++) {
    float t=j/14.f, x=mid*(4-9*t-8*t*t)-2*span, y=-5-12*t;
    move(x,y); trace(x-mid*(13+8*t)*(1-t),y,89+45*t,1.13f);
    bead(x,y,1.24f,205);
  }
  // The travelling wave grows along the rear half, leaving the head steady.
  float lastTop=0, lastBase=0, last=0;
  for(int i=-28;i<=33;i++) {
    float t=i<0?-i/28.f:0, u=i>0?i/33.f:0;
    float x=i<0?i*(mid+.5f*t*(end-mid)):i*(d+.5f*(mid-d)*(1-u)*(1-u));
    float center=t*t*(amp*sinf(beat-3.2f*t)+bend)-.65f*u*u+2*span*sharkArc*u;
    float h=i<0?1.1f+5.4f*(1-t)*(1-t*t):6.5f*(1-u*u*u);
    float top=center-h, base=center+.77f*h;
    move(x,top); trace(x,center,62+33*u,1.12f); trace(x,base,105+25*u,1.14f);
    if(i>-28) {
      move(last,lastTop); trace(x,top,172+51*u,1.2f);
      move(last,lastBase); trace(x,base,149+49*u,1.12f);
    }
    last=x; lastTop=top; lastBase=base;
  }
  // Foreshortened cheeks widen progressively, without a separate frontal sprite.
  float face=18*d, width=8*span;
  for(int j=-9;j<=9;j++) {
    float t=j/9.f, h=5.8f*sqrtf(1-t*t);
    move(face+width*t,-h); trace(face+width*t,.8f*h,112*span,1.16f);
  }
  for(int s=-1;s<=1;s+=2) {
    sharkFin(mid,span,beat,s);
    float eye=21*d+s*.77f*width, power=207+48*s*d;
    move(eye-2*d,-2.65f); trace(eye+d,-1.8f,power,1.12f);
    bead(eye,-2,1.21f,power);
    move(26*d,2.3f); trace(24*d+s*.68f*width,1.7f,186,1.03f);
  }
  for(int j=0;j<3;j++) {
    float x=(10+2.55f*j)*d;
    move(x,-2.6f); trace(x-1.25f*d,.8f,158*d*d,1.f);
  }
}
}
