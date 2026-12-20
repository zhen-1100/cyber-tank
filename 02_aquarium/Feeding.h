#pragma once
#include "Light.h"
namespace tide {
// shared
// 0: shark. 1: jellyfish. 2: ray. 3..5: clownfish. One pursuer per pellet.
static float px[15];
static float py[15];
static float fall[15];
static float sway[15];
static float ax[6];
static float ay[6];
static float phase[6];
static float rate[6];
static float speedGoal[6];
static float depthGoal[6];
static float depthShift[6];
static float changeIn[6];
static float sparkle[6];
static float rest[6];
static int leadFish=0;
static float biteX[6];
static float biteY[6];
static int target[6];
static int meals[6];
static float fishTurn[3];
static float fishVX[3];
static float fishVY[3];
static float tailBeat[3];
static int guest=-1, nest=0;
static float visitIn=0, stay=0;
static int rngState=1;
static float facing=0;
static float sharkYaw=0, sharkSpine=0, sharkTail=0;
static float sharkBeat=0, sharkPitch=0, sharkDrive=0;
static float sharkVX=0, sharkVY=0;
static float sharkSpin=0, sharkArc=0;
static int sharkSide=1;
static float bellClock[2];
static float pursuit[2];
static float bellVX[2];
static float bellVY[2];
static float trail[2];
inline float pulseAngle(float angle) {
  // Quick squeeze, longer recovery.
  return angle-.42f*sinf(angle-1.55f);
}
inline float between(float lo,float hi) {
  rngState=(rngState*25173+13849)&65535;
  return lo+(hi-lo)*(rngState/65536.f);
}
inline float limitTo(float x,float lo,float hi) {
  return x<lo?lo:x>hi?hi:x;
}
inline void startTank(int seed) {
  rngState=seed&65535;
  facing=0;
  sharkYaw=0; sharkSpine=0; sharkTail=0; sharkSide=1;
  sharkBeat=0; sharkPitch=0; sharkDrive=.6f; sharkVX=16; sharkVY=0;
  sharkSpin=0; sharkArc=0;
  leadFish=0;
  guest=-1; nest=0; stay=0; visitIn=3+(rngState%40)*.05f;
  for(int i=0;i<15;i++) fall[i]=0;
  for(int a=0;a<6;a++) {
    ax[a]=a==0?58:a==1?194:122;
    ay[a]=a==0?51:a==1?82:156;
    phase[a]=between(0,.24f);
    if(a==1) {
      bellClock[a]=a*2.5f+phase[a];
      bellVX[a]=0; bellVY[a]=0; trail[a]=0; pursuit[a]=0;
    }
    if(a>=3) {
      fishTurn[a-3]=a==3?1:-1;
      fishVX[a-3]=12*fishTurn[a-3]; fishVY[a-3]=0;
      tailBeat[a-3]=a;
      ax[a]=a==3?44:a==4?182:84;
      ay[a]=a==3?123:a==4?175:199;
    }
    rate[a]=1; changeIn[a]=0; depthShift[a]=0;
    rest[a]=0; sparkle[a]=0; meals[a]=0; target[a]=-1;
  }
}
inline int foodCount() {
  int n=0;
  for(int i=0;i<15;i++) if(fall[i]>0) ++n;
  return n;
}
inline int feed() {
  if(foodCount()>10) return 0;
  if(guest>=0) changeIn[guest]=0;
  guest=-1; stay=0; visitIn=4+(rngState%35)*.08f;
  leadFish=(leadFish+1)%3;
  int n=0;
  // A loose pinch lands near one spot, with a few scattered grains.
  float center=between(57,183), spread=between(13,33);
  int cluster=int(between(2,5));
  for(int i=0;i<15 && n<5;i++) {
    if(fall[i]>0) continue;
    px[i]=n<cluster ? center+between(-spread,spread) : between(31,209);
    fall[i]=between(11.8f,23.4f);
    // Negative height represents a delayed entry, not a visible target.
    py[i]=n==0 ? 1.f : -fall[i]*between(.04f,1.1f);
    sway[i]=between(0,6.28f);
    ++n;
  }
  return n;
}
inline int reachable(int a,int i) {
  if(i<0 || fall[i]<=0 || py[i]<0) return 0;
  if(a==0) return py[i]>12 && py[i]<139;
  if(a>=3) return py[i]>47 && py[i]<215;
  return a==2 ? py[i]>32 && py[i]<201 : py[i]<119;
}
inline int claimed(int i) {
  for(int j=0;j<6;j++) if(target[j]==i) return 1;
  return 0;
}
inline int chooseFood(int a) {
  int id=target[a];
  if(!reachable(a,id)) id=-1;
  if(id<0 && rest[a]<=0) {
    float best=a>=3?185*185:1000000.f;
    for(int i=0;i<15;i++) {
      if(!reachable(a,i) || claimed(i)) continue;
      float dx=px[i]-ax[a], dy=py[i]-ay[a];
      float d=dx*dx+dy*dy;
      if(d<best) { id=i; best=d; }
    }
  }
  target[a]=id;
  return id;
}
inline void takeBite(int a,int id,float mx,float my) {
  float dx=px[id]-mx, dy=py[id]-my;
  if(dx*dx+dy*dy<(a>=3?25:81)) {
    biteX[a]=px[id]; biteY[a]=py[id]; sparkle[a]=.46f;
    rest[a]=a<2?4.2f:1.8f;
    fall[id]=0; target[a]=-1; ++meals[a];
  }
}
inline void driftBell(int a,float dt,float homeX,float homeY) {
  int id=chooseFood(a);
  float tempo=2.47f*(.62f+.38f*rate[a]);
  pursuit[a]+=((id>=0?1.f:0.f)-pursuit[a])*dt*3.f;
  bellClock[a]=fmodf(bellClock[a]+tempo*dt*(1+.23f*pursuit[a]),6.2831853f);
  float beat=pulseAngle(bellClock[a]);
  float lift=cosf(beat-.42f);
  float dx=homeX-ax[a], dy=homeY-ay[a];
  if(id>=0) {
    dx=px[id]-ax[a]; dy=py[id]-7-ay[a];
  } else {
    // Give the shark room when it passes the bell.
    float gap=ax[a]-ax[1-a];
    if(fabsf(ay[a]-ay[1-a])<35 && fabsf(gap)<48)
      dx+=(gap<0?-1:1)*(48-fabsf(gap));
  }
  float speed=(id>=0?32.f:15.f)*(1+.24f*sinf(beat));
  float gain=limitTo(speed/(sqrtf(dx*dx+dy*dy)+.01f),0,id>=0?4.f:1.2f);
  float response=dt*(id>=0?6.f:2.3f);
  bellVX[a]+=(dx*gain-bellVX[a])*response;
  bellVY[a]+=(dy*gain-bellVY[a])*response;
  trail[a]+=(bellVX[a]-trail[a])*dt*1.8f;
  ax[a]=limitTo(ax[a]+dt*bellVX[a],25,214);
  ay[a]=limitTo(ay[a]+dt*bellVY[a],28,115);
  if(id>=0) takeBite(a,id,ax[a]-.10f*bellVX[a],ay[a]+10+(5.6f-2.6f*pursuit[a])*lift);
}
inline void forage(int a,float dt,float homeX,float homeY,float yaw) {
  int id=chooseFood(a);
  int ray=a==2;
  float tx=homeX, ty=homeY;
  if(id>=0) {
    tx=px[id]; ty=py[id];
    if(ray) {
      // Turn smoothly; steer the mouth, not the middle of the body.
      float desired=limitTo((tx-ax[a])/20.f,-1,1);
      yaw=acosf(desired);
      if(sinf(facing)<0) yaw=-yaw;
      tx=limitTo(tx-19*cosf(yaw),53,187);
      ty=limitTo(ty+6,52,189);
    } else {
      ty=limitTo(ty-7,24,111);
    }
  }
  if(ray) {
    float turn=atan2f(sinf(yaw-facing),cosf(yaw-facing));
    facing+=limitTo(turn,-1.55f*dt,1.55f*dt);
    if(facing>3.141593f) facing-=6.2831853f;
    if(facing< -3.141593f) facing+=6.2831853f;
  }
  float dx=tx-ax[a], dy=ty-ay[a];
  float vmax=id>=0?(ray?46:29):(ray?24:17);
  float portion=limitTo(vmax*dt/(sqrtf(dx*dx+dy*dy)+.001f),0,dt*(id>=0?5:1.7f));
  ax[a]+=dx*portion; ay[a]+=dy*portion;
  if(id<0) return;
  float mx=ax[a]+(ray?19*cosf(facing):0), my=ay[a]+(ray?-2:11);
  takeBite(a,id,mx,my);
}
inline void stepFlow(float dt) {
  for(int i=0;i<15;i++) {
    if(fall[i]<=0) continue;
    if(py[i]<0) { py[i]+=dt*fall[i]; continue; }
    float wave=sway[i]+py[i]*(.043f+.002f*fall[i]);
    py[i]+=dt*fall[i]*(1+.13f*cosf(wave*1.7f));
    px[i]=limitTo(px[i]+dt*(5*sinf(wave)+2.8f*sinf(.47f*wave+sway[i])),26,214);
    if(py[i]>222) fall[i]=0;
  }
  for(int a=0;a<6;a++) {
    changeIn[a]-=dt;
    if(sparkle[a]>0) sparkle[a]-=dt;
    if(rest[a]>0) rest[a]-=dt;
    if(a>=3) continue;
    if(changeIn[a]<=0) {
      changeIn[a]=between(3,7);
      speedGoal[a]=between(.68f,1.26f);
      depthGoal[a]=between(-16,16);
    }
    rate[a]+=(speedGoal[a]-rate[a])*dt*.75f;
    depthShift[a]+=(depthGoal[a]-depthShift[a])*dt*.58f;
    phase[a]=fmodf(phase[a]+dt*rate[a]*(a==2?.2617994f:.5235988f),6.2831853f);
  }
  driftBell(1,dt,168+30*sinf(phase[1]+.9f),73+11*sinf(2*phase[1]+1)+depthShift[1]);
}
inline void foodLayer() {
  // The plants never use their brightest three entries; reserve them for gold.
  colors[61]=0xb2a0; colors[62]=0xfd43; colors[63]=0xffb5;
  ink=0;
  for(int i=0;i<15;i++) {
    if(fall[i]<=0 || py[i]<0) continue;
    int x=int(px[i]+.5f), y=int(py[i]+.5f);
    int radius2=fall[i]<15?1:fall[i]<19?2:4;
    for(int j=-2;j<=2;j++) for(int k=-2;k<=2;k++) {
      int d=j*j+k*k;
      if(d<=radius2 && y+j>=0 && y+j<240 && x+k>=0 && x+k<240)
        light[(y+j)*240+x+k]=d==0?63:d<3?62:61;
    }
  }
  for(int a=0;a<6;a++) if(sparkle[a]>0) {
    float u=sparkle[a]/.46f;
    for(int k=0;k<6;k++) {
      float angle=1.04719755f*k+u*.4f;
      spot(biteX[a]+(12-10*u)*cosf(angle),biteY[a]+(12-10*u)*sinf(angle),1.55f,214*u);
    }
  }
}
}
