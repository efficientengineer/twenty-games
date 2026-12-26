#pragma once
typedef unsigned char u8;typedef signed char i8;typedef unsigned short u16;typedef short i16;typedef unsigned int u32;typedef int i32;typedef unsigned long long u64;
#define NP 8192
#define DT (1.f/60)
#define SUB 2
#define HH (DT/SUB)
// the map is one tile of 320 m, repeated KT times each way: more people get more room, and the picture costs the same. The step of a match sets how far it is around
#define TS 320.f
#define KMAX 6
#ifdef __wasm__
#define TLS_
#else
#define TLS_ _Thread_local
#endif
extern TLS_ float SIZE,HALF;
typedef struct{float x,y,z;}V3;typedef struct{float x,y,z,w;}Q4;
// ---- maths of our own: the same bits on every machine, which is what makes a prediction come true, and no library in the wasm build
#define PI 3.14159265f
#define DEG (PI/180)
#define SF_(x) static inline __attribute__((unused)) x
SF_(float) sq(float x){return __builtin_sqrtf(x);}
SF_(float) fab(float x){return __builtin_fabsf(x);}
SF_(float) mn(float a,float b){return a<b?a:b;}
SF_(float) mx(float a,float b){return a>b?a:b;}
SF_(float) cl(float x,float a,float b){return x<a?a:x>b?b:x;}
SF_(float) lerp(float a,float b,float t){return a+(b-a)*t;}
SF_(float) sgn(float x){return x>0?1:x<0?-1:0;}
SF_(float) appr(float a,float b,float d){return a<b?mn(b,a+d):mx(b,a-d);}
SF_(int) ifl(float x){int i=(int)x;return i-(x<i);}
SF_(float) wr(float d){return d<HALF&&d>=-HALF?d:d-SIZE*ifl(d/SIZE+.5f);}
SF_(float) tw(float d){return d<160&&d>=-160?d:d-TS*ifl(d*(1/TS)+.5f);} // to the nearest copy of something in the map
SF_(float) msin(float x){x-=2*PI*ifl(x/(2*PI)+.5f);if(x>PI/2)x=PI-x;else if(x<-PI/2)x=-PI-x;float s=x*x;return x*(1+s*(-1.6666654e-1f+s*(8.3321608e-3f+s*-1.9515295e-4f)));}
SF_(float) mcos(float x){return msin(x+PI/2);}
SF_(float) mtan(float x){return msin(x)/mcos(x);}
SF_(float) matan(float z){float a=fab(z),b=a>1?1/a:a,s=b*b,r=b*(.99997726f+s*(-.33262347f+s*(.19354346f+s*(-.11643287f+s*(.05265332f+s*-.01172120f)))));if(a>1)r=PI/2-r;return z<0?-r:r;}
SF_(float) matan2(float y,float x){return x>0?matan(y/x):x<0?matan(y/x)+(y<0?-PI:PI):y>0?PI/2:y<0?-PI/2:0;}
SF_(float) mexp(float x){if(x<-20)return 0;float r=1+x/256;for(int i=0;i<8;i++)r*=r;return r;}
SF_(float) ang(float a){return a-2*PI*ifl(a/(2*PI)+.5f);}
SF_(V3) V(float x,float y,float z){return(V3){x,y,z};}
SF_(V3) add(V3 a,V3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
SF_(V3) sub(V3 a,V3 b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
SF_(V3) mul(V3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
SF_(float) dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
SF_(V3) cross(V3 a,V3 b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
SF_(float) len(V3 a){return sq(dot(a,a));}
SF_(V3) norm(V3 a){float l=len(a);return mul(a,l>0?1/l:1);}
SF_(V3) lerp3(V3 a,V3 b,float t){return V(a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t);}
SF_(V3) qrot(Q4 q,V3 v){V3 t=mul(cross(V(q.x,q.y,q.z),v),2);return add(add(v,mul(t,q.w)),cross(V(q.x,q.y,q.z),t));}
SF_(Q4) qinv(Q4 q){return(Q4){-q.x,-q.y,-q.z,q.w};}
SF_(Q4) qturn(Q4 q,V3 w,float h){Q4 r={q.x+.5f*h*(w.x*q.w+w.y*q.z-w.z*q.y),q.y+.5f*h*(w.y*q.w+w.z*q.x-w.x*q.z),q.z+.5f*h*(w.z*q.w+w.x*q.y-w.y*q.x),q.w-.5f*h*(w.x*q.x+w.y*q.y+w.z*q.z)};float l=1/sq(r.x*r.x+r.y*r.y+r.z*r.z+r.w*r.w);return(Q4){r.x*l,r.y*l,r.z*l,r.w*l};}
SF_(Q4) qyaw(float a){return(Q4){0,msin(a/2),0,mcos(a/2)};}
SF_(float) dxz(float ax,float az,float bx,float bz){float x=wr(ax-bx),z=wr(az-bz);return sq(x*x+z*z);}
SF_(float) rnd_u(u32*rs){u32 s=*rs+=0x6D2B79F5,t=(s^s>>15)*(1|s);t=(t+(t^t>>7)*(61|t))^t;return((t^t>>14)>>8)/16777216.f;}
#define zero(p,n) __builtin_memset(p,0,n)
#define cpy(a,b,n) __builtin_memcpy(a,b,n)
SF_(float) sstep(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
SF_(Q4) qmul(Q4 a,Q4 b){return(Q4){a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x,a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w,a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z};}
SF_(float) masin(float x){x=cl(x,-1,1);return matan2(x,sq(mx(0,1-x*x)));}
SF_(float) mln(float x){union{float f;u32 u;}c={x};int e=(int)(c.u>>23)-127;c.u=(c.u&0x7fffff)|0x3f800000;float y=(c.f-1)/(c.f+1),z=y*y;return e*.69314718f+2*y*(1+z*(.33333333f+z*(.2f+z*.14285714f)));}
SF_(float) mpow(float a,float b){float x=b*mln(a);int k=ifl(x/.69314718f+.5f);x-=k*.69314718f;union{u32 u;float f;}c={(u32)(k+127)<<23};return a<=0?0:c.f*(1+x*(1+x*(.5f+x*(.16666667f+x*(.04166667f+x*.00833333f)))));}
SF_(V3) wv(V3 a,V3 b){return V(wr(a.x-b.x),a.y-b.y,wr(a.z-b.z));} // from b to a, the short way round
SF_(V3) twv(V3 a,V3 b){return V(tw(a.x-b.x),a.y-b.y,tw(a.z-b.z));}
SF_(V3) look(float y,float p){float c=mcos(p);return V(-msin(y)*c,msin(p),-mcos(y)*c);}
SF_(V3) fwd_(Q4 q){return qrot(q,V(0,0,-1));}
SF_(V3) wrap(V3 p){return V(wr(p.x),p.y,wr(p.z));}
SF_(int) rnd_(float x){return ifl(x+.5f);}
