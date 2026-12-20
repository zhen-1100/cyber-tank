#pragma once
#include "Feeding.h"
#include "Habitat.h"
namespace tide {
// shared
// A single 19 x 11 sprite, facing right. The tail moves independently.
static const char clownArt[][20]={
  "........11111......",
  ".......13333111....",
  "......11445155411..",
  "11..11315551455341.",
  "1311543155144151641",
  "1431534155133151131",
  "1311533155133155331",
  "11..11215512215531.",
  "......11255121511..",
  "........1122111....",
  "..........11......."
};
static float waypointX[3];
static float waypointY[3];
inline void visitAnemone(float dt) {
  visitIn-=dt;
  if(guest<0) {
    if(visitIn>0 || foodCount()>0) return;
    nest=between(0,1)<.5f?0:1;
    float best=1000;
    for(int a=3;a<6;a++) {
      float cost=fabsf(ax[a]-nestX(nest))+fabsf(ay[a]-nestY(nest))+between(0,95);
      if(cost<best) { best=cost; guest=a; }
    }
    stay=0;
  }
  if(stay<=0) {
    if(fabsf(ax[guest]-nestX(nest))<6 && fabsf(ay[guest]-nestY(nest)+12)<4)
      stay=between(2.4f,4.6f);
    return;
  }
  stay-=dt;
  if(stay<=0) {
    changeIn[guest]=0; guest=-1; stay=0; visitIn=between(7,15);
  }
}
inline void swimClown(int i,float dt) {
  int a=i+3, id=chooseFood(a);
  float turn=fishTurn[i];
  if(a==guest) {
    waypointX[i]=nestX(nest)+2.2f*sinf(phase[a]*2);
    waypointY[i]=nestY(nest)-12-1.9f*cosf(phase[a]*3);
    speedGoal[a]=32;
  } else if(changeIn[a]<=0 && id<0) {
    // Short excursions interspersed with longer crossings of the tank.
    float sign=between(0,1)<.6f?-1:1;
    if(turn<0) sign=-sign;
    if(ax[a]<53) sign=1;
    if(ax[a]>187) sign=-1;
    waypointX[i]=limitTo(ax[a]+sign*between(34,112),19,221);
    waypointY[i]=between(90,142)+i*33;
    changeIn[a]=between(1.7f,4.4f);
    speedGoal[a]=between(17,35);
  }
  float dx=waypointX[i]-ax[a], dy=waypointY[i]-ay[a];
  float speed=speedGoal[a];
  if(id>=0) {
    dx=px[id]-ax[a]; dy=py[id]-ay[a];
    // Aim just below a sinking pellet, then brake for the bite.
    float lead=limitTo((fabsf(dx)+fabsf(dy))*.004f,.07f,.34f);
    dy+=fall[id]*lead;
    speed=68;
  }
  float face=turn<0?-1:1;
  if(fabsf(dx)>4) face=dx<0?-1:1;
  turn+=limitTo(face-turn,-dt*5.4f,dt*5.4f);
  fishTurn[i]=turn;
  if(id>=0) dx-=7*turn;
  float dist=sqrtf(dx*dx+dy*dy)+.001f;
  float gain=limitTo(speed/dist,0,id>=0?7.f:2.f);
  float drive=limitTo(turn*face,0,1);
  float vx=dx*gain*drive, vy=dy*gain;
  if(id<0 && a!=guest) {
    vy+=5*sinf(phase[a]*3+i)+7*(1-drive);
    if(sparkle[a]>.18f) { vx=0; vy=0; }
  }
  float response=limitTo(dt*(id>=0?10.f:5.f),0,1);
  fishVX[i]+=(vx-fishVX[i])*response;
  fishVY[i]+=(vy-fishVY[i])*response;
  ax[a]=limitTo(ax[a]+fishVX[i]*dt,13,226);
  ay[a]=limitTo(ay[a]+fishVY[i]*dt,24,218);
  float effort=limitTo((fabsf(fishVX[i])+fabsf(fishVY[i]))/65.f,0,1);
  phase[a]=fmodf(phase[a]+dt,6.2831853f);
  tailBeat[i]=fmodf(tailBeat[i]+dt*(6+14*effort+4*(1-drive)),6.2831853f);
  if(id>=0) {
    takeBite(a,id,ax[a]+7*turn,ay[a]+limitTo(fishVY[i]*.064f,-3,3));
    if(target[a]<0) changeIn[a]=0;
  }
}
inline void clownfish(int a) {
  float turn=fishTurn[a-3];
  int sign=turn<0?-1:1;
  float width=.48f+.52f*fabsf(turn);
  float tilt=limitTo(fishVY[a-3]*.009f,-.42f,.42f);
  float amp=(target[a]>=0?3.1f:2.15f)*width;
  int cx=int(ax[a]+.5f), cy=int(ay[a]+.5f);
  for(int i=0;i<19;i++) {
    float rear=i<9?(9-i)/9.f:0;
    float bend=amp*rear*rear*sinf(tailBeat[a-3]-rear*1.6f);
    int x=cx+sign*int((i-10)*width);
    int top=int(cy-4.5f+(i-10)*tilt+bend);
    for(int j=0;j<11;j++) {
      int c=int(clownArt[j][i])-48;
      if(c<1) continue;
      int y=top+j;
      if(x>=0 && x<240 && y>=0 && y<240) light[y*240+x]=54+c;
    }
  }
}
inline void school() {
  colors[55]=0x1042; colors[56]=0xba21; colors[57]=0xfba0;
  colors[58]=0xfd65; colors[59]=0xffdc; colors[60]=0xffff;
  for(int a=3;a<6;a++) clownfish(a);
}
}
