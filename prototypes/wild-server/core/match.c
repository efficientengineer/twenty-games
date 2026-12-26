#include "game.h"
#ifdef STAT
#include <x86intrin.h>
long tm_st[16];static long tm0;static int tmk;
#define TM(i) {long t=__rdtsc();if(i)tm_st[i]+=t-tm0;tm0=t;}
#else
#define TM(i)
#endif
void ev(Match*m,Ev e){if(!m->pred)m->ev[m->nev++&(NEV-1)]=e;}
// ---- who can be hit
int alive(const Match*m,int i){return i<NP&&m->w.c[i].ob.on;}
int guarded(const Match*m,const Veh*v){return v->safe>m->t||(v->driver&&m->p[v->o].safe>m->t);}
int isAir(const Match*m,Tgt t){return t.k==T_UNIT?UD[m->u[t.i].type].air>0:t.k==T_VEH&&VD[m->v[t.i].type].heli&&m->v[t.i].alt>5;}
int owner(const Match*m,Tgt t){return t.k==T_UNIT?m->u[t.i].o:t.k==T_VEH?m->v[t.i].o:t.k==T_FOOT||t.k==T_CORE?t.i:255;}
static int barrelSpot(const Match*m,int k,V3*p,float*r){const Boom*b=m->w.bm+k;if(k>=NBM||!b->ob.on)return 0;*p=add(b->p,V(0,.6f,0));*r=.6f;return 1;}
int spot(const Match*m,Tgt t,V3*p,float*r){switch(t.k){
  case T_UNIT:{const Unit*o=m->u+t.i;if(!o->used||o->gen!=t.g||!(o->hp>0))return 0;*p=V(ux(m,o),o->y+(UD[o->type].air?0:1),uz(m,o));*r=UD[o->type].r;return 1;}
  case T_VEH:{const Veh*v=m->v+t.i;if(!v->ob.on||v->gen!=t.g)return 0;*p=v->p;*r=VD[v->type].half[2]*.7f;return 1;}
  case T_FOOT:{const Player*q=m->p+t.i;if(!q->alive||q->out||q->veh>=0)return 0;*p=add(q->p,V(0,.95f,0));*r=.5f;return 1;}
  case T_CORE:*p=add(m->w.c[t.i].p,V(0,2.5f,0));*r=2;return m->w.c[t.i].ob.on;
  case T_BARREL:return barrelSpot(m,t.i,p,r);case T_MINE:*r=.6f;return mineSpot(m,t.i,p);default:return 0;}}
int foes(Match*m,int o,float x,float z,float R_,int kinds,Tgt*L,int cap){int n=0;float X,Z,r;
  if(kinds>>T_UNIT&1){if(R_>400){for(int i=0;i<MAXU&&n<cap;i++){Unit*e=m->u+i;if(e->used&&e->o!=o&&e->hp>0)L[n++]=(Tgt){T_UNIT,e->gen,(u16)i};}}else NEARU(m,x,z,R_+4,q){Unit*e=m->u+q;if(e->o==o||!e->used||!(e->hp>0)||n>=cap)continue;X=wr(ux(m,e)-x);Z=wr(uz(m,e)-z);r=R_+UD[e->type].r;if(X*X+Z*Z<r*r)L[n++]=(Tgt){T_UNIT,e->gen,(u16)q};}}
  if(kinds>>T_VEH&1)for(int i=0;i<NV&&n<cap;i++){Veh*v=m->v+i;if(!v->ob.on||v->o==o||!alive(m,v->o)||guarded(m,v))continue;X=wr(v->p.x-x);Z=wr(v->p.z-z);r=R_+VD[v->type].half[2]*.8f;if(X*X+Z*Z<r*r)L[n++]=(Tgt){T_VEH,v->gen,(u16)i};}
  if(kinds>>T_FOOT&1)for(int i=0;i<NP&&n<cap;i++){Player*p=m->p+i;if(i==o||!p->alive||p->out||p->veh>=0||p->safe>m->t)continue;X=wr(p->p.x-x);Z=wr(p->p.z-z);r=R_+.5f;if(X*X+Z*Z<r*r)L[n++]=(Tgt){T_FOOT,0,(u16)i};}
  if(kinds>>T_CORE&1)for(int i=0;i<NP&&n<cap;i++){if(i==o||!m->w.c[i].ob.on)continue;X=wr(m->w.c[i].p.x-x);Z=wr(m->w.c[i].p.z-z);r=R_+2;if(X*X+Z*Z<r*r)L[n++]=(Tgt){T_CORE,0,(u16)i};}
  V3 q;if(kinds>>T_BARREL&1)for(int i=0;i<NBM&&n<cap;i++)if(barrelSpot(m,i,&q,&r)&&dxz(q.x,q.z,x,z)<R_+r)L[n++]=(Tgt){T_BARREL,0,(u16)i};if(kinds>>T_MINE&1&&m->d.nm)for(int i=0;i<NMINE*5&&n<cap;i++)if(mineSpot(m,i,&q)&&m->d.mi[i/5].ob.o!=o&&dxz(q.x,q.z,x,z)<R_+.6f)L[n++]=(Tgt){T_MINE,0,(u16)i};return n;}
int here(Match*m,float x,float z,float r,int sky){int b=0;for(int i=0;i<NP;i++){Player*p=m->p+i;if(!alive(m,i)||!p->alive||p->out||(sky?p->p.y<=map.SKY-2:p->p.y>=map.SKY-7))continue;float X=wr(p->p.x-x),Z=wr(p->p.z-z);if(X*X+Z*Z<r*r)b|=1<<i;}return b;}
// ---- damage. What the picture shows of it is added up over a step
static void tellHit(Match*m,int by,Tgt t,float d,int dead){if(by>=NP)return;Player*p=m->p+by;for(int i=0;i<p->ndl;i++)if(p->dl[i].t.k==t.k&&p->dl[i].t.i==t.i){p->dl[i].d+=d;p->dl[i].dead|=dead;return;}if(p->ndl<8){V3 q=p->p;float r;spot(m,t,&q,&r);p->dl[p->ndl].t=t;p->dl[p->ndl].d=d;p->dl[p->ndl].p=q;p->dl[p->ndl++].dead=dead;}}
float hurt(Match*m,Tgt t,float d,int by,int src){if(m->pred||!(d>0))return 0;int sqd=(src&~BLAST)==SR_SQUAD;V3 q;float r;
  if((t.k==T_UNIT||t.k==T_VEH)&&m->d.ne&&spot(m,t,&q,&r)&&inField(m,q,owner(m,t)))d*=1.5f;
  if((t.k==T_VEH||t.k==T_FOOT)&&by<NEU&&!sqd&&owner(m,t)!=by&&spot(m,t,&q,&r))clash(m,by,owner(m,t),q);
  switch(t.k){
  case T_UNIT:{Unit*e=m->u+t.i;if(!e->used||e->gen!=t.g||!(e->hp>0))return 0;if(e->o==NEU&&by<NEU){d*=1+behind(m,by);e->by=by;}unitHurt(m,t.i,d,by,src);if(!sqd)tellHit(m,by,t,d,e->hp<=d);e->hp-=d;
    if(e->hp<=0){V3 p=V(e->x,e->y,e->z);int ty=e->type,o=e->o;if(by<NP){if(o!=NEU)m->p[by].kills++;else if(!sqd||here(m,e->x,e->z,45,higher(e->y))>>by&1)gain(m,by,UD[ty].xp*(ty==U_beast?1+m->w.k*.06f:1),NEU);if(!sqd)EACH(m,by,kill,t,add(p,V(0,1,0)));}unitDead(m,t.i,by,src);EV(m,E_kill,by,.b=o,.c=T_UNIT,.v=ty,.p=p);dropUnit(m,t.i);}return d;}
  case T_VEH:{Veh*v=m->v+t.i;if(!v->ob.on||v->gen!=t.g)return 0;if(guarded(m,v))return 0;if(v->speed>20&&R(m,v->o,C_guard))d*=mpow(.75f,R(m,v->o,C_guard));float h=v->hp;hurtVeh(m,v,d,src&~BLAST,by);if(!sqd)tellHit(m,by,t,d,!v->ob.on);return v->ob.on?h-v->hp:h;}
  case T_FOOT:if(m->p[t.i].safe>m->t)return 0;hurtFoot(m,t.i,d,src&~BLAST,by);if(!sqd)tellHit(m,by,t,d,!m->p[t.i].alive);return d;
  case T_CORE:coreHit(m,t.i,d,by);return d;case T_BARREL:lightBarrel(m,t.i,by,.02f);return d;case T_MINE:mineHurt(m,t.i,d,by);return d;case T_ICE:iceHurt(m,t,d,by);return d;}return 0;}
float deal(Match*m,int i,Tgt t,float d,int src){if(t.k==T_UNIT){const UnitT*E=UD+m->u[t.i].type;if(E->armor)d*=src<W_N?mx(E->gun?E->gun:E->armor*.9f,.55f):(src&~BLAST)==SR_RAM?1:.6f;}return hurt(m,t,d,i,src);}
void area(Match*m,int i,V3 p,float r,float d,GunS*s,int src){if(m->pred)return;Tgt L[160];V3 q;float R_;int n=foes(m,i,p.x,p.z,r,F_ALL,L,160);for(int j=0;j<n;j++){if(!spot(m,L[j],&q,&R_))continue;V3 e=wv(q,p);float D=mx(0,len(e)-(L[j].k==T_VEH?R_*1.143f:R_));if(D<r)deal(m,i,L[j],d*(1.15f-.6f*D/r)*(L[j].k==T_FOOT?.6f:1),src|BLAST);}if(s&&i<NP)EACHG(m,i,s,burst,p,r,d);}
void heal(Match*m,int i,float x){if(i>=NP)return;Veh*v=rideOf(m,i);if(v)v->hp=mn(v->maxHp,v->hp+x);Player*p=m->p+i;if(p->alive)p->hp=mn(p->max,p->hp+x*.4f);}
void lit(Match*m,int i,Tgt t,float d,float time,int src){if(!m->pred)burnAdd(m,i,t,d,time,src);}
void proc(Match*m,int i,Tgt t,V3 p,float d,int fire){(void)p;if(i>=NP)return;int st=R(m,i,C_steal);if(st)heal(m,i,d*.12f*st);if(t.k!=T_UNIT&&t.k!=T_VEH&&t.k!=T_FOOT)return;int b=R(m,i,C_burn)+(fire?1:0);if(b)lit(m,i,t,9*b*atkOf(m,i),3,gunOf(m,i));}
// ---- levels
static int lvOf(u32 x){int n=1;while(n<30&&x>=(u32)(65+50*n)){x-=65+50*n;n++;}return n;}
int level(const Match*m,int i){return i<NP?m->p[i].lvl:0;}
float avgLv(const Match*m){int s=0,n=0;for(int i=0;i<NP;i++)if(alive(m,i))s+=m->p[i].lvl,n++;return n?(float)s/n:0;}
void gain(Match*m,int i,float x,int from){if(m->pred||i>=NP||!alive(m,i))return;Player*p=m->p+i;x=x*(1+.2f*mx(0,(from<NP?m->p[from].lvl:0)-p->lvl-1))*(1+.12f*R(m,i,C_learner))*(1+.12f*cl(avgLv(m)-p->lvl,-1.5f,4));p->xp+=rnd_(x);int l=lvOf(p->xp);if(l!=(int)p->lvl){p->lvl=l;EV(m,E_level,i,.v=l,.p=p->p);}}
// ---- what the cards add up to
#define ONE(f,cond) int f{const u8*c=m->p[i].ca;for(int k=1;k<C_N;k++)if(c[k]&&(cond))return k;return 0;}
static ONE(own(const Match*m,int i,int t),CD[k].t==t)static ONE(aug(const Match*m,int i,int t,int q),CD[k].t==t&&CD[k].q==q)
int mvOf(const Match*m,int i){return m->p[i].mvc;}int spOf(const Match*m,int i){return m->p[i].spc;}int vehOf(const Match*m,int i){return m->p[i].vhc;}
int gunsOf(const Match*m,int i,int*L){L[0]=m->p[i].gun[0];L[1]=m->p[i].gun[1];return m->p[i].ngun;}
int gunOf(const Match*m,int i){const Player*p=m->p+i;return p->ngun?p->gun[p->g.gs<p->ngun?p->g.gs:0]:W_rifle;}
int waOf(const Match*m,int i,int w){return m->p[i].wac[w];}int vaOf(const Match*m,int i){return m->p[i].vac;}
float atkOf(const Match*m,int i){return i<NP?1+.12f*R(m,i,C_pow)+.08f*R(m,i,C_sharp)+.3f*R(m,i,C_berserk):1;}
float hpOf(const Match*m,int i){return 1+.15f*R(m,i,C_hp)+.12f*R(m,i,C_tough)+.45f*R(m,i,C_jugger);}
float cdOf(const Match*m,int i){return(vehOf(m,i)==V_bike?.7f:1)/(1+.2f*R(m,i,C_cd));}
float crit(Match*m,int i){int k=R(m,i,C_crit);if(!k)return 1;return rnd(m)<.15f*k?2:1;}
// after any change of cards: everything that is looked up many times a step
void cardsNew(Match*m,int i){Player*p=m->p+i;const u8*c=p->ca;p->nhook=0;p->ngun=0;for(int k=1;k<C_N;k++)if(c[k]){int any=0;for(int f=0;f<(int)(sizeof(Aug)/sizeof(void*));f++)any|=((const void*const*)&AUG_G[k])[f]||((const void*const*)&AUG_R[k])[f];if(any&&p->nhook<24)p->hook[p->nhook++]=k;}
  for(int s=0;s<2;s++)if(p->gun[s]!=0xff&&c[WC[p->gun[s]]]&&!(s&&p->gun[0]==p->gun[1]))p->ngun=s+1;else p->gun[s]=0xff;if(p->gun[0]==0xff&&p->gun[1]!=0xff)p->gun[0]=p->gun[1],p->gun[1]=0xff,p->ngun=1;
  for(int k=1;k<C_N;k++)if(c[k]&&CD[k].t==CT_gun&&p->ngun<2&&CW[k]!=p->gun[0])p->gun[p->ngun++]=CW[k]; // the order they were taken in
  p->mvc=own(m,i,CT_mv);p->spc=own(m,i,CT_sp);int v=own(m,i,CT_veh);p->vhc=v?CW[v]:V_bike;for(int w=0;w<W_N;w++)p->wac[w]=aug(m,i,CT_wa,w);p->vac=aug(m,i,CT_va,p->vhc);for(int k=0;k<NV;k++){Veh*q=m->v+k;if(!q->ob.on||q->o!=i)continue;float M=VD[q->type].hp*hpOf(m,i);q->hp=M>q->maxHp?q->hp+M-q->maxHp:mn(q->hp,M);q->maxHp=M;}}
static int met(int k,const u8*c){for(int g=0;g<CD[k].nn;g++){int ok=0;for(int j=0;j<CD[k].n[g]&&!ok;j++)ok=c[CD[k].need[g][j]]>0;if(!ok)return 0;}return CD[k].nn>0;}
static void after(const u8*c,int k,u8*o){cpy(o,c,C_N);if(CD[k].t==CT_wa||CD[k].t==CT_va)for(int q=1;q<C_N;q++)if(o[q]&&CD[q].t==CD[k].t&&CD[q].q==CD[k].q)o[q]=0;if(!o[k])o[k]=1;}
int cardMore(const Match*m,int i,int k){if(CD[k].t!=CT_wa&&CD[k].t!=CT_va)return 0;u8 a[C_N];const u8*c=m->p[i].ca;after(c,k,a);int n=0;for(int q=1;q<C_N;q++)if(CD[q].t==CT_co)n+=met(q,a)-met(q,c);return n;} // how many combinations card k would make, less those it breaks
static float pull(const Match*m,int i,int k){u8 a[C_N];const u8*c=m->p[i].ca;after(c,k,a);for(int q=1;q<C_N;q++)if(CD[q].t==CT_co&&!met(q,c)&&met(q,a))return 1.7f;return 1;}
// ---- cards. What is owed: augments first, then a weapon for free at the start and one per level
Tok tokOf(const Match*m,int i){const Player*p=m->p+i;if(p->nau)return(Tok){CT_aug,p->au[0],0};if(p->lvl<=p->ln)return(Tok){0xff,0,0};int n=p->ln;if(n==4||n==14){int g=p->gun[n==4?0:1];if((n==4?p->ngun>0:p->ngun>1))return(Tok){CT_wa,0,g};return(Tok){CT_kit,0,0};}if(n==9)return(Tok){CT_va,0,vehOf(m,i)};static const u8 T[8]={CT_gun,CT_mv,CT_veh,CT_gun,CT_kit,CT_kit,CT_kit,CT_sp};return(Tok){n<8?T[n]:CT_kit,0,0};} // CT_kit: a mixed hand
int cardFits(const Match*m,int i,int k,Tok T){const CardT*C=CD+k;const u8*c=m->p[i].ca;int n=c[k];if(!k||T.k==0xff||C->t==CT_co)return 0;for(int j=0;j<4;j++)if(C->no[j]&&c[C->no[j]])return 0;if(k==C_pit)return T.k==CT_kit||T.k==CT_aug;
  if(C->t==CT_wa||C->t==CT_va)return !n&&(T.k==C->t?C->q==T.q:T.k==CT_aug&&T.r==2&&aug(m,i,C->t,C->q));if(T.k==CT_aug)return C->t==CT_aug&&C->r==T.r&&n<C->m;if(T.k==CT_gun)return C->t==CT_gun&&!n;if(T.k!=CT_kit)return C->t==T.k&&!(k==C_heli&&c[C_ice]);
  if(C->t==CT_gun)return n&&(CE[k]?n<3||(n==3&&c[CE[k]]>0):n<5);if(C->t==CT_sp)return n&&n<3;return C->t==CT_kit&&n<C->m&&(!C->q||c[C->q]);}
int rerollOk(const Match*m,int i){int k=tokOf(m,i).k;return !m->p[i].rrU&&k!=CT_mv&&k!=CT_veh&&k!=CT_gun&&k!=0xff;}
SF_(int) ownAug(int k){return CD[k].t==CT_wa||CD[k].t==CT_va;}
static int draw(Match*m,int i,u32*rs,const u8*L,int n){float w[C_N],s=0;for(int j=0;j<n;j++){int k=L[j];s+=w[j]=ownAug(k)?pull(m,i,k):CD[k].t==CT_gun?2:CD[k].t==CT_sp?1.5f:CD[k].q?1.6f:R(m,i,k)?1.5f:1;}float u=rnd_u(rs)*s;int j=0;while((u-=w[j])>0&&j<n-1)j++;return L[j];}
SF_(int) has(const u8*L,int n,int k){for(int i=0;i<n;i++)if(L[i]==k)return 1;return 0;}
static int fresh(u8*L,int n,int want,const u8*old,int no){u8 F[C_N];int f=0,one=1;for(int j=0;j<n;j++)if(!has(old,no,L[j]))F[f++]=L[j];for(int j=1;j<f;j++)one&=CD[F[j]].kd==CD[F[0]].kd;if(f<want||(want>1&&one))return n;cpy(L,F,f);return f;}
SF_(int) without(u8*L,int n,int k){int o=0;for(int j=0;j<n;j++)if(L[j]!=k&&!(k&&CD[k].st&&CD[L[j]].st))L[o++]=L[j];return o;}
static const u8 FRESH[]={C_turret,C_trail,C_pulse,C_burn,C_runner,C_brute,C_flyer,C_hunter,C_gyank,C_iboom};
// a hand of cards. rr: other ones than the first time, once a match
static int hand(Match*m,int i,int rr,u8*l){Tok T=tokOf(m,i);if(T.k==0xff)return 0;Player*p=m->p+i;u8 L[C_N],S[C_N],W[C_N],old[12];int n=0,ns=0,nw=0,no=0,c=0;for(int k=1;k<C_N;k++)if(k!=C_pit&&cardFits(m,i,k,T)&&(k!=C_over||spOf(m,i))&&(k!=C_learner||p->lvl<30))L[n++]=k;
  if(T.k==CT_mv||T.k==CT_veh||T.k==CT_gun){n=n>12?12:n;cpy(l,L,n);return n;}u32 rs=m->seed+i*131+p->pn*1777+rr*97;rnd_u(&rs);int want=T.k==CT_wa||T.k==CT_va?2:avgLv(m)-p->lvl>=1?4:3;if(rr)no=hand(m,i,0,old);
  if(T.k==CT_aug){int o=0;for(int j=0;j<n;j++)if(ownAug(L[j]))S[ns++]=L[j];else L[o++]=L[j];n=o;}if(T.k==CT_kit)for(int j=0;j<n;j++)if(has(FRESH,sizeof FRESH,L[j])&&!R(m,i,L[j]))W[nw++]=L[j];n=fresh(L,n,want,old,no);
  if(nw){u8 N[C_N];int q=0;for(int j=0;j<nw;j++)if(has(L,n,W[j])&&!has(old,no,W[j]))N[q++]=W[j];int k=q?draw(m,i,&rs,N,q):draw(m,i,&rs,W,nw);l[c++]=k;int o=0;for(int j=0;j<n;j++)if(L[j]!=k)L[o++]=L[j];n=o;}
  while(c<want&&n){u8 D[C_N];int d=0,one=c==want-1;for(int j=1;j<c;j++)one&=CD[l[j]].kd==CD[l[0]].kd;if(one)for(int j=0;j<n;j++)if(!c||CD[L[j]].kd!=CD[l[0]].kd)D[d++]=L[j];int k=d?draw(m,i,&rs,D,d):draw(m,i,&rs,L,n);l[c++]=k;n=without(L,n,k);}
  if(nw){int j=(int)(rnd_u(&rs)*c);u8 t=l[0];l[0]=l[j];l[j]=t;}if(c<want&&(T.k==CT_kit||T.k==CT_aug))l[c++]=C_pit;if(ns){ns=fresh(S,ns,1,old,no);l[c++]=draw(m,i,&rs,S,ns);}return c;}
static void offers(Match*m,int i){Player*p=m->p+i;Tok T=tokOf(m,i);u8 k=T.k==0xff?0:1+T.k*3+T.r;if(k==p->offK)return;p->offK=k;p->offN=k?hand(m,i,p->rrU==p->pn+1,p->off):0;}
static void put(Match*m,int i,int k){Player*p=m->p+i;u8*c=p->ca;int t=CD[k].t;if(t==CT_mv||t==CT_veh||t==CT_sp||t==CT_wa||t==CT_va)for(int q=1;q<C_N;q++)if(c[q]&&q!=k&&CD[q].t==t&&CD[q].q==CD[k].q)c[q]=0;c[k]++;
  // combinations come by themselves the moment all parts are there, and go with any of them
  for(int q=1;q<C_N;q++)if(CD[q].t==CT_co)c[q]=met(q,c);static const u8 IT[8]={C_strike,C_emp,C_mines,0,C_grav,C_meteor,C_nova,0};if(t==CT_sp)for(int j=0;j<8;j++)p->inv[j]=IT[j]==k;cardsNew(m,i);if(t==CT_sp)p->spT=0;if(k==C_pit&&spOf(m,i)){for(int j=0;j<7;j++)if(IT[j]==spOf(m,i))p->inv[j]=1;p->spT=0;}if(k==C_walkers)march(m,i);}
void award(Match*m,int i,int c){put(m,i,c);}
void cardTake(Match*m,int i,int k){Tok T=tokOf(m,i);Player*p=m->p+i;if(m->pred||!cardFits(m,i,k,T))return;p->pn++;if(T.k==CT_aug){for(int j=1;j<p->nau;j++)p->au[j-1]=p->au[j];p->nau--;}else p->ln++;put(m,i,k);p->offK=0;touchP(p);EV(m,E_took,i,.v=k,.p=p->p);}
void cardSkip(Match*m,int i){Player*p=m->p+i;if(p->nau){for(int j=1;j<p->nau;j++)p->au[j-1]=p->au[j];p->nau--;}else p->ln++;p->offK=0;}
void owe(Match*m,int i,int r){Player*p=m->p+i;if(p->nau<24)p->au[p->nau++]=r;}
// ---- orders
static int hop(Match*m,int i){int c=canBoard(m,i);if(c)board(m,i,c-1);return c;}
void order(Match*m,int i,int a,int arg){Player*P=m->p+i;if(!a||!alive(m,i))return;
  if(a==A_PICK){if(arg<P->offN)cardTake(m,i,P->off[arg]);}else if(a==A_REROLL){if(rerollOk(m,i)&&!m->pred){P->rrU=P->pn+1;P->offK=0;}}else if(a==A_SWAP)swapGun(m,i);else if(a==A_RIDE)nextRide(m,i);
  else if(a==A_USE){if(m->pred||!P->alive||P->out)return;if(P->veh>=0){if(!hop(m,i))leave(m,i,0);}else if(m->t>P->exitT){int b=-1;float bd=5;for(int k=0;k<NV;k++){Veh*v=m->v+k;if(!v->ob.on||v->o!=i)continue;float D=dxz(v->p.x,v->p.z,P->p.x,P->p.z)-VD[v->type].half[2]*.6f;if(D<bd&&fab(v->p.y-P->p.y)<5)bd=D,b=k;}if(b>=0)enter(m,i,b);else hop(m,i);}}
  else if(a==A_PORT)moveOrder(m,i,a,arg);else dartOrder(m,i,a,arg);}
// ---- where the crosshair looks from and to: the camera hangs behind the ride and looks past it. Looking through the sights the eye is over the roof
void setAim(Match*m,int i,In in){Player*P=m->p+i;P->in=in;P->yaw=in.yaw*(2*PI/65536);P->pitch=cl(in.pit*(PI/65535),-1.5f,1.5f);V3 d=look(P->yaw,P->pitch);Veh*v=rideOf(m,i);P->aim.d=d;if(!v){P->aim.o=add(P->p,V(0,1.65f,0));return;}const VehT*T=VD+v->type;
  if(in.k&K_ZOOM&&gunOf(m,i)==W_sniper){P->aim.o=add(v->p,V(0,T->half[1]+1.3f,0));return;}float pi=cl(.22f-P->pitch,-.1f,1.3f),D=T->cam[0]+v->speed*.045f+(v->boosting?1.1f:0),hd=D*mcos(pi)*1.02f;V3 c=V(v->p.x+msin(P->yaw)*hd,v->p.y+T->cam[1]*.45f+.35f+msin(pi)*D*.85f,v->p.z+mcos(P->yaw)*hd);float g=hfast(c.x,c.z)+.7f;if(c.y<g)c.y=g;P->aim.o=add(c,mul(d,hd+.6f));}
// ---- inputs. One a step. None there: the last one again, and after half a second hands off. Far behind: it starts from the newest
void m_input(Match*m,int i,u32 step,In in){Player*q=m->p+i;if(step<=q->last)return;if(step>q->last+64){int w=0;for(int j=0;j<16;j++)w|=q->qs[j]>q->last;if(w)return;q->last=step-3;}q->q[step&15]=in;q->qs[step&15]=step;}
static In take(Match*m,int i){Player*q=m->p+i;int have=0;u32 hi=q->last;for(int j=0;j<16;j++)if(q->qs[j]>q->last){have++;if(q->qs[j]>hi)hi=q->qs[j];}q->ready=have;if(have>8){In*a=q->q+(++q->last&15),*b=q->q+(q->last+1&15);if(q->qs[q->last&15]==q->last&&a->act&&q->qs[q->last+1&15]==q->last+1&&!b->act){b->act=a->act;b->arg=a->arg;}}u32 n=q->last+1;if(q->qs[n&15]==n){q->last=n;q->miss=0;return q->q[n&15];}In r=q->in;r.act=0;if(have){q->last=n;}if(q->miss<255)q->miss++;if(q->miss>30)r.k=0;return r;}
void m_init(Match*m,u32 seed){zero(m,sizeof*m);m->rs=seed*7919+1;m->seed=seed*2654435761u+7;m->n=1;m->me=255;for(int i=MAXU-1;i>=0;i--)m->fr[m->nfree++]=i;for(int i=0;i<NP;i++){Player*p=m->p+i;p->lvl=1;p->veh=-1;p->bot=1;p->max=p->hp=100;p->gun[0]=p->gun[1]=0xff;p->hitT=p->hurtT=-99;p->hitBy=255;p->name=i;p->p=map.core[i];cardsNew(m,i);}warInit(m);for(int i=0;i<NP;i++)botInit(m,i);grid(m);}
// everything of one player that moves him or his guns. His own machine runs the same ahead of the server
void p_step(Match*m,int i,In in){Player*P=m->p+i;setAim(m,i,in);if(m->pred){order(m,i,in.act,in.arg);Veh*v=rideOf(m,i);if(v)vehStep(m,v,&P->in);footStep(m,i,&P->in);vehPairs(m);setAim(m,i,in);}if(!P->alive||P->out)return;moveStep(m,i,&P->in);hazards(m,i);cardTick(m,i);gunStep(m,i,&P->in);}
void m_step(Match*m){m->n++;m->t=m->n*DT;TM(0)if(m->n%4==0)grid(m);TM(1)int play=!m->phase;
  for(int i=0;i<NP;i++){Player*P=m->p+i;In in=P->human?take(m,i):play&&alive(m,i)?bot(m,i):(In){0};setAim(m,i,in);if(P->out)continue;offers(m,i);if(P->bot&&play)botPick(m,i);if(in.act)order(m,i,in.act,in.arg);if(P->rideWant!=vehOf(m,i)){P->rideWant=vehOf(m,i);if(P->veh>=0){P->bikeAt=0;nextRide(m,i);}}}
  TM(2)if(play)warWorld(m);TM(3)dartWorld(m);TM(4)for(int k=0;k<NV;k++){Veh*v=m->v+k;if(v->ob.on)vehStep(m,v,v->driver?&m->p[v->o].in:0);}TM(5)for(int i=0;i<NP;i++)footStep(m,i,&m->p[i].in);TM(6)vehPairs(m);TM(7)
  for(int i=0;i<NP;i++)p_step(m,i,m->p[i].in);TM(8)moveWorld(m);TM(9)rideWorld(m);TM(10)gunWorld(m);TM(11)for(int k=0;k<NV;k++)if(m->v[k].ob.on)turretStep(m,m->v+k);TM(12)unitsStep(m);TM(13)
  for(int i=0;i<NP;i++){Player*P=m->p+i;for(int j=0;j<P->ndl;j++)EV(m,E_dealt,i,.b=P->dl[j].t.k,.c=P->dl[j].dead,.v=(u16)mn(P->dl[j].d*10,65535),.w=P->dl[j].t.i,.p=P->dl[j].p);P->ndl=0;}}
