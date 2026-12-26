#include "game.h"
#ifndef RW
#define RW(m) (&(m)->r)
#endif
int roped(Match*m,int i); // move.c. 0 no rope, 1 it holds, 2 and it is short: it swings
__attribute__((weak)) int punching(Match*m,int i){return 0;} // move.c. the fist is let go, not drawn back any more
#define k_(b) (!!(in->k&(b)))
#define UP_ V(0,1,0)
#define HS(c) (RW(m)->p[i].s+S_##c)
#define U_(x,s) (u16)cl((x)*(s),0,65535)
#define GR(m,o) (TN_gravity*(R(m,o,C_moon)?.6f:1))
SF_(float) yaw_(V3 d){return matan2(-d.x,-d.z);}
SF_(V3) flat_(float y){return V(-msin(y),0,-mcos(y));}
SF_(int) emp_(const Match*m,const Veh*v){return v->empT>m->t;}
// a blast of the vehicle or of a card: not out of a weapon, but combinations hear of it
static void bang(Match*m,int i,V3 p,float r,float d,int src){if(m->pred)return;GunS s;zero(&s,sizeof s);s.k=-1;s.pw=1;area(m,i,p,r,d,&s,src);}
void blastLater(Match*m,int i,V3 p,float r,float d){RideW*w=RW(m);if(!m->pred&&w->nq<NLATER)w->q[w->nq++]=(Later){p,r,d,(u8)i};}
void jolt(Match*m,int k,float x,float z){Veh*v=m->v+k;if(m->pred||!v->ob.on||guarded(m,v))return;float s=VD[v->type].shove;v->parked=0;v->v=add(v->v,V(x*s,3*s,z*s));v->softT=m->t+1.5f;v->softV=6;}
// how many rivals stand within r
static int close_(Match*m,int i,V3 p,float r){Tgt L[64];return foes(m,i,p.x,p.z,r,F_ALL,L,64);}
static float rD(const Veh*v,Tgt t,float a,float b){const VehT*d=VD+v->type;return t.k==T_VEH?d->rmD*b:d->ramD*a;}
static void hit_(Match*m,int i,Tgt t,float d,int src){if(!m->pred)deal(m,i,t,d,src);}

// ---- ball: rolls where you look, keeps its speed, bounces off walls and bowls over what it meets
static const struct{float R,top,boost,max,push,kick,turn,dig,brake,roll,bounce,up,down;}BL={1.25f,32,40,56,9.5f,27,42,58,24,.45f,.62f,.65f,.35f};
// small turns take the cosine from the sine: mcos(0) is a hair under 1, which 120 times a second would brake it
static void ball(Match*m,Veh*v,const In*in){if(pre(m,v,in))return;
  const float h=HH,g=TN_gravity;RideV*r=&v->r;V3 p=v->p,u=v->v,n=UP_,fw=fwd_(v->q);float nose=yaw_(fw),lk=v->driver?m->p[v->o].yaw:nose,t,wl;V3 F=flat_(lk),S=V(-F.z,0,F.x),W=add(mul(F,k_(K_F)-k_(K_B)),mul(S,k_(K_R)-k_(K_L)));wl=len(W);int k=wl>.05f,sf=SF_grass,hb=k_(K_JUMP),deep=p.y<-.7f,wet=p.y-.2f<0;W=k?mul(W,1/wl):V(0,0,0);
  int rope=v->driver?roped(m,v->o):0,sw=rope>1,bn=r->bnT>m->t,bo=k_(K_BOOST)&&v->boost>.02f&&k&&!deep;v->wet=deep?1:wet?2:0;v->boosting=bo;v->boost=cl(v->boost+(bo?-h/2.6f:h/11*(1+.5f*R(m,v->o,C_nitro))+(v->air>.4f?h/3:0)),0,1);
  float top=(bo?BL.boost:BL.top)*(v->topK>0?v->topK:1)*(v->flat>m->t?.5f:1);int c=wheelAt(m,v,p,UP_,BL.R/.5f+.6f,&n,&t,&sf);if(!c)n=UP_;float gap=c?t*n.y-BL.R:9,vn=dot(u,n);int was=v->ground;v->ground=gap<.08f||(was&&gap<.5f&&vn<3.5f);
  if(v->ground){u=add(u,mul(n,(cl(-gap*230-vn*27,-1.3f*g,150)+g*n.y)*h));if(!was&&v->air>.25f){v->landV=-vn;EV(m,E_land,v->o,.b=v->type,.v=U_(v->landV,100),.w=U_(v->air,100),.p=p);}
    v->v=u;trickLand(m,v,UP_,n,F);u=v->v;v->air=v->landV=0;v->gn=n;
    V3 T=k?norm(sub(W,mul(n,dot(W,n)))):V(0,0,0),q=sub(u,mul(n,dot(u,n)));float s=len(q);V3 f=s>.3f?mul(q,1/s):T;float al=k?dot(T,f):0,st=dot(q,T),a=0;
    if(k){if(al>-.5f&&s>2.5f&&!bn&&!sw){float an=matan2(dot(cross(f,T),n),al),e=mn((hb?BL.dig:BL.turn)/mx(s,5),4)*h,th=cl(an,-e,e),si=msin(th);q=add(mul(q,sq(1-si*si)),mul(cross(n,q),si));a-=fab(th)/h*s*.05f;if(hb)a-=5;}
      float x=mx(0,st)/top,A=al<-.2f&&s>2?BL.brake*.85f:(bo?BL.kick:BL.push)*mx(0,1-x*x);if(!(hb&&al>.3f))q=add(q,mul(T,A*(deep?.12f:1)*(bn?.4f:1)*(sw&&al<0?0:1)*h));}
    else if(hb)a-=BL.brake;
    a-=BL.roll+(sf==SF_grass?.35f:0)+(!v->driver?3:0);float G=-g*f.y;if(s>1&&fab(G)>.3f)a+=G<0?k&&al>0?-G*BL.up:0:G*BL.down;
    s=len(q);if(s>.01f)q=mul(q,mx(0,s+mx(a*h,-s))/s);u=add(q,mul(n,dot(u,n)));}
  else{v->air+=h;if(!hb)v->latJ=0;v->airB=v->driver&&hb&&!v->latJ;if(k&&dot(u,W)<(bo?BL.boost:24))u=add(u,mul(W,(bo?13:5)*h));if(v->airB){float e=mexp(-1.7f*h);u.x*=e;u.z*=e;}}
  if(v->ground)v->latJ=hb;
  float l=len(u);u=mul(u,1-(.0006f*l+(wet?.35f:0)+(deep?2.2f:0))*h);if(deep)u.y+=g*.55f*h;if(l>BL.max&&!v->fl)u=mul(u,BL.max/l);v->v=u;
  // the cradle stays level and turns to where it rolls, or to where you look when that's behind you
  float hs=sq(u.x*u.x+u.z*u.z),mv=yaw_(u),ty=hs>3&&fab(ang(mv-lk))<2.1f?mv:lk;v->w=add(mul(cross(qrot(v->q,UP_),UP_),14),V(0,cl(ang(ty-nose)*11,-7,7),0));
  v->speed=l;v->fwd=dot(u,fw);v->beta=v->drift=0;v->thr=k;}
static void burstBall(Match*m,Veh*v,float d){int i=v->o;if(m->t<v->r.sbT)return;v->r.sbT=m->t+.5f;V3 p=v->p;EV(m,E_pulse,i,.v=90,.p=p);if(m->pred)return;bang(m,i,p,9,d*atkOf(m,i),SR_CARD);
  if(R(m,i,C_pinball)){Tgt L[96];int n=foes(m,i,p.x,p.z,30,F_ALL,L,96);float lo=9;for(int j=0;j<3;j++){int b=-1;float D=30.001f,r;V3 q,Q=p;for(int a=0;a<n;a++)if(L[a].k&&spot(m,L[a],&q,&r)){float l=dxz(q.x,q.z,p.x,p.z);if(l>=lo&&l<D){D=l;b=a;Q=q;}}if(b<0)break;EV(m,E_zap,i,.p=V(p.x,p.y+1,p.z),.q=Q);deal(m,i,L[b],d*.6f*atkOf(m,i),gunOf(m,i));L[b].k=0;}}}
// right after the world moved it: what it ran into. Low things it rolls over, walls throw it back
int rideHit(Match*m,Veh*v,V3 o){if(v->type!=V_ball)return 0;V3 a=v->v,j=V(a.x-o.x,a.y-o.y+TN_gravity*HH,a.z-o.z);float l=len(j),s=len(o);if(l<2||s<3)return 1;V3 n=mul(j,1/l);if(n.y>.85f)return 1;
  if(n.y>.3f){float k=len(a);if(k>1&&k<s*.94f)v->v=mul(a,s*.94f/k);return 1;}if(l<4)return 1;
  int T=0,sb=R(m,v->o,C_superb);for(int k=0;k<NV&&!T;k++){Veh*q=m->v+k;T=q!=v&&q->ob.on&&dxz(q->p.x,q->p.z,v->p.x,v->p.z)<BL.R+VD[q->type].half[2]+1;}
  v->v=add(a,mul(n,l*(sb?T?.9f:1.12f:T?.25f:BL.bounce)));v->r.bnT=m->t+.3f;v->trk=0;v->tw[0]=v->tw[1]=0;v->fl=0;if(sb)burstBall(m,v,40+l*2.4f);if(!v->ob.on||m->t<v->r.clT)return 1;v->r.clT=m->t+.2f;EV(m,E_clang,v->o,.v=U_(l,100),.p=add(v->p,mul(n,-BL.R)),.q=n);
  if(!T&&!sb)hurtVeh(m,v,(1-.25f*R(m,v->o,C_ram))*mx(0,l-24)*1.5f,SR_CRASH,255);return 1;}
// pins: what it hit this step flies into what stands behind it
static void bowl(Match*m,Veh*v){int i=v->o,N=0;float s=mx(len(v->v),v->speed);if(s<8)return;V3 f=norm(V(v->v.x,0,v->v.z)),p=v->p;float A=atkOf(m,i);
  NEARU(m,p.x,p.z,9,k){Unit*e=m->u+k;const UnitT*E=UD+e->type;int big=E->mass>50;if(e->o==i||e->ramT<m->t+(big?1.49f:.34f)||dxz(ux(m,e),uz(m,e),p.x,p.z)>9)continue;if(big){v->v=add(mul(f,-s*.6f),V(0,3,0));v->r.bnT=m->t+.4f;continue;}
    N++;float x0=ux(m,e),z0=uz(m,e),y0=e->y;if(e->used&&e->hp>0)shoveUnit(m,k,f.x*s*.5f,f.z*s*.5f);if(s<16)continue;
    NEARU(m,x0,z0,7,c){Unit*q=m->u+c;if(N>7||c==k||q->o==i||!q->used||q->hp<=0||UD[q->type].mass>50||m->t<q->ramT)continue;float x=wr(ux(m,q)-x0),z=wr(uz(m,q)-z0);if(x*x+z*z>42.25f||x*f.x+z*f.z<-1||fab(q->y-y0)>3)continue;q->ramT=m->t+.25f;N++;hurt(m,(Tgt){T_UNIT,q->gen,(u16)c},s*1.9f*A,i,SR_RAM);if(q->used&&q->hp>0)shoveUnit(m,c,f.x*s*.3f,f.z*s*.3f);}}
  if(N)EV(m,E_bowl,i,.b=N,.p=p);}
// a vehicle it rammed is thrown on
static void pin(Match*m,Veh*v){float s=len(v->v),b=9;int T=-1;if(s<8)return;V3 f=norm(V(v->v.x,0,v->v.z));for(int k=0;k<NV;k++){Veh*q=m->v+k;if(!q->ob.on||q==v||q->o==v->o)continue;float D=dxz(q->p.x,q->p.z,v->p.x,v->p.z);if(D<b){b=D;T=k;}}if(T<0)return;float k=mn(s,34)*.4f;jolt(m,T,f.x*k,f.z*k);EV(m,E_clang,v->o,.b=1,.v=U_(s,100),.p=m->v[T].p,.q=f);}

// ---- hovercraft: floats, keeps its momentum every way, faces the crosshair. Space with a direction carves, Space alone brakes, boost kicks where the keys point
static float jet(Match*m,Veh*v,V3 up,float x,float z,V3 d,float R_,V3*n){V3 o=add(add(v->p,qrot(v->q,V(x,0,z))),d);float t=0;int sf,k=wheelAt(m,v,o,up,R_,n,&t,&sf);if(up.y>.3f&&v->hangs!=1&&o.y>-.6f){float y=mx(0,o.y/up.y);if(y<R_&&(!k||y<t)){t=y;*n=UP_;k=1;}}return k?t:-1;} // it floats on water too
static void hover(Match*m,Veh*v,const In*in){if(pre(m,v,in))return;
  const VehT*d=VD+V_hover;const float h=HH;RideV*rv=&v->r;int o=v->o,on=v->driver&&!emp_(m,v),you=v->driver;V3 p=v->p,u=v->v,w=v->w,T=V(0,0,0);Q4 q=v->q;Rb B=rb_(v);V3 I=inertia(v),f=fwd_(q),r=qrot(q,V(1,0,0)),up=qrot(q,UP_);float g=GR(m,o),sp0=len(u),nose=yaw_(f),hy=you?m->p[o].yaw:nose;v->wet=0;v->speed=sp0;v->fwd=dot(u,f);v->beta=v->drift=0;
#define TQ(a,x) T=add(T,mul(a,x))
  static const float JX[4]={-.85f,.85f,-.85f,.85f},JZ[4]={-1.5f,-1.5f,1.5f,1.5f};float H=(on?1:.55f)*(d->r+d->rest*.74f),R_=H+1.2f,t[4],lift=0;int gr=0;V3 n=V(0,0,0),N;
  for(int i=0;i<4;i++){float k=jet(m,v,up,JX[i],JZ[i],V(0,0,0),R_,&N);t[i]=k<0?R_:k;if(k<0)continue;gr++;n=add(n,N);float e=H-k;lift+=g*N.y+92*d->lift*e*(e>.35f?1+(e-.35f)*3:1)-10.5f*dot(u,N);}
  n=gr?norm(n):UP_;if(sp0>8&&gr){float k=jet(m,v,up,0,0,V(u.x*.11f,0,u.z*.11f),R_,&N);if(k>=0&&k<H*.75f)lift+=gr*90*(H*.75f-k);} // one ahead, so it rises before the hill
  int was=v->ground;v->ground=gr;if(!gr||(!was&&v->air>.1f))v->landV=mx(v->landV,-u.y);float wx=dot(w,r),wy=dot(w,up),wz=dot(w,f);if(gr)v->v=add(v->v,mul(n,cl(lift/4,0,g*4.5f)*h));
  // keys as you look, along the ground
  int kf=on?k_(K_F)-k_(K_B):0,kr=on?k_(K_R)-k_(K_L):0,sh=k_(K_BOOST),jp=k_(K_JUMP),sb=on&&jp;V3 F=flat_(hy),Q=V(-F.z,0,F.x),W=add(mul(F,kf*(kf<0?d->back:1)),mul(Q,kr*d->side));if(sh&&on&&len(W)<.1f&&!sb)W=F;
  float ml=len(W);if(ml>1){W=mul(W,1/ml);ml=1;}int go=ml>.08f,hi=p.y-mx(hfast(p.x,p.z),0)>3.8f,bo=on&&sh&&go&&v->boost>.02f;v->boosting=bo;float sl=sp0>7&&gr?fab(matan2(-dot(u,r),dot(u,f))):0;
  if(bo&&!rv->shL&&v->boost>.3f&&gr){v->boost-=.16f;v->v=add(v->v,mul(W,d->kick));rv->kT=m->t;if(R(m,o,C_hang))v->v.y+=10;EV(m,E_hkick,o,.p=p,.q=W);}rv->shL=sh;
  v->boost=cl(v->boost+(bo?-h/2.6f:h/11*(1+.5f*R(m,o,C_nitro))+(sl>.5f&&sl<2.6f?h/9:0)+(v->air>.4f?h/3:0)),0,1);
  int loose=m->t<v->punT||(you&&roped(m,o));float top=d->top*(v->topK>0?v->topK:1)*(bo?1.27f:1)*(v->flat>m->t?.5f:1);
  if(gr){if(v->air>.25f)EV(m,E_land,o,.b=v->type,.v=U_(v->landV,100),.w=U_(v->air,100),.p=p);trickLand(m,v,up,n,f);v->air=v->landV=0;v->gn=n;v->latF=k_(K_F);v->latB=k_(K_B);rv->ll=k_(K_L);rv->lr=k_(K_R);v->latJ=jp;v->airB=0;
    V3 vt=sub(u,mul(n,dot(u,n))),a=V(0,0,0);float sp=len(vt);
    if(go){V3 e=norm(sub(W,mul(n,dot(W,n))));float al=dot(vt,e),c=sb&&sp>3?mx(0,al/sp):1;V3 pe=sub(vt,mul(e,al));float lp=len(pe);a=mul(e,ml*d->acc*(bo?1.7f:1)*(loose?.4f:al<0?1.5f:cl((top*mx(ml,.3f)-al)/(top*.16f),0,1)*c*c));
      if(sb&&!loose&&sp>3){float th=matan2(lp,al),s=mn(th,d->carve*h*(sp>20?20/sp:1)),ns=sp*(1-.16f*s),si=msin(s);V3 b=lp>.01f?mul(pe,-1/lp):Q,x=mul(vt,1/sp);v->v=add(v->v,sub(add(mul(x,sq(1-si*si)*ns),mul(norm(sub(b,mul(x,dot(b,x)))),si*ns)),vt));}
      else if(!loose)a=add(a,mul(pe,-d->grip*(kf?1:1.6f)));}
    else if(sb)a=mul(vt,-mn(d->brake,sp/h*.5f)/(sp>0?sp:1));
    else if(!loose)a=mul(vt,-(on?d->coast+(sp<4?1.6f:0):emp_(m,v)?1.2f:6));
    if(sp>top*1.04f&&!loose)a=add(a,mul(vt,-(sp-top)*.7f/sp));
    if((!go||!on)&&(sp<3||sb)&&(n.y>.95f||sb||!on))a=add(a,sub(V(0,g,0),mul(n,g*n.y))); // stands still on a gentle slope, slides down a steep one
    v->v=add(v->v,mul(a,h));
    // flat over what the four jets feel
    float pit=cl(matan((t[2]+t[3]-t[0]-t[1])/6),-.7f,.7f),rol=cl(matan((t[1]+t[3]-t[0]-t[2])/3.4f),-.7f,.7f);TQ(r,I.x*(pit*95-wx*13));TQ(f,I.z*(rol*95-wz*13));TQ(up,I.y*(cl(ang(hy-nose)*10,-d->turn,d->turn)-wy)*(on?16:3));}
  else{v->air+=h;if(!k_(K_F))v->latF=0;if(!k_(K_B))v->latB=0;if(!k_(K_L))rv->ll=0;if(!k_(K_R))rv->lr=0;if(!jp)v->latJ=0;
    // high up a fresh key flips and spins it as any vehicle; a key held since the ground, or low over it, pushes
    float ip=0,iy=0;if(on&&hi){ip=(v->latB?0:k_(K_B))-(v->latF?0:k_(K_F));iy=(rv->ll?0:k_(K_L))-(rv->lr?0:k_(K_R));}
    v->airB=on&&jp&&!v->latJ;if(v->airB){float k=1-mexp(-1.7f*h);v->v.x-=u.x*k;v->v.z-=u.z*k;}else if(on&&go&&!ip&&!iy&&!v->fl&&dot(u,W)<(bo?42:top))v->v=add(v->v,mul(W,(bo?13:6)*h));
    TQ(r,I.x*(ip*15-wx*(ip?2.6f:3)));int sn=fab(v->tw[1])>1;if(iy||sn)TQ(UP_,I.y*(iy*12-w.y*(iy?2.2f:2.4f)));else TQ(UP_,I.y*(cl(ang(hy-nose)*7,-d->turn,d->turn)-w.y)*8);
    V3 L=cross(up,UP_);if(up.y>-.3f){if(!ip)TQ(r,dot(L,r)*I.x*12);TQ(f,dot(L,f)*I.z*12);}TQ(f,-wz*I.z*4);if(on&&v->air>.25f){v->tw[0]+=wx*h;if(iy||sn)v->tw[1]+=wy*h;}}
  torque(v,&B,mul(T,h));v->v=add(v->v,mul(u,-.0007f*sp0*h));v->thr=go;}

// ---- mech: walks slowly up anything, crouches on Space and leaps where you look, drops with Space in the air and stomps
#define MH 1.5f
#define FALL 1.35f
static V3 keys(float y,const In*in,float*z,V3*F){*F=flat_(y);float a=k_(K_R)-k_(K_L),b=k_(K_F)-k_(K_B),l=mx(1,sq(a*a+b*b));*z=b/l;return V((F->x*b-F->z*a)/l,0,(F->z*b+F->x*a)/l);}
int mechArc(V3 p,V3 w,float g,V3*L,int cap){int n=0;L[n++]=p;for(int i=0;i<110&&n<cap;i++){w.y-=g*(w.y<0?FALL:1)*.06f;p=add(p,mul(w,.06f));float y=mx(hfast(p.x,p.z),-.5f)+MH;if(p.y<y&&i>2){p.y=y;L[n++]=p;break;}L[n++]=p;}return n;}
// along the keys, or straight ahead without any; looking up or down makes it steep or flat
V3 mechAim(Match*m,const Veh*v,const In*in,float c){const Player*P=m->p+v->o;V3 F,k,o=v->v;float z;k=keys(P->yaw,in,&z,&F);V3 d=len(k)>.2f?norm(k):F;const float*l=VD[V_mech].leap;float e=cl(38*DEG+(P->pitch+.04f)*1.15f,14*DEG,80*DEG),s=lerp(l[0],l[1],c)*(1+.07f*(R(m,v->o,C_kanga)?v->r.cn:0)),C=mcos(e),w=mx(s*C,mn(o.x*d.x+o.z*d.z,34)*C);return V(d.x*w,s*msin(e),d.z*w);}
static void leap(Match*m,Veh*v,const In*in){RideV*r=&v->r;float c=r->ch;r->cj=R(m,v->o,C_kanga)?r->cn:0;v->v=mechAim(m,v,in,c);r->ch=0;v->ground=0;v->air=.01f;r->upT=m->t+.2f;r->lp=1;r->pk=v->p.y;v->latJ=1;v->tw[0]=v->tw[1]=0;EV(m,E_mleap,v->o,.v=U_(c,100),.p=v->p);}
static void stomp(Match*m,Veh*v,V3 vel){RideV*r=&v->r;const VehT*D=VD+V_mech;int i=v->o;V3 p=v->p;float fall=mx(0,r->pk-p.y),imp=mx(0,-vel.y),s=cl((sq(2*GR(m,i)*fall)*.5f+imp*.5f-6)/19,0,1);r->lcT=m->t+D->wait;r->lp=r->dj=0;r->lnT=m->t;
  if(s>0&&!v->wet&&v->driver){m->p[i].safe=0;float R_=D->sr[0]+D->sr[1]*s,A=atkOf(m,i);V3 q=V(p.x,p.y-MH+.6f,p.z);EV(m,E_stomp,i,.v=U_(s,100),.w=U_(R_,100),.p=q);if(m->pred)return;bang(m,i,q,R_,(D->st[0]+D->st[1]*s)*(1+.22f*r->cj)*A*(1+.6f*R(m,i,C_ram)),SR_BOOM);
    if(R(m,i,C_magma))for(int k=0;k<9+9*s;k++){float a=k*2.4f,l=R_*sq(k/18.f),x=wr(q.x+mcos(a)*l),z=wr(q.z+msin(a)*l);fireAt(m,i,V(x,hfast(x,z)+.3f,z),24*A,5,SR_FIRE);}}
  else if(imp>3)EV(m,E_land,i,.b=v->type,.v=U_(imp,100),.w=U_(v->air,100),.p=p);}
static void turn_(Veh*v,Q4 q,float y){Q4 e=qmul(qyaw(y),qinv(q));V3 w=mul(V(e.x,e.y,e.z),(e.w<0?-2:2)*16);float l=len(w);v->w=l>11?mul(w,11/l):w;}
static void mech(Match*m,Veh*v,const In*in){const VehT*D=VD+V_mech;const float h=HH;RideV*r=&v->r;int o=v->o,jp=k_(K_JUMP),edge=jp&&!r->jp,you=v->driver,on=you&&!emp_(m,v);r->jp=jp;if(pre(m,v,in)){r->ch=0;r->buf=r->lp=0;r->pk=-99;return;}
  V3 p=v->p,vel=v->v,F,n,k;Q4 q=v->q;float g=GR(m,o),hy=you?m->p[o].yaw:yaw_(fwd_(q)),z;k=keys(hy,in,&z,&F);int go=len(k)>.1f,loose=m->t<v->punT||(you&&(roped(m,o)||punching(m,o)));V3 vh=V(vel.x,0,vel.z);float sp=len(vh);
  // what it stands on: under it, and just ahead, so it steps up on walls and rocks
  float y=p.y+1.3f,gy=groundAt(m,p.x,p.z,y),l=sp>1?1/sp+.12f:0;if(l>0){float x=p.x+vh.x*l,c=p.z+vh.z*l,a=groundAt(m,x,c,y);if(a>hfast(x,c)+.4f)gy=mx(gy,a);}
  float gh=hfast(p.x,p.z);if(gy<gh+.5f)ground(p.x,p.z,&n);else n=UP_;float st=mn(2.5f,sq(n.x*n.x+n.z*n.z)/n.y),top_=gy+MH+st*.15f,ff=-(n.x*vel.x+n.z*vel.z)/n.y;int wet=p.y<-.7f?1:p.y<MH-.4f&&gh<0?2:0;v->wet=wet;
  int gnd=m->t>r->upT&&p.y<top_+(v->ground?1.5f:.02f)&&vel.y<ff+(v->ground?9:4)&&!(loose&&vel.y>3),bo=on&&k_(K_BOOST)&&v->boost>.02f&&(go||!gnd);v->boosting=bo;v->boost=cl(v->boost+(bo?-h/(gnd?3:1.7f):gnd?h/9*(1+.5f*R(m,o,C_nitro)):0),0,1);
  if(edge&&!gnd&&!r->ch&&!r->dj&&!v->fl&&on&&R(m,o,C_sprung)&&p.y>top_+1.5f){r->dj=1;r->ch=.62f;v->fl=v->sup=0;leap(m,v,in);turn_(v,q,hy);return;}
  if(gnd&&v->air==0)r->dj=0;int rdy=gnd&&m->t>=r->lcT;if(edge&&!r->ch){if(rdy)r->ch=.001f;else r->buf=gnd||p.y+vel.y*.28f<top_||(!r->lp&&!v->fl&&v->air<.5f&&p.y<top_+4);}
  if(!jp)r->buf=0;if(rdy&&r->buf&&jp){r->ch=.001f;r->buf=0;}
  if(r->ch==.001f)r->cn=R(m,o,C_kanga)&&m->t-r->lnT<.75f?(r->cj<3?r->cj+1:4):0;
  if(r->ch>0){float c=r->ch;r->ch=mn(1,c+h/D->full*(r->cn?1.7f:1));if((int)(c*8)<(int)(r->ch*8))EV(m,E_charge,o,.b=1,.v=U_(r->ch,100));if(!on||(!gnd&&v->air>.3f))r->ch=0;else if(!jp){leap(m,v,in);turn_(v,q,hy);return;}}
  if(gnd){if(!v->ground&&v->air>.12f){v->landV=-vel.y;trickLand(m,v,UP_,n,fwd_(q));stomp(m,v,vel);if(!v->ob.on)return;}v->ground=2;v->air=v->landV=0;v->latJ=jp;v->airB=0;v->gn=n;if(v->sup&&!k_(K_F))v->sup=0;
    V3 u=V(vel.x,ff,vel.z);if(!v->sup&&!loose){float top=D->top*(bo?D->run:1)*(r->ch>0?.6f:1)*(wet?wet==1?.35f:.7f:1)*(v->flat>m->t?.6f:1)*(z<0?D->back:1)*lerp(1,n.y,ff>0?.75f:0);V3 a=sub(on?mul(k,top):V(0,0,0),vh);float L=len(a),c=(sp>top*1.12f&&go?13:go?42:you?36:20)*h,s=L>0?mn(L*10*h,c)/L:0;u.x+=a.x*s;u.z+=a.z*s;}
    v->v=V(u.x,cl(u.y+(top_-p.y)*15,-32,26)+g*h,u.z);}
  else{if(v->ground){r->wk=v->softT<m->t+6.8f&&!v->sup&&!v->fl&&!loose&&vel.y<30;if(r->wk&&vel.y>1.5f)vel.y=1.5f;r->pk=p.y;}if(loose||bo||r->lp||v->fl)r->wk=0; // walking off something it drops, it never floats
    v->ground=0;v->air+=h;r->pk=mx(r->pk,p.y);v->landV=mx(v->landV,-vel.y);if(!jp)v->latJ=0;int br=on&&jp&&!v->latJ&&!r->buf&&!r->ch;v->airB=br;
    if(!v->fl){V3 a=V(0,0,0);if(r->wk)a.y-=g*1.2f;else if(r->lp&&vel.y<0&&!loose)a.y-=g*(FALL-1);if(br){a=V(-vel.x*5,-D->drop*(vel.y>-34?1:0),-vel.z*5);v->softT=0;r->wk=0;}
      else if(on){if(go&&dot(vh,k)<(loose?0:19))a=add(a,mul(k,D->air));if(bo){V3 d=go?k:F;if(dot(vh,d)<28)a=add(a,mul(d,D->push));if(vel.y<3)a.y+=g*(vel.y<-4?1.5f:.9f);}}
      v->v=add(vel,mul(a,h));}}
  if(wet==1)v->v=mul(v->v,1-h*1.5f);
  {V3 u=v->v;float e=hfast(p.x+u.x*.07f,p.z+u.z*.07f)-(p.y-MH);if(e>1.6f){float c=mx(.06f,1.6f/e);v->v=V(u.x*c,mx(u.y,v->ground?20:u.y),u.z*c);}} // no faster into a cliff than the legs can lift it up there
  v->fwd=dot(vel,F);v->speed=len(vel);v->beta=v->drift=0;v->thr=go;turn_(v,q,hy);}
int mechPlan(Match*m,const Veh*v,V3 T,float*yaw,float*pitch,float*c,float*time){const float*lp=VD[V_mech].leap,g=GR(m,v->o);V3 p=v->p;float x=wr(T.x-p.x),z=wr(T.z-p.z),D=sq(x*x+z*z),dy=mx(T.y,0)+MH-p.y;if(D<9)return 0;static const float E[3]={36*DEG,50*DEG,66*DEG};
#define RNG(s,O) {float S=(s)*Q,K=S*S/(2*g);O=K<dy+.5f?-1:(s)*C*(S/g+sq(2*(K-dy)/(g*FALL)));}
  for(int j=0;j<3;j++){float C=mcos(E[j]),Q=msin(E[j]),a=lp[0],b=lp[1],r;RNG(b,r)if(r<D)continue;for(int i=0;i<12;i++){float s=(a+b)/2;RNG(s,r)if(r<D)a=s;else b=s;}
    V3 L[112];int n=mechArc(p,V(x/D*b*C,b*Q,z/D*b*C),g,L,112);if(dxz(L[n-1].x,L[n-1].z,T.x,T.z)>6)continue;*yaw=matan2(-x,-z);*pitch=(E[j]-38*DEG)/1.15f-.04f;*c=cl((b-lp[0])/(lp[1]-lp[0]),.15f,1);*time=n*.06f;return 1;}return 0;}
int rideDrive(Match*m,Veh*v,const In*in){if(v->type==V_ball)ball(m,v,in);else if(v->type==V_hover)hover(m,v,in);else if(v->type==V_mech)mech(m,v,in);else return 0;return 1;}

// ---- augments. TICK: once a step, STAT: what the weapon is now, HURT: what is left of the damage, RAM: it drove into someone
#define TICK(c) static void t_##c(Match*m,int i,Veh*v,V3 at,int n)
#define STAT(c) static void s_##c(Match*m,int i,GunS*s,int n)
#define HURT(c) static float h_##c(Match*m,int i,Veh*v,float d,int why,int n)
#define RAM(c) static void r_##c(Match*m,int i,Veh*v,Tgt t,float sp,int n)
#define KEY(b) (!!(m->p[i].in.k&(b)))
// ball
TICK(piled){CardS*h=HS(piled);RideV*r=&v->r;int j=KEY(K_JUMP);V3 u=v->v;if(r->pil){if(v->ground||v->mv.ic||m->t>h->u){r->pil=0;if(v->ground){float f=cl(r->pilY-at.y,1,45),q=9+f*.25f;EV(m,E_slam,i,.v=U_(q,10),.p=at);bang(m,i,at,q,(100+f*6)*atkOf(m,i),SR_CARD);v->v=V(u.x,9,u.z);v->air=.2f;h->t=m->t+1.5f;}}else{v->softT=0;v->fl=0;v->v=V(u.x*.96f,mn(u.y,-38),u.z*.96f);}r->bo=j;return;}
  if(v->ground){if(j)h->n+=DT;else{if(r->bo&&h->n<.3f&&h->n>0){v->v=V(u.x,11,u.z);v->ground=0;}h->n=0;}}else if(v->air>.25f&&!v->mv.ic&&m->t>h->t&&j&&!r->bo){r->pil=1;r->pilY=at.y;h->u=m->t+3;}r->bo=j;} // bo: Space one step ago
TICK(spind){CardS*h=HS(spind);RideV*r=&v->r;V3 u=v->v;if(KEY(K_JUMP)&&v->ground&&len(u)<7){r->rev=mn(1,r->rev+DT/.8f);return;}if(r->rev>.25f&&v->ground){float k=26+24*r->rev;V3 f=flat_(m->p[i].yaw);v->v=V(f.x*k,u.y,f.z*k);h->u=m->t+1+r->rev;h->t=m->t+3;EV(m,E_dash,i,.b=1,.v=U_(r->rev,100),.p=at);}r->rev=0;}
RAM(spind){if(HS(spind)->u>m->t)hit_(m,i,t,sp*rD(v,t,1,1)*atkOf(m,i),SR_CARD);}
RAM(superb){if(sp>9)burstBall(m,v,40+sp*2.4f);}
HURT(thick){return d*(1-mn(.6f,.1f+.07f*close_(m,i,v->p,20)));}
RAM(scrap){RideV*r=&v->r;if(sp<8)return;if(r->scr>0&&(t.k==T_UNIT||t.k==T_VEH))hit_(m,i,t,sp*rD(v,t,.03f,.04f)*r->scr*atkOf(m,i),SR_CARD);r->scr=mn(24,r->scr+(t.k!=T_UNIT?3:UD[m->u[t.i].type].mass>1?4:1));}
HURT(scrap){float k=mn(v->r.scr,d/11);v->r.scr-=k;return d-k*9;}
// hover
STAT(sidew){Veh*v=rideOf(m,i);if(v&&v->speed>=12&&fab(dot(v->v,qrot(v->q,V(1,0,0))))>v->speed*.75f)s->dmg*=1.5f;}
SF_(int) kicked(Match*m,Veh*v,CardS*h,float cd){if(v->r.kT!=m->t||m->t<h->t)return 0;h->t=m->t+cd;return 1;} // it kicked off in this very step
TICK(ghosts){CardS*h=HS(ghosts);if(kicked(m,v,h,2.5f))h->u=m->t+.9f;}
HURT(ghosts){return why!=SR_CRASH&&m->t<HS(ghosts)->u?0:d;}
TICK(layer){RideP*r=RW(m)->p+i;if(kicked(m,v,HS(layer),1.2f)){r->bomb=V(at.x,at.y-.6f,at.z);r->bombT=m->t+.7f;EV(m,E_hbomb,i,.p=r->bomb);}if(r->bombT>0&&m->t>r->bombT){r->bombT=0;EV(m,E_boom,i,.v=90,.p=r->bomb);bang(m,i,r->bomb,11,125*atkOf(m,i),SR_CARD);}}
TICK(hang){CardS*h=HS(hang);v->r.hang=0;if(v->ground||v->mv.ic){h->n=0;return;}if(!KEY(K_JUMP)||v->latJ||v->air<.2f||h->n>3.5f||v->v.y>4)return;h->n+=DT;v->r.hang=1;v->v.y+=TN_gravity*DT-v->v.y*(1-mexp(-9*DT));}
STAT(hang){Veh*v=rideOf(m,i);if(v&&v->r.hang)s->dmg*=1.6f;}
TICK(press){CardS*h=HS(press);if(v->speed<4&&v->ground){float k=h->n;h->n=mn(3,k+DT);if(k<3&&(int)(k*2)<(int)(h->n*2))EV(m,E_hpress,i,.v=U_(h->n,100),.p=at);return;}if(h->n>.8f&&v->speed>6){float k=h->n/3,q=8+9*k;h->n=0;EV(m,E_pulse,i,.v=U_(q,10),.p=at);bang(m,i,at,q,210*k*atkOf(m,i),SR_CARD);}else if(v->speed>6)h->n=0;}
// mech
static void x_highgr(Match*m,int i,GunS*s,Tgt t,V3 p,float D,V3 d,int n){Veh*v=rideOf(m,i);float e=v?v->p.y-p.y-4:0;if(e<=0)return;hit_(m,i,t,D/(s->pw>0?s->pw:1)*mn(.9f,e/14),s->k);if(e>4)EV(m,E_sgpop,i,.b=C_highgr,.p=p);}
STAT(brace){Veh*v=rideOf(m,i);if(v&&v->r.ch>.25f)s->rate*=1.5f;}
HURT(brace){return v->r.ch>.25f&&why!=SR_CRASH?d*.5f:d;}
// bike
static void k_showoff(Match*m,int i,Veh*v,int n){HS(showoff)->t=m->t+8;}
STAT(showoff){if(HS(showoff)->t>m->t)s->dmg*=1.6f;}
HURT(jink){return v->speed>22&&why!=SR_CRASH?d*.6f:d;}
TICK(rocketb){if(v->ground||v->mv.ic||v->air<.12f||!KEY(K_BOOST)||v->boost<=.02f)return;v->boost-=DT*.55f;V3 f=fwd_(v->q);if(len(v->v)<46)v->v=add(v->v,V(f.x*20*DT,(f.y*20+15)*DT,f.z*20*DT));v->boosting=1;}
HURT(escape){CardS*h=HS(escape);if(m->t<h->u)return 0;if(v->hp-d<v->maxHp*.35f&&m->t>h->t){h->t=m->t+40;h->u=v->safe=m->t+3;v->boost=1;EV(m,E_phoenix,i,.p=v->p);return 0;}return d;}
TICK(buzz){CardS*h=HS(buzz);if(v->speed<15||m->t<h->t)return;h->t=m->t+.3f;if(m->pred)return;Tgt L[48];int c=foes(m,i,at.x,at.z,5,F_ALL,L,48);float r,A=(14+v->speed*.6f)*atkOf(m,i);V3 q;for(int j=0;j<c;j++)if(!isAir(m,L[j])&&spot(m,L[j],&q,&r)&&fab(q.y-at.y)<4){deal(m,i,L[j],A*(L[j].k==T_UNIT?1:.7f),SR_CARD);EV(m,E_puff,i,.p=q);}}
// car
TICK(drift){CardS*h=HS(drift);float b=fab(v->drift);if(v->ground&&b>.22f&&v->speed>9)h->n=mn(1.6f,h->n+DT);else if(h->n>.5f&&b<.12f){if(v->ground){if(len(v->v)<44)v->v=add(v->v,mul(fwd_(v->q),7+7*h->n));h->t=m->t+2.5f+h->n*1.5f;EV(m,E_hop,i,.p=at);}h->n=0;}else h->n=mx(0,h->n-DT*2);}
STAT(drift){if(HS(drift)->t>m->t)s->dmg*=1.6f;}
TICK(gunner){if(!v)return;CardS*h=HS(gunner);if(m->t<h->t)return;h->t=m->t+.5f;if(m->pred)return;int G[8],c=gunsOf(m,i,G),k=gunOf(m,i);for(int j=0;j<c;j++)if(G[j]!=k){k=G[j];break;}GunS s=gunStats(m,i,k);
  float D=mx(24,mn(s.bot+6,70)),r;Tgt L[128],T={0,0,0};V3 q,Q=at,e=V(at.x,at.y+1.2f,at.z);c=foes(m,i,at.x,at.z,D,F_ALL,L,128);for(int j=0;j<c;j++)if(spot(m,L[j],&q,&r)){float l=dxz(q.x,q.z,at.x,at.z);if(l<D){D=l;T=L[j];Q=q;}}
  if(!T.k||!open_(m,e,Q,1))return;EV(m,E_zap,i,.p=e,.q=Q);float d=s.dmg*(s.pel>1?s.pel*.45f:1)*s.rate*.25f*(R(m,i,C_broad)?R(m,i,C_gunner)?1.7f:.7f:1);if(s.rad>0)bang(m,i,Q,s.rad,d*.8f,SR_CARD);else deal(m,i,T,d*(T.k==T_UNIT?1:.75f),k);}
RAM(wedge){hit_(m,i,t,sp*rD(v,t,1,1)*atkOf(m,i),SR_CARD);if(t.k==T_VEH){V3 p=m->v[t.i].p;jolt(m,t.i,v->v.x*.9f,v->v.z*.9f);EV(m,E_slam,i,.v=60,.p=p);}}
TICK(shockb){CardS*h=HS(shockb);if(v->boosting&&!v->r.bo&&m->t>h->t){h->t=m->t+4;EV(m,E_pulse,i,.v=130,.p=at);bang(m,i,at,13,85*atkOf(m,i),SR_CARD);}v->r.bo=v->boosting;}
TICK(topg){CardS*h=HS(topg);h->n=cl(h->n+(v->speed>20?DT/9:-DT/2),0,1);v->topK=1+.3f*h->n;}
STAT(topg){s->dmg*=1+.5f*HS(topg)->n;}
// truck
TICK(fort){CardS*h=HS(fort);h->n=cl(h->n+(v->speed<3?DT:-DT*2),0,1);}
STAT(fort){if(HS(fort)->n>.6f)s->dmg*=1.4f;}
HURT(fort){return HS(fort)->n>.6f?d*.6f:d;}
RAM(plow){CardS*h=HS(plow);if(m->t<h->t)return;h->t=m->t+.35f;V3 p;float r;if(spot(m,t,&p,&r)){EV(m,E_boom,i,.v=60,.p=p);bang(m,i,p,7,(30+sp*2.2f)*atkOf(m,i),SR_CARD);}}
HURT(react){HS(react)->n+=mn(d,200);return d;}
TICK(react){CardS*h=HS(react);if(h->n<130||m->t<h->t)return;h->t=m->t+1.2f;h->n=0;EV(m,E_pulse,i,.v=140,.p=at);bang(m,i,at,14,70*atkOf(m,i),SR_CARD);}
TICK(depot){if(v->speed<7&&!m->pred)heal(m,i,v->maxHp*.03f*DT);}
TICK(train){CardS*h=HS(train);h->n=cl(h->n+(v->speed>12&&fab(v->steer)<.5f?DT/7:-DT/1.5f),0,1);v->topK=1+.55f*h->n;}
// helicopter
TICK(bay){CardS*h=HS(bay);if(m->pred||m->t<h->t||(m->n+i)%4)return;Tgt L[48];V3 q,Q=at;float r,D=9;int c=foes(m,i,at.x,at.z,9,F_ALL,L,48),ok=0;for(int j=0;j<c;j++){if(isAir(m,L[j])||!spot(m,L[j],&q,&r))continue;float l=dxz(q.x,q.z,at.x,at.z)-(L[j].k==T_VEH?r*.8f/.7f:L[j].k==T_FOOT?.5f:r);if(l<D&&q.y<at.y-3&&open_(m,V(at.x,at.y-1.5f,at.z),q,1)){D=l;Q=q;ok=1;}}
  if(!ok)return;h->t=m->t+1.3f;EV(m,E_zap,i,.b=1,.p=at,.q=Q);EV(m,E_boom,i,.v=70,.p=Q);bang(m,i,Q,8,95*atkOf(m,i),SR_CARD);}
TICK(gship){CardS*h=HS(gship);h->n=cl(h->n+(v->speed<5&&!v->ground?DT:-DT*2),0,1);}
STAT(gship){if(HS(gship)->n>.5f){s->dmg*=1.5f;s->range*=1.3f;s->bot*=1.2f;}}
TICK(gust){CardS*h=HS(gust);if(v->alt>16||v->alt<2||m->t<h->t)return;h->t=m->t+.5f;if(m->pred)return;Tgt L[96];V3 q;float r,A=22*atkOf(m,i);int c=foes(m,i,at.x,at.z,12,F_ALL,L,96);for(int j=0;j<c;j++){if(isAir(m,L[j])||!spot(m,L[j],&q,&r))continue;deal(m,i,L[j],A*(L[j].k==T_UNIT?1:.6f),SR_CARD);if(L[j].k==T_VEH){float x=wr(q.x-at.x),z=wr(q.z-at.z),l=sq(x*x+z*z);if(l>0)jolt(m,L[j].i,x/l*7,z/l*7);}}}
HURT(flares){if(why==SR_CRASH)return d;CardS*h=HS(flares);if(m->t<h->u)return 0;if(m->t>h->t&&d>8){h->t=m->t+9;h->u=m->t+1.5f;EV(m,E_flares,i,.p=v->p);return 0;}return d;}
TICK(diveb){if(v->v.y<-5&&!v->ground)HS(diveb)->t=m->t+1.2f;}
STAT(diveb){if(HS(diveb)->t>m->t)s->dmg*=2;}
const Aug AUG_R[C_N]={[C_piled]={.tick=t_piled},[C_spind]={.tick=t_spind,.ram=r_spind},[C_superb]={.ram=r_superb},[C_thick]={.hurt=h_thick},[C_scrap]={.ram=r_scrap,.hurt=h_scrap},
  [C_sidew]={.stat=s_sidew},[C_ghosts]={.tick=t_ghosts,.hurt=h_ghosts},[C_layer]={.tick=t_layer},[C_hang]={.tick=t_hang,.stat=s_hang},[C_press]={.tick=t_press},[C_highgr]={.hit=x_highgr},[C_brace]={.stat=s_brace,.hurt=h_brace},
  [C_showoff]={.trick=k_showoff,.stat=s_showoff},[C_jink]={.hurt=h_jink},[C_rocketb]={.tick=t_rocketb},[C_escape]={.hurt=h_escape},[C_buzz]={.tick=t_buzz},
  [C_drift]={.tick=t_drift,.stat=s_drift},[C_gunner]={.tick=t_gunner},[C_wedge]={.ram=r_wedge},[C_shockb]={.tick=t_shockb},[C_topg]={.tick=t_topg,.stat=s_topg},
  [C_fort]={.tick=t_fort,.stat=s_fort,.hurt=h_fort},[C_plow]={.ram=r_plow},[C_react]={.tick=t_react,.hurt=h_react},[C_depot]={.tick=t_depot},[C_train]={.tick=t_train},
  [C_bay]={.tick=t_bay},[C_gship]={.tick=t_gship,.stat=s_gship},[C_gust]={.tick=t_gust},[C_flares]={.hurt=h_flares},[C_diveb]={.tick=t_diveb,.stat=s_diveb}};

// ---- the cards that work by themselves
void cardTick(Match*m,int i){Player*P=m->p+i;RideP*r=RW(m)->p+i;if(!alive(m,i)||!P->alive)return;Veh*v=rideOf(m,i);V3 at=v?v->p:P->p;float A=atkOf(m,i);int n;u16 hv=v?(v->gen<<5|(P->veh+1)):0;
  if(r->hv!=hv){r->hv=hv;for(int k=0;k<S_N;k++){r->s[k].u=r->s[k].n=0;if(k==S_showoff||k==S_drift||k==S_diveb)r->s[k].t=0;}r->bombT=0;if(v)v->r.scr=v->r.rev=0,v->r.pil=v->r.hang=v->r.bo=0;} // a new ride starts fresh: only what recharges stays
  if(v)v->topK=1;
  if(v&&(n=R(m,i,C_trail))&&v->speed>12&&v->ground&&dxz(r->tl.x,r->tl.z,at.x,at.z)>2.6f){r->tl=(P2){at.x,at.z};if(!m->pred)fireAt(m,i,V(at.x,at.y-.7f,at.z),11*n*A,2.2f+n,SR_FIRE);}
  if((n=R(m,i,C_pulse))&&m->t>r->puT){r->puT=m->t+4*cdOf(m,i);float q=10+2.5f*n;EV(m,E_pulse,i,.v=U_(q,10),.p=at);bang(m,i,at,q,34*n*A,SR_CARD);}
  if((n=R(m,i,C_tesla))&&m->t>r->teT){r->teT=m->t+.8f;if(!m->pred){Tgt L[128],T={0,0,0};V3 q,Q=at;float D=24,R_;int c=foes(m,i,at.x,at.z,30,F_ALL,L,128);for(int j=0;j<c;j++)if(spot(m,L[j],&q,&R_)){float l=dxz(q.x,q.z,at.x,at.z)-(L[j].k==T_UNIT?0:6);if(l<D){D=l;T=L[j];Q=q;}}if(T.k){EV(m,E_zap,i,.b=1,.p=V(at.x,at.y+1,at.z),.q=Q);deal(m,i,T,26*n*A,SR_CARD);}}}
  if(v&&(n=R(m,i,C_quake))){if(!v->ground)r->qa=VD[v->type].heli>0?0:v->air;else{if(r->qa>1.1f){float q=mn(24,8+r->qa*4);EV(m,E_slam,i,.v=U_(q,10),.p=at);bang(m,i,at,q,55*n*mn(r->qa,3.5f)*A,SR_CARD);}r->qa=0;}}
  EACH(m,i,tick,v,at);if(v&&!v->ob.on)return;
  if(!m->pred){if((n=R(m,i,C_pit))!=r->pit){r->pit=n;if(n)heal(m,i,1e4f);}if((n=R(m,i,C_patch)))heal(m,i,(v?v->maxHp:P->max*2)*.012f*n*DT);}
  if(v&&v->speed>9&&m->t>=v->ramT)for(int k=0;k<NV;k++){Veh*o=m->v+k;if(!o->ob.on||o==v||o->o==i||fab(o->p.y-v->p.y)>2.6f)continue;float x=wr(o->p.x-v->p.x),z=wr(o->p.z-v->p.z),l=sq(x*x+z*z);if(l>VD[v->type].half[2]+VD[o->type].half[2]+.6f||guarded(m,o))continue;if(l<=0)l=1;float a=(v->v.x*x+v->v.z*z)/l,b=a-(o->v.x*x+o->v.z*z)/l;if(a<8||b<8)continue;
    v->ramT=m->t+1;Tgt t={T_VEH,o->gen,(u16)k};hit_(m,i,t,b*VD[v->type].rmD*(1+.6f*R(m,i,C_ram))*A,SR_RAM);if(!v->ob.on)return;EACH(m,i,ram,v,t,b);if(v->ob.on&&v->type==V_ball)pin(m,v);break;}}
void rideWorld(Match*m){if(m->pred)return;RideW*w=RW(m);
  for(int k=0;k<NV;k++)if(m->v[k].ob.on&&m->v[k].driver&&m->v[k].type==V_ball)bowl(m,m->v+k);
  int c=w->nq<5?w->nq:5;for(int k=0;k<c;k++){Later b=w->q[0];w->nq--;for(int j=0;j<w->nq;j++)w->q[j]=w->q[j+1];EV(m,E_boom,b.i,.v=U_(b.r,10),.p=b.p);bang(m,b.i,b.p,b.r,b.d,SR_BOOM);}}
