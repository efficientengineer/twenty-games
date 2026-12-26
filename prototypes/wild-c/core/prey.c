// Prey: animals nobody plays. Every player has a few of the right size around them; they wander, run from who can eat them, and are eaten by touch. Flat and light: a place, a heading, a speed
#include "sim.h"
const float PS[4]={.045f,.36f,3.4f,22},PV[4]={3,9,25,50};static const float LO[4]={.9f,8,40,150},HI[4]={3.6f,28,120,340},SEE[4]={.8f,8,42,170},GO_[4]={1.35f,11,13,8};
// how each body walks: how far a foot goes from its place, the share of the stride it stands, how high it lifts, how long a step takes when it only settles
const float WALK[4][4]={{.8f,.55f,.42f,.07f},{.72f,.42f,.42f,.13f},{.4f,.66f,.3f,.3f},{.34f,.7f,.24f,.6f}};
static void put(Match*m,int k,int j){Prey*p=m->prey+k;Ball*b=m->b+j;int t=b->st;float a=rnd(m)*6.283f,r=LO[t]+(HI[t]-LO[t])*rnd(m);p->on=0;if(!b->on)return;float x=wr(b->p.x+mcos(a)*r),z=wr(b->p.z+msin(a)*r);if(pitAt(x,z,2)>=0)return;p->on=1;p->k=t;p->x=x;p->z=z;p->yaw=rnd(m)*6.283f;p->v=0;p->foe=-1;p->sd=rnd(m)*255;}
void p_step(Match*m){int n=NPREY/m->np;n=n>10?10:n<1?1:n;m->npr=mn(NPREY,n*m->np);for(int k=0;k<m->npr;k++){Prey*p=m->prey+k;int j=k/n,t=p->k;Ball*b=m->b+j;
  if((m->n+k)%8==0){if(!p->on||!b->on||b->st!=t){if((m->n+k)%64==0)put(m,k,j);if(!p->on)continue;}else if(dxz(p->x,p->z,b->p.x,b->p.z)>HI[t]*1.5f){put(m,k,j);continue;}
    float B=SEE[t],R=B;int f=-1;if(t<2){FORNEAR(m,p->x,p->z,R,q){Ball*o=m->b+q;float d=dxz(o->p.x,o->p.z,p->x,p->z)-BR*o->s;if(o->st>=t&&d<B)B=d,f=q;}}else for(int q=0;q<m->nb;q++){Ball*o=m->b+m->bg[q];if(o->st<t)continue;float d=dxz(o->p.x,o->p.z,p->x,p->z)-BR*o->s;if(d<B)B=d,f=m->bg[q];}
    p->foe=f;float want=p->yaw,v=GO_[t]*.16f;if(f>=0){Ball*o=m->b+f;want=matan2(-wr(p->x-o->p.x),-wr(p->z-o->p.z))+.7f*msin(m->t*2.3f+p->sd);v=GO_[t];}else{want+=(rnd(m)-.5f)*1.2f;/* it goes a bit, stands a bit */v*=msin(m->t*(t<1?2.6f:.9f)+p->sd)>0?t<1?3.2f:1.8f:0;}
    float L=2+2*BR*PS[t]+v*.7f;for(int q=0;q<6;q++){float y=want+(q&1?-.6f:.6f)*((q+1)/2);if(pitAt(p->x-msin(y)*L,p->z-mcos(y)*L,1)<0){want=y;break;}}p->yaw=ang(p->yaw+cl(ang(want-p->yaw),-.8f,.8f));p->v+=(v-p->v)*(t<1?.8f:.4f);}
  if(!p->on)continue;p->x=wr(p->x-msin(p->yaw)*p->v*DT);p->z=wr(p->z-mcos(p->yaw)*p->v*DT);p->ph+=p->v*DT*WALK[t<1?0:t-1][1]/(2*WALK[t<1?0:t-1][0]*PS[t]);p->ph-=ifl(p->ph);if(p->foe<0)continue;Ball*o=m->b+p->foe;if(!o->on)continue;
  float R=BR*(o->s*1.15f+PS[t])+(m->t<o->punT?1.5f*o->ls:.15f*o->ls);if(dxz(o->p.x,o->p.z,p->x,p->z)>R)continue;float y=hfast(p->x,p->z)+BR*PS[t];if(fab(o->p.y-y)>R+BR*o->s)continue;
  p->on=0;if(o->st>t)continue;/* trodden on */o->mass+=PV[t];o->pct=mx(0,o->pct-6);ev(m,E_EAT,p->foe,-2,PV[t],V(p->x,y,p->z),o->p);}}
