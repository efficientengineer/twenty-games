// Sounds made here: tones that glide and noise through a filter. The host asks for blocks and plays them
#include "client.h"
typedef struct{float t,d,f0,f1,v,ph,lp;int k;}Voice;static Voice vo[24];static u32 sr=99;
static void put(Voice v){int b=0;for(int i=0;i<24;i++){if(vo[i].t>=vo[i].d){b=i;break;}if(vo[i].v*(1-vo[i].t/vo[i].d)<vo[b].v*(1-vo[b].t/vo[b].d))b=i;}vo[b]=v;}
void s_tone(float f0,float f1,float d,float v,int shape){if(C.sound&&v>.01f)put((Voice){0,d,f0,f1,v,0,0,shape});}
void s_noise(float d,float f0,float f1,float v){if(C.sound&&v>.01f)put((Voice){0,d,f0,f1,v,0,0,9});}
static float out_[2048];
__attribute__((export_name("snd_mix"))) float*snd_mix(int n,float rate){for(int i=0;i<n;i++)out_[i]=0;for(int k=0;k<24;k++){Voice*v=vo+k;if(v->t>=v->d)continue;for(int i=0;i<n&&v->t<v->d;i++){float q=v->t/v->d,f=v->f0+(v->f1-v->f0)*q,e=v->v*(1-q)*(1-q)*mn(1,v->t*300),s;if(v->k==9){v->lp+=((rnd_u(&sr)*2-1)-v->lp)*mn(1,6.283f*f/rate);s=v->lp*2.2f;}else{v->ph+=f/rate;v->ph-=ifl(v->ph);s=v->k?fab(v->ph*4-2)-1:msin(v->ph*6.2832f);}out_[i]+=s*e;v->t+=1/rate;}}
  static float roll,g;Ball*b=C.m.b+C.me;float tg=C.sound&&C.scr==S_PLAY&&b->on&&b->ground?mn(.1f,b->speed*.0028f):0,fr=(60+b->speed*14)*6.283f/rate;for(int i=0;i<n;i++){g+=(tg-g)*.0005f;roll+=((rnd_u(&sr)*2-1)-roll)*fr;out_[i]+=roll*g*3;float x=out_[i]*.5f;out_[i]=x/(1+fab(x));}return out_;}
