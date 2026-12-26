#include "game.h"
#define W (m->w)
#define UW e->w
#define LIVE_(i) (W.c[i].ob.on)
#define BIT(b,i) ((b)>>(i)&1)
#define ONU(e) ((e)->used&&(e)->hp>0)
static const struct{u8 n;float t;}TRP[4]={{4,30},{1,50},{3,36},{1,40}};static const u8 TC_[4]={C_runner,C_brute,C_flyer,C_hunter};
// one round after the other. Which kind of site: 0 mountain 1 crater 2 island 3 camp 4 sky island. Camp and island always come together. The last crater holds the Titan
static const u8 ROUND[]={1,0,3,4,1,0,3,4,1,0,3,4,1,1};
#define NR_ 14
#define PAIR(k) ((k)==2?3:(k))
enum{TB=66,TS_=81,TV=72,TVD=216}; // steps a barrel, a slam and a vortex take to come, and how long the vortex drags
SF_(int) kindOf(int s){return(int)map.site[s].k;}
float roundAt(int k){return 45+k*75;}
float holdR(int k){return k==4?20:14;}
float endsAt(const Match*m,const Live*l){int q=kindOf(l->s);for(int k=W.k-1;k>=0;k--)if(ROUND[k]==PAIR(q))return roundAt(k)+(q==4?180:120);return 1e9f;}
float heatOf(const Match*m){float t=m->t/60;return t<6?.5f+.35f*cl((t-1.5f)/4.5f,0,1):.85f+.03f*mn(t-6,10);}
float siegeOf(const Match*m){return .14f+.76f*cl((m->t-150)/390,0,1);}
float behind(const Match*m,int i){if(i>=NP)return 0;int b=0;for(int j=0;j<NP;j++)if(LIVE_(j)&&m->p[j].got>b)b=m->p[j].got;return cl(b-m->p[i].got-1,0,7)*.15f;}
int spikeUp(int k,float t){t+=map.spike[k].ph;return t-4.2f*ifl(t/4.2f)>2.6f;}
// ---- roads. A way is never stored: at each crossing the table says which road leads on, and a unit only knows the road it is on
#define EDGE(e) (map.edge+((e)>>1))
SF_(int) endOf(int e){return(int)(e&1?EDGE(e)->a:EDGE(e)->b);}
SF_(int) npOf(int e){return(int)EDGE(e)->n;}
SF_(P2) ptOf(int e,int k){const Edge*q=EDGE(e);return map.pt[(int)q->at+(e&1?(int)q->n-1-k:k)];}
// from every crossing to base or crossing `to`, all at once. pen: what passing a living base costs. nx: the road to take, 255 none
static void roads(const Match*m,int to,int lane,float pen,int own,float*D,u8*nx){u8 done[28]={0};for(int i=0;i<map.nnode;i++)D[i]=1e9f,nx[i]=255;D[to]=0;for(;;){int u=-1;for(int i=0;i<map.nnode;i++)if(!done[i]&&D[i]<1e8f&&(u<0||D[i]<D[u]))u=i;if(u<0)return;done[u]=1;float c=D[u]+(u<NP&&u!=to&&u!=own&&LIVE_(u)?pen:0);
    for(int e=0;e<map.nedge*2;e++)if(endOf(e)==u&&(!lane||EDGE(e)->lane)){int v=endOf(e^1);if(c+EDGE(e)->len<D[v]){D[v]=c+EDGE(e)->len;nx[v]=e;}}}}
// links join neighbours. When a base falls its links pass on to the bases behind it, so everyone alive always has rivals
void relink(Match*m){float near[NP][NP];u8 nb[NP][NP],nn[NP]={0};zero(W.nrv,NP);for(int c=0;c<NP;c++){W.zone[c]=1<<c;if(!LIVE_(c))continue;float D[NP];u8 done=0;for(int i=0;i<NP;i++)D[i]=1e9f;D[c]=0;for(;;){int u=-1;for(int i=0;i<NP;i++)if(!BIT(done,i)&&D[i]<1e8f&&(u<0||D[i]<D[u]))u=i;if(u<0)break;done|=1<<u;if(u!=c&&LIVE_(u)){near[c][nn[c]]=D[u];nb[c][nn[c]++]=u;continue;}W.zone[c]|=1<<u;
      for(int i=0;i<map.nlink;i++){int a=map.link[i*3],b=map.link[i*3+1];if(a!=u&&b!=u)continue;int v=a==u?b:a;float d=D[u]+dxz(map.core[a].x,map.core[a].z,map.core[b].x,map.core[b].z);if(d<D[v])D[v]=d;}}}
  for(int i=0;i<NP;i++)for(int j=0;j<nn[i];j++){if(j>3&&near[i][j]>=near[i][3]+1)continue;int q=nb[i][j],h=0;for(int k=0;k<W.nrv[i];k++)h|=W.rv[i][k]==q;if(!h)W.rv[i][W.nrv[i]++]=q;h=0;for(int k=0;k<W.nrv[q];k++)h|=W.rv[q][k]==i;if(!h)W.rv[q][W.nrv[q]++]=i;}
  for(int b=0;b<NP;b++){float D[28];u8 nx[28];roads(m,b,1,5000,-1,D,nx);for(int i=0;i<28;i++)W.nh[i][b]=nx[i];}}
int laneAt(Match*m,int from,int to,int k,float*x,float*z){for(int u=from,g=0;u!=to&&g<12;g++){int e=W.nh[u][to];if(e==255)return 0;if(k<npOf(e)){P2 p=ptOf(e,k);*x=p.x;*z=p.z;return 1;}k-=npOf(e);u=endOf(e);}return 0;}
void pathTo(const Match*m,float x,float z,int to,int own,Path*L){float bd=1e9f,D[28];int e=0,k=0;u8 nx[28];for(int i=0;i<map.nedge;i++)for(int j=0;j<npOf(i*2);j++){P2 p=ptOf(i*2,j);float X=wr(p.x-x),Z=wr(p.z-z),d=X*X+Z*Z;if(d<bd)bd=d,e=i*2,k=j;}
  roads(m,to,0,220,own,D,nx);const Edge*E=EDGE(e);float f=k/(E->n-1);int a=(int)E->a,b=(int)E->b;if(!(a!=to&&(b==to||D[b]+E->len*(1-f)<D[a]+E->len*f)))e|=1,k=npOf(e)-1-k;L->k=k;L->e[0]=e;L->n=1;for(int u=endOf(e);u!=to&&nx[u]<255&&L->n<15;u=endOf(nx[u]))L->e[L->n++]=nx[u];}
int pathAt(const Path*L,int i,float*x,float*z){i+=L->k;for(int j=0;j<L->n;j++){int n=npOf(L->e[j]);if(i<n){P2 p=ptOf(L->e[j],i);*x=p.x;*z=p.z;return 1;}i-=n;}return 0;}
// ---- the train. Where it is follows from the clock alone. Wagons: engine, gun, vault, gun
static const float CARD[4][2]={{0,11},{-11.2f,9},{-21.4f,9},{-31.6f,9}};
static V3 railAt(float q){q-=map.raillen*ifl(q/map.raillen);int a=0,b=map.nrail-1;while(b-a>1){int k=(a+b)>>1;if(map.rail[k].s<=q)a=k;else b=k;}const RailP*A=map.rail+a,*B=map.rail+b;float d=B->s-A->s,t=(q-A->s)/(d?d:1);return V(lerp(A->x,B->x,t),lerp(A->y,B->y,t),lerp(A->z,B->z,t));}
Car carAt(float t,int i){float L=CARD[i][1],q=t*TSP+map.railoff+CARD[i][0];V3 a=railAt(q+L*.33f),b=railAt(q-L*.33f);float X=wr(a.x-b.x),Z=wr(a.z-b.z);return(Car){wr(b.x+X/2),(a.y+b.y)/2,wr(b.z+Z/2),matan2(-X,-Z),(a.y-b.y)/sq(X*X+Z*Z),L};}
Car carNow(Match*m,int i);
static CarW*cars(Match*m){if(W.tcn!=m->n){W.tcn=m->n;for(int i=0;i<4;i++){Car c=carAt(m->t,i);W.tc[i]=(CarW){c.x,c.y,c.z,c.yaw,c.sl,c.L};}}return W.tc;}
// metres along and to the right of a wagon's middle, y: the roof's height there
SF_(V3) loc(const CarW*c,float x,float z){float X=wr(x-c->x),Z=wr(z-c->z),s=msin(c->yaw),w=mcos(c->yaw),a=-X*s-Z*w;return V(a,c->y+c->sl*a+ROOF,X*w-Z*s);}
Car carNow(Match*m,int i){CarW c=cars(m)[i];return(Car){c.x,c.y,c.z,c.yaw,c.sl,c.L};}
V3 carSpot(int i,float t,float a,float b){Car c=carAt(t,i);float s=msin(c.yaw),w=mcos(c.yaw);return V(c.x-s*a+w*b,c.y+c.sl*a+ROOF,c.z-w*a-s*b);}
float train_ray(Match*m,V3 o,V3 d,float max,Tgt*T){CarW*C=cars(m);float b=max;if(dxz(C[1].x,C[1].z,o.x,o.z)>max+34)return max;for(int i=0;i<4;i++){const CarW*c=C+i;if(dxz(c->x,c->z,o.x,o.z)>max+9)continue;V3 l=loc(c,o.x,o.z);float s=msin(c->yaw),w=mcos(c->yaw),a=-d.x*s-d.z*w,P[3]={l.x,l.z,o.y-l.y},v[3]={a,d.x*w-d.z*s,d.y-c->sl*a},lo[3]={-c->L/2,-1.6f,-ROOF},hi[3]={c->L/2,1.6f,0},t0=0,t1=max;int no=0;
    for(int k=0;k<3;k++){if(fab(v[k])<1e-6f){no|=P[k]<lo[k]||P[k]>hi[k];continue;}float x=(lo[k]-P[k])/v[k],z=(hi[k]-P[k])/v[k];t0=mx(t0,mn(x,z));t1=mn(t1,mx(x,z));}if(!no&&t0<=t1&&t0<b){b=t0;if(T)*T=(Tgt){T_TRAIN,0,(u16)i};}}return b;}
int trainAt(Match*m,V3 p,V3*q){CarW*C=cars(m);for(int i=0;i<4;i++){V3 l=loc(C+i,p.x,p.z);if(fab(l.x)<C[i].L/2+1.2f&&fab(l.z)<2.2f&&p.y>l.y-1.2f&&p.y<l.y+6){if(q)*q=V(l.x,p.y-l.y,l.z);return i;}}return -1;}
int byTrain(Match*m,float x,float z,float r){CarW*C=cars(m);for(int i=0;i<4;i++){V3 l=loc(C+i,x,z);if(fab(l.z)<2.6f+r&&l.x>-C[i].L/2-r&&l.x<C[i].L/2+(i?r:45))return 1;}return 0;}
// beside a train, on foot or from the saddle: its roof is in reach
int canBoard(Match*m,int i){Player*p=m->p+i;if(p->onTrain||!p->alive||p->out)return 0;V3 q=p->veh>=0?m->v[p->veh].p:p->p;CarW*C=cars(m);float bd=7;int b=0;for(int k=0;k<4;k++){V3 l=loc(C+k,q.x,q.z);float x=mx(0,fab(l.x)-C[k].L/2),z=mx(0,fab(l.z)-1.6f),D=sq(x*x+z*z);if(D<bd&&q.y-C[k].y<14&&q.y-C[k].y>-4)bd=D,b=k+1;}return b;}
void board(Match*m,int i,int k){Player*p=m->p+i;V3 q=p->veh>=0?m->v[p->veh].p:p->p;V3 l=loc(cars(m)+k,q.x,q.z);if(p->veh>=0)leave(m,i,1);p->p=carSpot(k,m->t,cl(l.x,1-CARD[k][1]/2,CARD[k][1]/2-1),cl(l.z,-1,1));p->p=wrap(p->p);p->v=V(0,0,0);p->onTrain=k+1;p->ground=1;p->fl=0;p->exitT=m->t+.3f;EV(m,E_board,i,.b=k,.p=p->p);}
// people on the roof. A bot counts when it rides right beside the vault
static int aboard(Match*m){int B=0;CarW*C=cars(m);for(int i=0;i<NP;i++){Player*p=m->p+i;if(!LIVE_(i)||!p->alive)continue;Veh*v=rideOf(m,i);V3 q=v?v->p:p->p;if(trainAt(m,q,0)>=0||(p->bot&&v&&dxz(q.x,q.z,C[2].x,C[2].z)<11))B|=1<<i;}return B;}
static void crush(Match*m){int i=m->n&3;const CarW c=cars(m)[i];NEARU(m,c.x,c.z,c.L/2+3,k){Unit*e=m->u+k;const UnitT*E=UD+e->type;if(!ONU(e)||e->o==NEU||E->air||m->t<UW.ptT)continue;V3 l=loc(&c,ux(m,e),uz(m,e));if(fab(l.x)<c.L/2+E->r*.5f&&fab(l.z)<1.6f+E->r*.6f){if(e->type==U_boss)UW.ptT=m->t+5;hurt(m,(Tgt){T_UNIT,e->gen,(u16)k},e->type==U_boss?500:1e4f,255,SR_TRAIN);}}}
// ---- the runaway crate flies round the ring road, past every base and every jump between two
static V3 onSeg(P2 a,P2 b,float s){float X=wr(b.x-a.x),Z=wr(b.z-a.z);s=cl(s/mx(sq(X*X+Z*Z),.01f),0,1);X=wr(a.x+X*s);Z=wr(a.z+Z*s);return V(X,mx(hfast(X,Z),0),Z);}
#define RGAP(i) ((i)&1?dxz(ptOf((i)*2,npOf((i)*2)-1).x,ptOf((i)*2,npOf((i)*2)-1).z,ptOf(((i)+1)%16*2,0).x,ptOf(((i)+1)%16*2,0).z):0) // from where one road ends to where the next begins, across a base
static V3 ringAt(float s){for(int i=0;i<16;i++){const Edge*e=map.edge+i;int n=(int)e->n;const P2*p=map.pt+(int)e->at;if(s<e->len)for(int k=0;k<n-1;k++){float D=dxz(p[k].x,p[k].z,p[k+1].x,p[k+1].z);if(s<=D||k==n-2)return onSeg(p[k],p[k+1],s);s-=D;}s-=e->len;float g=RGAP(i);if(s<g||i==15)return onSeg(p[n-1],ptOf((i+1)%16*2,0),s);s-=g;}return V(0,0,0);}
V3 dronePos(float t,float*yaw,float*len_){float L=0;for(int i=0;i<16;i++)L+=map.edge[i].len+RGAP(i);L=6*-ifl(-L/6);int k=ifl((t-210)/300);float d=k&1?-1:1,s=L*(k*3+.5f)/8+d*(t-210-k*300)*22,y=0;V3 p={0,0,0},A=p,B=p;for(int j=-6;j<7;j++){float q=s+j*6;V3 a=ringAt(q-L*ifl(q/L));y+=a.y/13;if(!j)p=a;if(j==-1)A=a;if(j==1)B=a;}
  if(yaw)*yaw=matan2(-wr(B.x-A.x)*d,-wr(B.z-A.z)*d);if(len_)*len_=L;p.y=mx(y,p.y)+10+msin(t*2)*.6f;return p;}
// ---- units: born and gone. m->nu: one past the highest slot in use. A freed slot may still hang in a square's list until the next grid(): hp is 0 then
void grid(Match*m){for(int i=0;i<GN*GN;i++)m->gr[i]=-1;for(int i=m->nu-1;i>=0;i--){Unit*e=m->u+i;if(!ONU(e))continue;int k=gc(wr(ux(m,e)))*GN+gc(wr(uz(m,e)));m->nx[i]=m->gr[k];m->gr[k]=i;}}
SF_(void) bumpT(Match*m,int i){if(!++m->tk.ver[i])m->tk.ver[i]=1;}
#define HP31(e) (u8)mx(1,rnd_(cl((e)->hp/(e)->maxHp,0,1)*31))
static void tellNew(Match*m,int i){Unit*e=m->u+i;Trk*T=&m->tk;T->x[i]=e->x;T->z[i]=e->z;T->vx[i]=T->vz[i]=0;T->n[i]=m->n;T->rail[i]=T->st[i]=0;T->hp[i]=e->used?HP31(e):0;T->meta[i]=e->used?1+(e->gen&15)+(e->type<<4):0;bumpT(m,i);}
void offRail(Match*m,int i){if(m->u[i].rail)m->tk.rail[i]=2;m->u[i].rail=0;m->tend[i]=~0u;} // 2: the pages still have it on rails
static int born(Match*m,int type,int o,int to,float x,float z,float hp){if(m->pred||m->nfree<=0)return -1;int i=m->fr[--m->nfree];if(i>=m->nu)m->nu=i+1;Unit*e=m->u+i;u8 g=e->gen+1;zero(e,sizeof*e);e->gen=g;e->used=1;e->type=type;e->o=o;e->to=e->from=to;e->x=wr(x);e->z=wr(z);e->hp=e->maxHp=hp;e->sln=m->n;e->look=rnd(m)*.3f;e->by=255;e->edge=255;e->y=mx(hfast(e->x,e->z),-1)+(UD[type].air?11:0);m->tend[i]=~0u;tellNew(m,i);return i;}
int monster(Match*m,int type,float x,float z,float hp){int i=born(m,type,NEU,0,x,z,hp);if(i>=0)m->u[i].atk=1;return i;}
// a fresh unit starts at the third point of its road
static void onRoad(Match*m,Unit*e,int from,int wp){e->edge=from==e->to?255:W.nh[from][e->to];e->wp=wp;e->from=e->to;}
int spawn(Match*m,int type,int o,int to,float x,float z){if(m->pred)return -1;if(to<0||to>=NP)to=W.nrv[o]?W.rv[o][0]:(o+1)%NP;float a=rnd(m),b=rnd(m),c=rnd(m),d=rnd(m);int i=born(m,type,o,to,x+(a-.5f)*7,z+(b-.5f)*7,UD[type].hp);if(i<0)return i;Unit*e=m->u+i;e->off=rnd_((c-.5f)*48)*.125f;e->atk=d;onRoad(m,e,o,2);return i;}
void dropUnit(Match*m,int i){Unit*e=m->u+i;if(!e->used)return;e->used=0;e->hp=0;m->fr[m->nfree++]=i;offRail(m,i);tellNew(m,i);if(UW.pack&&!--W.pn[UW.pack-1])W.pk[UW.pack-1]=m->t+25;while(m->nu&&!m->u[m->nu-1].used)m->nu--;}
static void settle(Match*m,Unit*e){e->x=wr(ux(m,e));e->z=wr(uz(m,e));e->sln=m->n;}
// vx vz: the shove as cards give it. Heavy ones take less
void shoveUnit(Match*m,int i,float vx,float vz){Unit*e=m->u+i;if(m->pred||!ONU(e))return;settle(m,e);offRail(m,i);float k=2.4f/(1+UD[e->type].mass);if(!(UD[e->type].spd>0))return;e->vx+=vx*k;e->vz+=vz*k;UW.slp=0;}
// a line of walkers, one against every base that stands
void march(Match*m,int i){if(m->pred)return;V3 q=map.core[i];for(int c=0;c<NP;c++)if(c!=i&&LIVE_(c)){float X=wr(map.core[c].x-q.x),Z=wr(map.core[c].z-q.z),l=sq(X*X+Z*Z);spawn(m,U_boss,i,c,q.x+X/l*24,q.z+Z/l*24);}}
static Live*liveOf(Match*m,int k){for(int i=0;i<NLV;i++){Live*l=W.lv+i;if(l->ob.on&&l->u.k&&l->u.i==k&&l->u.g==m->u[k].gen)return l;}return 0;}
// before the health goes down. d: with everything counted in, also behind() for those that belong to nobody
void unitHurt(Match*m,int k,float d,int by,int src){Unit*e=m->u+k;if(m->pred||e->hp<=0)return;UW.slp=0;if(by>=NP)return;
  // hurt one of a squad and all of it comes for you
  if((src&~BLAST)!=SR_SQUAD&&SQUAD_(e->type)&&!(UW.rushO==by&&UW.rushT>m->t+4.8f)){float x=ux(m,e),z=uz(m,e);NEARU(m,x,z,18,j){Unit*q=m->u+j;if(ONU(q)&&q->o==e->o&&SQUAD_(q->type)&&(q==e||dxz(ux(m,q),uz(m,q),x,z)<18)){q->w.rushT=m->t+5;q->w.rushO=by;q->w.slp=0;}}UW.rushT=m->t+5;UW.rushO=by;}
  if(e->o!=NEU)return;e->by=by;d=mn(d,e->hp);if(e->type==U_drone){W.dr.by=by;W.dr.sc[by]+=d;}else if(e->type==U_gunner){W.tr.by=by;W.tr.sc[by]+=d;}else if(!SQUAD_(e->type)){Live*l=liveOf(m,k);if(l){l->by=by;l->sc[by]+=d;}}}
void unitDead(Match*m,int k,int by,int src){(void)m;(void)k;(void)by;(void)src;} // nothing left to do: objectives see by the slot that their keeper is gone, packs count in dropUnit
// players hurt each other: bots hear of it, and the squads around the one who was hit help
void clash(Match*m,int by,int o,V3 p){if(m->pred||by>=NP||o>=NP||by==o)return;WarP*w=&m->p[o].wp;if(w->clO==by&&m->t<w->clT)return;w->clO=by;w->clT=m->t+.2f;Fight*f=0,*old=W.ft;for(int i=0;i<4;i++){Fight*q=W.ft+i;if(q->t>0&&dxz(q->x,q->z,p.x,p.z)<70){f=q;break;}if(q->t<old->t)old=q;}if(!f)f=old;*f=(Fight){p.x,p.y,p.z,m->t};
  NEARU(m,p.x,p.z,42,j){Unit*e=m->u+j;if(ONU(e)&&e->o==o&&SQUAD_(e->type)&&dxz(ux(m,e),uz(m,e),p.x,p.z)<42){e->helpT=m->t+3;e->helpO=by;e->look=mn(e->look,.05f);UW.slp=0;}}}
// what a rival taken out is worth. By a squad: only with its owner near. Again within 90 s: half as much each time
SF_(int) lately(const Match*m,int o){int n=0;for(int i=0;i<4;i++)n+=m->p[o].dsT[i]>0&&m->t-m->p[o].dsT[i]<90;return n;}
float worth(Match*m,int by,int o,int sq_,V3 p){return sq_&&!BIT(here(m,p.x,p.z,45,0),by)?0:1.f/(1<<lately(m,o));}
void died(Match*m,int o,int by,V3 p){if(m->pred)return;Player*P=m->p+o;int k=by<NP&&by!=o&&LIVE_(by)?by:255,s=P->hitSq,n=lately(m,o);P->wp.ko=k<NP?k+1:0;if(by<NP&&by!=o){float x=(90+25*level(m,o))*worth(m,by,o,s,p);gain(m,by,x,o);if(k<NP&&m->p[k].wp.nem==o+1)gain(m,k,x,o);}if(k==255)return;
  // done by your own hand it sends a missile to their base, and gives yours a shield. Each stops one missile
  int rev=m->p[k].wp.nem==o+1,ms=0;if(!s){Core*c=W.c+o,*b=W.c+k;ms=1;if(c->sh){c->sh--;touch(c);ms=2;}else for(int i=0;i<NRQ;i++)if(!W.rq[i].on){W.rq[i]=(Raid){m->t+2.2f,1600.f/(1<<n),o,k,1};break;}if(!n&&b->sh<3){b->sh++;touch(b);}if(c->ob.on)EV(m,E_raid,k,.b=o,.c=ms==2,.p=c->p);}
  EV(m,E_took,k,.b=o,.c=1+ms,.v=rev,.p=p);if(rev)m->p[k].wp.nem=0;P->wp.nem=k+1;int j=0;for(int i=1;i<4;i++)if(P->dsT[i]<P->dsT[j])j=i;P->dsT[j]=m->t;}
// ---- bases
static void fall(Match*m,int c,int by){Core*C=W.c+c;if(!C->ob.on)return;C->ob.on=0;C->at=m->t;C->hp=0;touch(C);for(int i=m->nu-1;i>=0;i--)if(m->u[i].used&&m->u[i].o==c)dropUnit(m,i);if(by<NP&&by!=c){gain(m,by,600,c);Player*q=m->p+by;if(q->nau<24)q->au[q->nau++]=2;}
  EV(m,E_coreLost,c,.b=by,.p=add(C->p,V(0,2,0)));Player*p=m->p+c;p->out=1;if(p->veh>=0)leave(m,c,1);for(int i=0;i<NV;i++){Veh*v=m->v+i;if(v->ob.on&&v->o==c){EV(m,E_boom,c,.b=1,.v=60,.p=v->p);dropVeh(m,v);}}p->alive=0;p->onTrain=0;p->deadT=1e9f;
  relink(m);for(int i=0;i<m->nu;i++)if(m->u[i].rail)bumpT(m,i);int n=0,l=c;for(int i=0;i<NP;i++)if(LIVE_(i)){if(!n)l=i;n++;}if(n<=1){m->phase=1;m->winner=l;}}
// bases start out tough and soften from 2:30 to minute 9
void coreHit(Match*m,int c,float d,int by){Core*C=W.c+c;if(m->pred||!C->ob.on||m->phase)return;C->hp-=d*siegeOf(m)*(1+.6f*R(m,by,C_siege));C->hit=m->t;C->by=by;touch(C);if(C->hp<=0)fall(m,c,by);}
static void raids(Match*m){for(int i=0;i<NRQ;i++){Raid*q=W.rq+i;if(!q->on||m->t<q->t)continue;q->on=0;if(LIVE_(q->o))hurt(m,(Tgt){T_CORE,0,q->o},q->d,q->k,SR_CARD);}
  // the end: from minute 18 every base crumbles, faster and faster, the weakest first
  if(m->t>1080){u8 o[NP];int n=0;for(int i=0;i<NP;i++)if(LIVE_(i)){int j=n++;while(j&&W.c[i].hp<W.c[o[j-1]].hp)o[j]=o[j-1],j--;o[j]=i;}for(int j=0;j<n&&!m->phase;j++){Core*C=W.c+o[j];C->hp-=DT*(20+(m->t-1080)*.24f);if(C->hp<=0)fall(m,o[j],C->by);}}}
// ---- what comes by the clock: troops, packs, crates
static void troops(Match*m){int cn[NP],all=-1,live=0;for(int q=0;q<NP;q++){int i=(q+m->n)%NP;if(!LIVE_(i))continue;WarP*w=&m->p[i].wp;for(int k=0;k<4;k++){int r=R(m,i,TC_[k]);if(!r){w->tt[k]=0;continue;}int n=TRP[k].n+(r>>1);float T=rnd_(TRP[k].t*(r<3?1:r<5?.72f:.52f));if(!(w->tt[k]>0)){w->tt[k]=m->t<1?m->t+T*rnd(m):m->t+2;continue;}if(m->t<w->tt[k])continue;w->tt[k]=m->t+T;
      if(all<0){all=0;zero(cn,sizeof cn);for(int j=0;j<m->nu;j++)if(m->u[j].used&&m->u[j].type!=U_boss&&m->u[j].o!=NEU)all++,cn[m->u[j].o]++;for(int j=0;j<NP;j++)live+=LIVE_(j);}
      // room every player always has. Room nobody uses goes to whoever needs it, up to 290 units in all
      int room=mx(cl(rnd_(290.f/live),24,48),cn[i]+290-all)-cn[i];for(int j=0;j<n;j++)for(int d=0;d<W.nrv[i];d++)if(room-->0){int to=W.rv[i][d];float x=map.core[i].x,z=map.core[i].z;laneAt(m,i,to,1,&x,&z);if(spawn(m,k,i,to,x,z)>=0)all++,cn[i]++;}}}}
// raiders: small packs all over the map that belong to nobody. They are what you level on between fights, and they grow with the clock
static void packs(Match*m){for(int i=m->n%8;i<map.npack;i+=8){const Pack*q=map.pack+i;if(W.pn[i]||m->t<W.pk[i]||here(m,q->x,q->z,45,0))continue;int j=(int)q->k,n=mn(5,4+ifl(m->t/240));float t=m->t/60;u8 T[12];for(int k=0;k<n;k++)T[k]=U_runner;if(t>3&&j%2)T[n++]=U_brute;if(t>6&&j%3==0)T[n++]=U_flyer,T[n++]=U_flyer;if(t>8&&j%2==0)T[n++]=U_hunter,T[n++]=U_hunter;
    for(int k=0;k<n;k++){float a=k*2.4f;int u=monster(m,T[k],q->x+mcos(a)*(2+k),q->z+msin(a)*(2+k),UD[T[k]].hp*(.62f+t*.05f));if(u<0)break;Unit*e=m->u+u;e->home=1;e->hx=e->x;e->hz=e->z;UW.pack=i+1;W.pn[i]++;}}}
// over every jump between two bases, all at the same moment. Then one on the sky island, one on the mountain top, three in the air off the island's edge, and one in every tunnel
#define XC(i) ((i)-W.ncr+5+map.ntun)
static V3 crAt_(int i,float*br){for(int k=0;k<map.nsup;k++){const Super*s=map.sup+k;if(s->ab0>=0&&!s->rev&&!i--){if(br)*br=9;return V(s->cx,s->cy,s->cz);}}float b=0;V3 p;if(!i)b=26,p=V(map.skx,map.SKY+1.6f,wr(map.skz-28));else if(i==1){const Site*s=map.site;b=16;p=V(s->x,hfast(s->x,s->z+16)+1.6f,s->z+16);}else if(i<5)p=V(wr(map.skx+(i==2?1:i==4?-1:0)*(map.SKR+20)),map.SKY-4,wr(map.skz+(i==3)*(map.SKR+20)));else{const Tunnel*t=map.tun+(i-5);b=7;p=V(t->x,t->y+1.8f,t->z);}if(br)*br=b;return p;}
V3 crAt(int i,float*br){if(br)*br=map.crb[i];return map.crp[i];}
void crInit(void){int n=0;for(int k=0;k<map.nsup;k++)n+=map.sup[k].ab0>=0&&!map.sup[k].rev;n+=5+map.ntun;for(int i=0;i<n&&i<32;i++)map.crp[i]=crAt_(i,map.crb+i);}
static void crates(Match*m){V3 at[NP];float r_[NP];u8 L[NP];int nl=0;for(int j=0;j<NP;j++){Player*p=m->p+j;if(!LIVE_(j)||!p->alive||m->t<p->wp.grT)continue;Veh*v=rideOf(m,j);at[nl]=v?v->p:p->p;r_[nl]=v?p->bot?-1:9:0;L[nl++]=j;}for(int i=m->n&1;i<W.ncr;i+=2){Crate*c=W.cr+i;int x=XC(i),n=x<0?ifl((m->t-20)/60):x==1?ifl((m->t-40)/150):x<5?ifl((m->t-185)/300):ifl((m->t-20)/45);if(n>=0&&n>c->n){c->n=n;if(!c->ob.on){c->ob.on=1;touch(c);}}if(!c->ob.on)continue;
    float br;V3 q=crAt(i,&br);for(int e=0;e<nl&&c->ob.on;e++){int j=L[e];Player*p=m->p+j;V3 d=wv(at[e],q);float r=r_[e]<0?br:r_[e]>0?9:x<0?6:3.5f;if(m->t<p->wp.grT)continue;if(dot(d,d)<r*r){c->ob.on=0;touch(c);p->wp.grT=m->t+1;EV(m,E_grab,j,.b=i,.p=q);gain(m,j,85,NEU);}}}}
// ---- objectives. When one ends, whoever did most of it chooses from gold, the next from silver, everyone else who had a part in it from bronze
static int order_(Match*m,const float*sc,u8*L){int n=0;float T[NP];for(int i=0;i<NP;i++){if(!LIVE_(i)||!(sc[i]>0))continue;float t=rnd(m);int j=n++;while(j&&(sc[i]>sc[L[j-1]]||(sc[i]==sc[L[j-1]]&&t<T[j-1])))L[j]=L[j-1],T[j]=T[j-1],j--;L[j]=i;T[j]=t;}return n;}
static int tally(Match*m,float*sc,int w,V3 p){u8 L[NP];int n=order_(m,sc,L);for(int i=0;i<n;i++){Player*q=m->p+L[i];int r=i>1?0:2-i;if(q->nau<24)q->au[q->nau++]=r;q->got+=r;}if(n)EV(m,E_scored,L[0],.b=n>1?L[1]:255,.c=w,.p=p);zero(sc,NP*4);return n?L[0]:255;}
static V3 siteP(int s){return V(map.site[s].x,map.site[s].y,map.site[s].z);}
SF_(Unit*) unitOf(Match*m,Tgt t){Unit*e=m->u+t.i;return t.k==T_UNIT&&e->gen==t.g&&ONU(e)?e:0;}
static void win(Match*m,Live*l){int t=l->titan,b;l->ob.on=0;touch(l);if(unitOf(m,l->u))dropUnit(m,l->u.i);b=tally(m,l->sc,l->s,siteP(l->s));if(t&&b<NP)march(m,b);}
static void objectives(Match*m){const float D=6*DT;if(W.k<NR_&&m->t>=roundAt(W.k)){int k=W.k++,z=ROUND[k],T=k==NR_-1;EV(m,E_horn,255,.b=1,.c=z,.v=T);for(int s=0;s<map.nsite&&s<NLV;s++){if(PAIR(kindOf(s))!=z)continue;Live*l=W.lv+s;if(l->ob.on)win(m,l);u16 ver=l->ob.ver;*l=(Live){.ob={ver,1,NEU},.s=s,.titan=T,.who=255,.by=255};touch(l);
      if(z!=3&&z!=4){V3 q=siteP(s);int u=monster(m,T?U_titan:U_beast,q.x,q.z,T?13000:z==0?1250+k*170:760+k*120);if(u>=0)l->u=(Tgt){T_UNIT,m->u[u].gen,(u16)u};l->hp=1;}}}
  for(int s=0;s<NLV;s++){Live*l=W.lv+s;if(!l->ob.on)continue;V3 q=siteP(s);int kd=kindOf(s),sky=kd==4;if(m->t>endsAt(m,l)&&!here(m,q.x,q.z,60,sky)){win(m,l);continue;}
    // a place to hold: only the one who is there alone takes it at full speed
    if(!l->u.k){int h=here(m,q.x,q.z,holdR(kd),sky),n=0,first=1,w=255;for(int i=0;i<NP;i++)first&=!(l->sc[i]>0);for(int i=0;i<NP;i++)if(BIT(h,i)){n++;w=i;l->sc[i]+=D+(first?.3f:0);}l->who=n==1?w:255;if(n)l->hp+=D/(sky?16:13)*(n>1?.5f:1);if(l->hp>=1)win(m,l);continue;}
    Unit*e=unitOf(m,l->u);if(!e){win(m,l);continue;}l->hp=e->hp/e->maxHp;UW.ch=here(m,e->x,e->z,60,0)?0:UW.ch+D;if(UW.ch>8&&e->hp<e->maxHp)e->hp=mn(e->maxHp,e->hp+e->maxHp*D*.06f);}
  // the train: shoot out both guns, then be the only one aboard for 8 s
  {Cargo*t=&W.tr;if(!t->ob.on){if(m->t>=t->at){CarW*C=cars(m);t->ob.on=1;t->hp=0;t->who=255;touch(t);EV(m,E_horn,255,.b=2);for(int j=0;j<2;j++){int u=monster(m,U_gunner,C[1+2*j].x,C[1+2*j].z,480+70*mn(t->n,8));t->g[j]=(Tgt){0};if(u>=0){m->u[u].to=j;m->u[u].y=C[1+2*j].y+ROOF;t->g[j]=(Tgt){T_UNIT,m->u[u].gen,(u16)u};}}}}
   else if(!unitOf(m,t->g[0])&&!unitOf(m,t->g[1])){int h=aboard(m);if(!h)t->hp=mx(0,t->hp-D/20);else if(!(h&(h-1))){int w=__builtin_ctz(h);if(t->who!=w){t->hp=mx(0,t->hp-D*.25f);if(t->hp<=0)t->who=w;}else t->hp+=D/8;}
     if(t->hp>=1){CarW*C=cars(m);t->sc[t->who]=1e9f;t->by=t->who;tally(m,t->sc,100,V(C[2].x,C[2].y,C[2].z));t->ob.on=0;t->hp=0;t->n++;t->at=150+240*-ifl(-(m->t+20-150)/240);touch(t);}}}
  {Drone*o=&W.dr;int k=ifl((m->t-210)/300);if(k>o->n&&k>=0){float y;V3 q=dronePos(m->t,&y,0);int u=monster(m,U_drone,q.x,q.z,900+400*k);o->n=k;o->by=255;zero(o->sc,sizeof o->sc);if(u>=0){m->u[u].y=q.y;m->u[u].yaw=y;o->u=(Tgt){T_UNIT,m->u[u].gen,(u16)u};}EV(m,E_horn,255,.b=3,.p=q);}
   if(o->u.k){Unit*e=unitOf(m,o->u);if(!e){Unit*d=m->u+o->u.i;o->u.k=0;tally(m,o->sc,101,V(d->x,d->y,d->z));}else{float L;dronePos(m->t,0,&L);if(m->t-210-o->n*300>L/22){dropUnit(m,o->u.i);o->u.k=0;}}}}}
// ---- barrels
void lightBarrel(Match*m,int k,int by,float in){Boom*b=W.bm+k;if(m->pred||k>=NBM||!b->ob.on||b->fuse>0)return;b->fuse=m->t+in;b->by=by;touch(b);}
void barrelBlast(Match*m,V3 p,float r,int by){if(m->pred)return;for(int i=0;i<NBM;i++){Boom*b=W.bm+i;if(!b->ob.on||b->fuse>0||fab(b->p.y-p.y)>r)continue;V3 d=wv(b->p,p);if(dot(d,d)<r*r)lightBarrel(m,i,by,.02f);}}
static void blow(Match*m,Boom*b){V3 p=b->p;int by=b->by;b->ob.on=0;b->fuse=0;b->v=V(0,0,0);b->at=b->kb?1e9f:m->t+45;touch(b);EV(m,E_boom,by,.b=1,.c=1,.v=90,.p=add(p,V(0,1,0)));for(int i=0;i<NBM;i++)if(W.bm[i].ob.on&&dxz(W.bm[i].p.x,W.bm[i].p.z,p.x,p.z)<10)lightBarrel(m,i,by,.18f);
  Tgt L[128];int n=foes(m,-1,p.x,p.z,9,F_ALL,L,128);for(int i=0;i<n;i++){Tgt T=L[i];V3 q;float r,d;int o;if(T.k==T_UNIT){Unit*e=m->u+T.i;if(!ONU(e))continue;q=V(ux(m,e),e->y,uz(m,e));r=UD[e->type].r;o=e->o;d=o==NEU?mx(330,b->kb?e->maxHp*.14f:0):260;}else if(T.k==T_VEH){Veh*v=m->v+T.i;if(!v->ob.on)continue;q=v->p;r=VD[v->type].half[2]*.8f;o=v->o;d=95;}else{q=m->p[T.i].p;r=.5f;o=T.i;d=95;}
    float D=mx(0,len(wv(q,p))-r);if(D<9)hurt(m,T,d*(1.15f-D/11),o==by?255:by,SR_BOOM);}}
// ---- keepers. Every attack shows on the ground before it lands: barrels fly to a mark and stay there for anyone to shoot, also at the keeper. A slam throws whoever stands in the ring. A vortex drags people, vehicles and those barrels to its middle and sets them off
static void cast(Match*m,Unit*e,int me,int k,float x,float z,float r,int i,int w){Tele*T=0;for(int j=0;j<NTL&&!T;j++)if(!W.tl[j].ob.on)T=W.tl+j;if(!T)return;u16 ver=T->ob.ver;x=wr(x);z=wr(z);*T=(Tele){.ob={ver,1,NEU},.k=k,.i=i,.u={T_UNIT,e->gen,(u16)me},.p=V(x,mx(hfast(x,z),0),z),.from=V(e->x,e->y+UD[e->type].h,e->z),.r=r,.at=m->n+w};touch(T);EV(m,E_cast,NEU,.b=k,.p=T->p);}
static void keeper(Match*m,Unit*e,int me){int big=e->type==U_titan;float R_=big?22:15,far=big?60:46;if(UW.cs&&m->t>UW.cT)UW.cs=0;if(!(UW.cc>0))UW.cc=m->t+2.5f;if(m->t<UW.cc)return;struct{float x,z,D,vx,vz;}L[NV+NP],*T;int n=0;
  for(int i=0;i<NV+NP;i++){V3 p,v;if(i<NV){Veh*q=m->v+i;if(!q->ob.on||!LIVE_(q->o)||guarded(m,q))continue;p=q->p;v=q->v;}else{Player*q=m->p+i-NV;if(!q->alive||q->out||q->veh>=0||m->t<q->safe)continue;p=q->p;v=q->v;}float D=dxz(p.x,p.z,e->x,e->z);if(D<far&&fab(p.y-e->y)<16){L[n].x=p.x;L[n].z=p.z;L[n].D=D;L[n].vx=v.x;L[n++].vz=v.z;}}
  if(!n){UW.cc=m->t+.5f;return;}u8 fr[KBM],c[5],M[5];int nf=0,mine=0,nc=0,nM=0,in=0,out=0;for(int i=NBM-KBM;i<NBM;i++){int t=0;for(int j=0;j<NTL;j++)t|=W.tl[j].ob.on&&!W.tl[j].k&&W.tl[j].i==i;if(!W.bm[i].ob.on&&!t)fr[nf++]=i;mine+=W.bm[i].ob.on&&dxz(W.bm[i].p.x,W.bm[i].p.z,e->x,e->z)<50;}for(int i=0;i<n;i++)in|=L[i].D<R_-1,out|=L[i].D>12;
  if(in)c[nc++]=1,c[nc++]=1;if(mine<4&&nf>3)c[nc++]=0,c[nc++]=0;if(mine||out)c[nc++]=2;for(int i=0;i<nc;i++)if(c[i]+1!=UW.kl)M[nM++]=c[i];if(!nc){UW.cc=m->t+1;return;}int k=nM?M[(int)(rnd(m)*nM)]:c[0],w=k==0?TB:k==1?TS_:TV;T=L+(int)(rnd(m)*n);
  UW.kl=k+1;UW.cs=1;UW.cT=m->t+w*DT;UW.cc=m->t+(w+(k==2?TVD:0))*DT+(big?2.4f:3.2f);e->yaw=matan2(-wr(T->x-e->x),-wr(T->z-e->z));if(k==1)cast(m,e,me,1,e->x,e->z,R_,0,w);else if(k==2)cast(m,e,me,2,T->x+T->vx*.5f,T->z+T->vz*.5f,big?16:12,0,w);
  else{float a=matan2(wr(T->z-e->z),wr(T->x-e->x)),q=big?9:6;a+=(rnd(m)-.5f)*1.2f;P2 P[5];int j=0,b=0;P[j++]=(P2){e->x+mcos(a)*q,e->z+msin(a)*q};for(int i=0;i<n&&i<(big?3:2);i++){float r=rnd(m),s=rnd(m);P[j++]=(P2){L[i].x+L[i].vx*.6f+(r-.5f)*5,L[i].z+L[i].vz*.6f+(s-.5f)*5};}{float r=rnd(m),s=rnd(m);P[j++]=(P2){T->x+(r-.5f)*14,T->z+(s-.5f)*14};}
    for(int i=0;i<j;i++)if(b<(big?4:3)&&b<nf&&hfast(P[i].x,P[i].z)>.2f)cast(m,e,me,0,P[i].x,P[i].z,2.4f,fr[b++],w);}}
SF_(int) inT(const Tele*z,V3 p,float h){float y=p.y-z->p.y;return y<h&&y>-8&&dxz(p.x,p.z,z->p.x,z->p.z)<z->r;}
static void teles(Match*m){for(int j=0;j<NTL;j++){Tele*z=W.tl+j;if(!z->ob.on)continue;int l=(int)(m->n-z->at);
    // a shock marker breaks off a slam or a vortex
    if(!m->pred){Unit*e;if(l>(z->k==2?TVD:0)+24||(z->k&&l<0&&(!(e=unitOf(m,z->u))||UW.shock>m->t))){z->ob.on=0;touch(z);continue;}}if(l<0)continue;
    if(z->k==2&&l<TVD)for(int i=NBM-KBM;i<NBM;i++){Boom*b=W.bm+i;if(!b->ob.on)continue;float X=wr(z->p.x-b->p.x),Z=wr(z->p.z-b->p.z),D=sq(X*X+Z*Z);if(D<z->r+7){if(D>1.6f){b->v=V(X/D*6,0,Z/D*6);b->p.x=wr(b->p.x+b->v.x*DT);b->p.z=wr(b->p.z+b->v.z*DT);b->p.y=hfast(b->p.x,b->p.z);}else b->v=V(0,0,0);}}
    if(m->pred)continue;if(z->k==0){if(!l){Boom*b=W.bm+z->i;b->p=z->p;b->v=V(0,0,0);b->ob.on=1;b->ob.o=NEU;b->fuse=0;b->by=255;b->at=m->t+24;touch(b);EV(m,E_thud,NEU,.p=z->p);}continue;}
    int slam=z->k==1&&!l,burst=z->k==2&&l==TVD;if(!slam&&!burst)continue;EV(m,slam?E_slam:E_burst,NEU,.v=(u16)(z->r*10),.p=add(z->p,V(0,burst,0)));Tgt L[32];int n=foes(m,NEU,z->p.x,z->p.z,burst?4.5f:z->r,1<<T_VEH|1<<T_FOOT,L,32);
    for(int i=0;i<n;i++){int f=L[i].k==T_FOOT;V3 p=f?m->p[L[i].i].p:m->v[L[i].i].p;if(inT(z,p,f&&slam?.6f+mx(0,hfast(p.x,p.z)-z->p.y):4)&&(slam||dxz(p.x,p.z,z->p.x,z->p.z)<4.5f))hurt(m,L[i],slam?f?26:45:f?30:60,255,SR_KEEPER);}
    for(int i=slam?0:NBM-KBM;i<NBM;i++){Boom*b=W.bm+i;if(b->ob.on&&dxz(b->p.x,b->p.z,z->p.x,z->p.z)<(slam?z->r:5))lightBarrel(m,i,255,slam?.15f+rnd(m)*.3f:.05f+rnd(m)*.2f);}}}
static void barrels(Match*m){u8 L[NV];int nl=0;for(int k=0;k<NV;k++)if(m->v[k].ob.on&&dot(m->v[k].v,m->v[k].v)>25)L[nl++]=k;for(int i=0;i<NBM;i++){Boom*b=W.bm+i;if(!b->ob.on){if(b->at>0&&m->t>b->at){b->at=0;b->ob.on=1;touch(b);}continue;}if(b->fuse>0){if(m->t>=b->fuse)blow(m,b);continue;}
    if(b->kb){if(m->t>b->at){b->ob.on=0;b->at=1e9f;touch(b);continue;}if((b->v.x||b->v.z)){V3 a=add(b->p,V(0,.6f,0)),q=add(a,mul(b->v,DT)),v=b->v;if(portCross(m,a,&q,&v)){b->p=V(wr(q.x),q.y-.6f,wr(q.z));b->v=v;touch(b);}}}
    if((i^m->n)&1)for(int k=0;k<nl;k++){Veh*v=m->v+L[k];if(!v->ob.on||fab(v->p.y-b->p.y)>=3)continue;float r=VD[v->type].half[0]+1.1f,X=wr(v->p.x-b->p.x),Z=wr(v->p.z-b->p.z);if(X*X+Z*Z<r*r&&dot(v->v,v->v)>25)lightBarrel(m,i,v->o,.02f);}}}
// ---- what the ground, keepers and charging brutes do to one body. Only this player and the clock count, so the player's own machine comes to the same
static int onSpike(const Spike*k,V3 p,float pad){float X=wr(p.x-k->x),Z=wr(p.z-k->z);return fab(X*k->ux+Z*k->uz)<pad&&fab(Z*k->ux-X*k->uz)<k->w+.3f&&fab(p.y-k->y)<2;}
static void hazVeh(Match*m,Veh*v,float*spT,int o){const VehT*d=VD+v->type;if(v->parked)return;
  if(m->t>*spT&&!(d->heli&&v->alt>1.5f))for(int k=0;k<map.nspike;k++){const Spike*s=map.spike+k;if(fab(wr(v->p.x-s->x))>12||!onSpike(s,v->p,d->half[2]*.75f+.5f)||!spikeUp(k,m->t)||v->p.y-s->y>=d->half[1]+1)continue;*spT=m->t+1.6f;v->flat=m->t+(d->lean?1.5f:4);v->v.x*=.5f;v->v.z*=.5f;if(d->lean)v->w=V(0,0,0);touch(v);EV(m,E_spiked,o,.b=1,.p=v->p);hurtVeh(m,v,v->maxHp*(v->type==V_truck?.1f:.2f),SR_SPIKE,255);if(!v->ob.on)return;break;}
  for(int j=0;j<NTL;j++){Tele*z=W.tl+j;int l=(int)(m->n-z->at);if(!z->ob.on||!z->k||l<0||(z->k==1?l>0:l>=TVD)||!inT(z,v->p,d->heli?5:4)||guarded(m,v))continue;float X=wr(v->p.x-z->p.x),Z=wr(v->p.z-z->p.z),D=sq(X*X+Z*Z);if(D<1e-3f)D=1;float h=d->mass>3000?.5f:1;
    if(z->k==1){if(!v->ground&&!d->heli)continue;v->v=V(v->v.x*.3f+X/D*18*h,8*h,v->v.z*.3f+Z/D*18*h);v->softT=m->t+2.5f;v->softV=5;touch(v);}
    else{float q=mn(D*2,lerp(8,5,D/z->r))*h*DT,a=v->p.x-X/D*q,b=v->p.z-Z/D*q;v->p=V(a,v->p.y+mx(0,hfast(a,b)-hfast(v->p.x,v->p.z)),b);}}}
void hazards(Match*m,int i){Player*p=m->p+i;WarP*w=&p->wp;if(!p->alive||p->out)return;Veh*v=rideOf(m,i);V3 P=v?v->p:p->p;
  // a brute that runs someone over throws them
  if(m->t>w->shT&&!(v?v->parked||guarded(m,v):m->t<=p->safe)){float R_=v?VD[v->type].half[2]*.8f+2.2f:2.8f;NEARU(m,P.x,P.z,R_+2,k){Unit*e=m->u+k;if(e->type!=U_brute||UW.cs!=2||!ONU(e)||e->o==i||fab(P.y-e->y)>=3||dxz(ux(m,e),uz(m,e),P.x,P.z)>=R_||m->t<=w->shT)continue;float l=sq(e->vx*e->vx+e->vz*e->vz),X=e->vx/mx(l,.01f),Z=e->vz/mx(l,.01f);w->shT=m->t+1;if(!v)p->v=V(X*13,6,Z*13),p->ground=0;else{float q=mn(11,11*1200/VD[v->type].mass);v->v=V(v->v.x*.5f+X*q,v->v.y+2,v->v.z*.5f+Z*q);touch(v);}}}
  if(v){hazVeh(m,v,&w->spT,i);return;}
  if(m->t>w->spT)for(int k=0;k<map.nspike;k++){const Spike*s=map.spike+k;if(fab(wr(P.x-s->x))>8||!onSpike(s,P,1.1f)||!spikeUp(k,m->t)||P.y-s->y>=.9f)continue;w->spT=m->t+1.6f;p->v.y=5;p->ground=0;EV(m,E_spiked,i,.p=P);hurtFoot(m,i,35,SR_SPIKE,255);if(!p->alive)return;break;}
  if(m->t>p->safe&&!p->onTrain)for(int j=0;j<NTL;j++){Tele*z=W.tl+j;int l=(int)(m->n-z->at);if(!z->ob.on||!z->k||l<0||(z->k==1?l>0:l>=TVD)||!inT(z,P,4))continue;float X=wr(P.x-z->p.x),Z=wr(P.z-z->p.z),D=sq(X*X+Z*Z);if(D<1e-3f)D=1;if(z->k==1){if(p->ground)p->v=V(X/D*19,9,Z/D*19),p->ground=0,p->fl=0;}else{float q=mn(D*3,lerp(7.4f,4.2f,D/z->r));p->pull=add(p->pull,V(-X/D*q,0,-Z/D*q));}}}
// ---- units think
static const float SEE[4][2]={{38,32},{24,1.6f},{40,30},{45,1.4f}}; // how far squads notice players and vehicles, and hit them from
static const float LIKE[U_N][4]={[U_gunner]={12,-6,-6,99},[U_beast]={4,-6,-6,9},[U_titan]={4,-4,-6,9},[U_boss]={3,9,0,-8}}; // what the others turn to first: units, on foot, vehicles, base. Less is sooner
typedef struct{Tgt t;V3 p;float r,rs,sp;V3 v;u8 o,air;}PV; // players on foot and vehicles, gathered once a step. r: size to notice, rs: size to hit
typedef struct{V3 p,f,r;float a,b;}Block;
#define CHN 1024
typedef struct{PV v[NV+NP];Block b[NV];int n,nb;u64 near[GN];i16 ch[CHN],cn[MAXU];i32 ck[MAXU];float x[MAXU],z[MAXU],r[MAXU];}Ctx; // r: size, below 0 for those in the air
SF_(int) c3(float x){int i=(int)((x+HALF)*(1/3.f));return i<0?0:i>359?359:i;} // x: already wrapped
SF_(int) chk(int k){return k*31&(CHN-1);}
static int tspot(const Match*m,Tgt t,V3*p,float*r){if(t.k==T_UNIT){const Unit*o=m->u+t.i;if(!ONU(o)||o->gen!=t.g)return 0;*p=V(ux(m,o),o->y+(UD[o->type].air?0:1),uz(m,o));*r=UD[o->type].r;return 1;}if(t.k==T_VEH){const Veh*v=m->v+t.i;if(!v->ob.on||v->gen!=t.g)return 0;*p=v->p;*r=VD[v->type].half[2]*.7f;return 1;}
  if(t.k==T_CORE){const Core*c=W.c+t.i;if(!c->ob.on)return 0;*p=add(c->p,V(0,2.5f,0));*r=2;return 1;}if(t.k!=T_FOOT)return 0;const Player*q=m->p+t.i;if(!q->alive||q->out||q->veh>=0)return 0;*p=add(q->p,V(0,1.1f,0));*r=.4f;return 1;}
SF_(int) ownerOf(const Match*m,Tgt t){return t.k==T_VEH?m->v[t.i].o:t.i;}
SF_(float) armour(const Unit*o,float d,int kind){float a=UD[o->type].armor;return kind==KD_bullet&&a>0?d*a:d;}
// squads: first whoever just hurt their own player nearby, then units, then players and vehicles, then the base. A chase ends after 3 s
static void look_(Match*m,Unit*e,const Ctx*C){const UnitT*E=UD+e->type;int sq_=SQUAD_(e->type),pvo=e->tg.k==T_VEH||e->tg.k==T_FOOT,base=0;float t=m->t,b=1e9f,A=E->aggro,x=e->x,z=e->z;Tgt T={0,0,0};const float*S=0,*Q=LIKE[e->type];e->look=sq_?.3f:.35f;
  if(sq_){S=SEE[e->type];if(pvo&&!e->held){if(t>UW.rushT&&(UW.ch+=.3f)>3){UW.ch=0;UW.off2=t+3;}}else UW.ch=0;base=e->o==NEU||dxz(x,z,map.core[e->to].x,map.core[e->to].z)<A+8;}
  NEARU(m,x,z,A+5,k){const Unit*o=m->u+k;if(o->o==e->o||!ONU(o))continue;const UnitT*O=UD+o->type;float X=wr(ux(m,o)-x),Z=wr(uz(m,o)-z),r=A+O->r,D=X*X+Z*Z;if(D>r*r||(O->air&&!E->hitsAir)||o->y>e->y+55)continue;D=sq(D)-O->r+(sq_?100:Q[0]);if(D<b)b=D,T=(Tgt){T_UNIT,o->gen,(u16)k};}
  for(int i=0;i<C->n;i++){const PV*v=C->v+i;if(v->o==e->o||(v->air&&!E->hitsAir)||v->p.y>e->y+55)continue;float D=dxz(v->p.x,v->p.z,x,z)-v->r;if(D>130)continue;if(!sq_){if(D>A)continue;D+=v->t.k==T_FOOT?Q[1]:Q[2];}
    else{int help=t<e->helpT&&v->o==e->helpO,rush=t<UW.rushT&&v->o==UW.rushO;if(D>(rush?130:S[base&&!help])||(!rush&&t<UW.off2&&D>S[1]))continue;D+=help?0:rush?140:300;}if(D<b)b=D,T=v->t;}
  if(e->o!=NEU&&LIVE_(e->to)&&e->to!=e->o){float D=dxz(map.core[e->to].x,map.core[e->to].z,x,z)-2;if(D<=A&&D+(sq_?500:Q[3])<b)T=(Tgt){T_CORE,0,e->to};}
  e->tg=T;}
// a brute stops, roars, then runs straight at where its prey will be. 1: it is busy with that
#define DASH 28.f
static int charge(Match*m,Unit*e,const Ctx*C){float t=m->t,r;V3 s;if((UW.cs==1||UW.cs==2)&&!UW.cg.k)UW.cs=0;if(!UW.cs){Tgt T=e->tg;if(T.k!=T_FOOT&&T.k!=T_VEH){UW.cc=mx(UW.cc,t+1.2f);return 0;}if(t<UW.cc||!tspot(m,T,&s,&r))return 0;float D=dxz(s.x,s.z,e->x,e->z);if(D<4||D>30||fab(s.y-e->y)>6)return 0;UW.cs=1;UW.cT=t+.55f;UW.cg=T;UW.cx=0;UW.cz=1;EV(m,E_roar,e->o,.p=V(e->x,e->y,e->z));}
  e->vx=e->vz=0;if(UW.cs==1){float L=14;if(tspot(m,UW.cg,&s,&r)){V3 v=UW.cg.k==T_VEH?m->v[UW.cg.i].v:m->p[UW.cg.i].v;float k=dxz(s.x,s.z,e->x,e->z)/DASH*.85f,X=wr(s.x-e->x)+v.x*k,Z=wr(s.z-e->z)+v.z*k,l=sq(X*X+Z*Z);if(l<.01f)l=1;UW.cx=X/l;UW.cz=Z/l;L=mn(38,l+6);}e->yaw=matan2(-UW.cx,-UW.cz);if(t>=UW.cT){UW.cs=2;UW.cT=t+L/DASH;UW.ht=0;e->vx=UW.cx*DASH;e->vz=UW.cz*DASH;EV(m,E_dash,e->o,.p=V(e->x,e->y,e->z),.q=V(UW.cx,0,UW.cz));}}
  else if(UW.cs==2){e->vx=UW.cx*DASH;e->vz=UW.cz*DASH;for(int i=0;i<C->n;i++){const PV*v=C->v+i;u32 bit=1u<<(v->t.k==T_FOOT?v->t.i:NP+v->t.i);if(v->o==e->o||v->air||(UW.ht&bit)||fab(v->p.y-e->y)>4||dxz(v->p.x,v->p.z,e->x,e->z)>2.2f+v->r)continue;UW.ht|=bit;hurt(m,v->t,(v->t.k==T_FOOT?39:73)*(e->o==NEU?heatOf(m):1),e->o,SR_SQUAD);if(!ONU(e))return 1;}if(t>=UW.cT){UW.cs=3;UW.cT=t+.6f;e->vx=e->vz=0;}}
  else if(t>=UW.cT){UW.cs=0;UW.cc=t+3.2f;}
  float y=mx(hfast(e->x,e->z),-1);if(y!=e->y)e->y=y;return 1;}
// the base it went for fell: on to there, then to the rival with the fewest of its kind on the way
static void retarget(Match*m,Unit*e,int me){int b=e->to,n[NP]={0},to=-1;if(e->type==U_boss){float bd=1e9f;for(int i=0;i<m->nu;i++){Unit*q=m->u+i;if(i!=me&&q->used&&q->type==U_boss&&q->o==e->o)n[q->to]++;}for(int i=0;i<NP;i++)if(LIVE_(i)&&i!=e->o){float D=n[i]*1e4f+dxz(map.core[i].x,map.core[i].z,e->x,e->z);if(D<bd)bd=D,to=i;}if(to>=0)e->to=e->from=to;return;}
  for(int i=0;i<m->nu;i++)if(m->u[i].used&&m->u[i].o==e->o)n[m->u[i].to]++;float bc=0;for(int j=0;j<W.nrv[e->o];j++){int x=W.rv[e->o][j];float c=n[x]*60+dxz(map.core[b].x,map.core[b].z,map.core[x].x,map.core[x].z);if(to<0||(fab(c-bc)>1?c<bc:(x+me)%NP<(to+me)%NP))to=x,bc=c;}
  if(to>=0&&LIVE_(to)&&to!=e->o)e->to=to;} // from stays: that is where its road goes until then
static void reroute(Match*m,Unit*e){float bd=1e9f;onRoad(m,e,e->o,0);int best=255,bk=0;for(int u=e->o,g=0;u!=e->to&&g<12;g++){int q=W.nh[u][e->to];if(q==255)break;for(int k=0;k<npOf(q);k++){P2 p=ptOf(q,k);float D=dxz(p.x,p.z,e->x,e->z);if(D<bd)bd=D,best=q,bk=k;}u=endOf(q);}e->edge=best;e->wp=bk;}
// where its road leads. 0: nowhere
static int onward(Match*m,Unit*e,float*tx,float*tz){if(e->edge==255){onRoad(m,e,e->o,0);if(e->edge==255)return 0;}int n=npOf(e->edge),at=endOf(e->edge),last=at==e->to;if(last)e->from=at;if(e->wp>=n-1&&last){*tx=map.core[e->to].x;*tz=map.core[e->to].z;return 1;}if(e->wp>=n)e->wp=n-1;P2 w=ptOf(e->edge,e->wp);*tx=w.x;*tz=w.z;if(e->wp<n-1){P2 q=ptOf(e->edge,e->wp+1);float X=wr(q.x-e->x),Z=wr(q.z-e->z),l=sq(X*X+Z*Z);if(l>.01f)*tx-=Z/l*e->off,*tz+=X/l*e->off;}
  if(dxz(w.x,w.z,e->x,e->z)<8&&++e->wp>=n){if(at==e->from)e->from=e->to;int q=at==e->from?255:W.nh[at][e->from];if(q==255)e->wp=n-1;else e->edge=q,e->wp=0;}return 1;}
// ---- rails
P2 railQ(int ed,int wp,float off){int n=npOf(ed);P2 p=ptOf(ed,wp),a=wp?ptOf(ed,wp-1):p,b=wp<n-1?ptOf(ed,wp+1):p;float X=wr(b.x-a.x),Z=wr(b.z-a.z),l=sq(X*X+Z*Z);if(l>.01f)p.x=wr(p.x-Z/l*off),p.z=wr(p.z+X/l*off);return p;}
static void leg(Match*m,int i){Unit*e=m->u+i;P2 q=railQ(e->edge,e->wp,e->off);float X=wr(q.x-e->x),Z=wr(q.z-e->z);int k=-ifl(-sq(X*X+Z*Z)*30/UD[e->type].spd)*2;if(k<2)k=2;m->tend[i]=e->sln+k;e->vx=X*60/k;e->vz=Z*60/k;if(k>4)e->yaw=matan2(-X,-Z);}
// it is at the end of a leg, exactly. Before a base it leaves the rails
void railNext(Match*m,int i){Unit*e=m->u+i;P2 q=railQ(e->edge,e->wp,e->off);int at=endOf(e->edge),n=npOf(e->edge),nx;e->x=q.x;e->z=q.z;e->sln=m->tend[i];if(at==e->to)e->from=at;if(++e->wp>=n-1&&at==e->to){float X=wr(map.core[at].x-e->x),Z=wr(map.core[at].z-e->z),l=UD[e->type].spd/mx(sq(X*X+Z*Z),1);offRail(m,i);e->vx=X*l;e->vz=Z*l;return;}
  if(e->wp>=n){if(at==e->from)e->from=e->to;nx=at==e->from?255:W.nh[at][e->from];if(nx==255){offRail(m,i);e->wp=n-1;e->vx=e->vz=0;return;}e->edge=nx;e->wp=0;}leg(m,i);}
// something it has to think about: ice, a portal, a parked ride, someone who stands in the way
static int inWay(Match*m,int i,const Ctx*C,float x,float z,int all){Unit*e=m->u+i;const UnitT*E=UD+e->type;if(m->nice&&!E->air&&iceNear(m,V(x,e->y,z),14))return 1;if(m->mv.open)for(int p=0;p<NP;p++)if(BIT(m->mv.open,p))for(int k=0;k<2;k++)if(dxz(m->mv.po[p].p[k].x,m->mv.po[p].p[k].z,x,z)<16)return 1;if(!E->air)for(int k=0;k<C->nb;k++)if(dxz(C->b[k].p.x,C->b[k].p.z,x,z)<8)return 1;
  int kx=c3(x),kz=c3(z);for(int a=-1;a<2;a++)for(int b=-1;b<2;b++){int u=kx+a,w_=kz+b,k=(u<0?359:u>359?0:u)*1000+(w_<0?359:w_>359?0:w_);for(int n=C->ch[chk(k)];n>=0;n=C->cn[n]){if(C->ck[n]!=k||n==i||(!all&&m->u[n].rail&&m->u[n].o==e->o))continue;float X=wr(x-C->x[n]),Z=wr(z-C->z[n]),R2=C->r[n],M=E->r+fab(R2)+.2f;if(X*X+Z*Z<M*M&&(R2<0)==(E->air>0)&&ONU(m->u+n))return 1;}}return 0;}
// is what the pages draw wrong enough to tell them?
static void tell(Match*m,int i,int lazy){Unit*e=m->u+i;Trk*T=&m->tk;if(!e->used||e->type==U_drone||e->type==U_gunner)return;int st=e->w.cs&3;if(e->rail){T->x[i]=e->x;T->z[i]=e->z;if(T->rail[i]!=1){T->rail[i]=1;bumpT(m,i);}return;}
  float x=ux(m,e),z=uz(m,e),t=(int)(m->n-T->n[i])*DT,X=wr(T->x[i]+T->vx[i]*t-x),Z=wr(T->z[i]+T->vz[i]*t-z);if(!T->rail[i]&&st==T->st[i]&&X*X+Z*Z<(lazy?4:.16f))return;float sp=sq(e->vx*e->vx+e->vz*e->vz);int v=mn(rnd_(sp*4),127),a=v?rnd_(matan2(e->vz,e->vx)*(128/(2*PI)))&127:0; // to what fits in a packet, so a line stays right however long it lasts
  T->x[i]=wr(x);T->z[i]=wr(z);T->vx[i]=mcos(a*(2*PI/128))*v*.25f;T->vz[i]=msin(a*(2*PI/128))*v*.25f;T->n[i]=m->n;T->rail[i]=0;T->st[i]=st;bumpT(m,i);}
static void think(Match*m,int i,const Ctx*C,int lazy){Unit*e=m->u+i;const UnitT*E=UD+e->type;int st=m->n-e->sln;float dt=DT*mn(st,8),ox=e->x,oz=e->z,t=m->t;if(st<=0)return;if(e->vx||e->vz){e->x=wr(ux(m,e));e->z=wr(uz(m,e));}e->sln=m->n;
  if(e->type==U_drone){float y;V3 q=dronePos(t,&y,0);e->x=q.x;e->y=q.y;e->z=q.z;e->yaw=y;e->vx=-msin(y)*22;e->vz=-mcos(y)*22;return;}
  const CarW*tc=e->type==U_gunner?m->w.tc+(e->to?3:1):0;if(tc){e->x=tc->x;e->z=tc->z;e->y=tc->y+ROOF;e->vx=-msin(tc->yaw)*TSP;e->vz=-mcos(tc->yaw)*TSP;}
  if((e->vx||e->vz)&&e->o!=NEU&&!E->air&&e->type!=U_boss&&t>UW.ptT){V3 a=V(ox,e->y+1,oz),b=V(ox+wr(e->x-ox),e->y+1,oz+wr(e->z-oz)),v=V(e->vx,0,e->vz);if(portCross(m,a,&b,&v)){UW.ptT=t+4;e->x=wr(b.x);e->z=wr(b.z);e->vx=v.x;e->vz=v.z;UW.slp=0;reroute(m,e);EV(m,E_warp,e->o,.b=T_UNIT,.v=i,.p=V(e->x,b.y,e->z));}}
  if(inField(m,V(e->x,e->y,e->z),e->o)){offRail(m,i);if(!tc)e->vx=e->vz=0;UW.cs=0;e->atk=mx(e->atk,.4f);UW.shock=t+.2f;return;}
  e->look-=dt;if(e->look<=0)look_(m,e,C);
  if(e->rail){if(e->tg.k||!LIVE_(e->to)||e->to==e->o||inWay(m,i,C,e->x,e->z,0))offRail(m,i);else{float h=mx(hfast(e->x,e->z),E->air?0:-1);e->y=E->air?lerp(e->y,h+11,mn(1,st*DT*2)):h;int w=(int)(e->look*60);UW.slp=m->n+(lazy&&w<40+(i&15)?40+(i&15):w);e->look=0;return;}}
  if(e->type==U_brute&&charge(m,e,C)){if(m->nice&&ONU(e))iceStop(m,e,E->r+.2f,90);return;}
  if(e->type==U_beast||e->type==U_titan)keeper(m,e,i);if(e->home&&e->tg.k&&dxz(e->x,e->z,e->hx,e->hz)>75){e->tg.k=0;UW.off2=t+4;e->look=1.5f;}
  float tx=e->x,tz=e->z,tr=0;int stop=0,road=0;V3 p;Tgt T=e->tg;if(T.k&&!tspot(m,T,&p,&tr))T.k=0,e->held=0;int pv=T.k==T_VEH||T.k==T_FOOT;
  if(T.k){tx=p.x;tz=p.z;float D=dxz(tx,tz,e->x,e->z)-tr-E->r,re=pv&&SQUAD_(e->type)?SEE[e->type][1]:E->reach;
    if(T.k==T_CORE&&D<2){int o=e->o,big=e->type==U_boss;V3 q=V(e->x,e->y+1,e->z);dropUnit(m,i);EV(m,E_boom,o,.b=big,.c=2,.v=(u16)(big?140:25+E->r*16),.p=q);hurt(m,T,E->siege,o,SR_SQUAD);return;}
    int held=T.k!=T_CORE&&D<re;if(held&&re>5){if((e->losT-=dt)<=0){e->losT=.2f;e->los=open_(m,V(e->x,e->y+(E->air?0:mx(1.2f,E->h*.7f)),e->z),p,0);}held=e->los;}e->held=held;
    if(held){stop=1;if((e->atk-=dt)<=0){e->atk=E->every+mx(e->atk,-dt);float far=E->reach>5,sp=pv&&far?T.k==T_VEH?len(m->v[T.i].v):sq(m->p[T.i].v.x*m->p[T.i].v.x+m->p[T.i].v.z*m->p[T.i].v.z):0;
        if(!(sp>0&&rnd(m)<cl(sp*.018f,0,.55f))){float d=E->dmg*(pv&&!(E->spd>0)&&e->type!=U_gunner?.35f:e->o==NEU&&E->spd>0?heatOf(m):1);if(T.k==T_UNIT){Unit*o=m->u+T.i;hurt(m,T,armour(o,d,E->kind)*(UD[o->type].war>0?UD[o->type].war:1),e->o,SR_SQUAD);}else hurt(m,T,d*(E->foe>0?E->foe:1),e->o,SR_SQUAD);
          if(e->type==U_brute||e->type==U_boss)NEARU(m,tx,tz,5,k){Unit*q=m->u+k;const UnitT*Q=UD+q->type;if(!ONU(q)||q->o==e->o||k==T.i*(T.k==T_UNIT)-(T.k!=T_UNIT)||Q->air||dxz(ux(m,q),uz(m,q),tx,tz)>=3.2f)continue;hurt(m,(Tgt){T_UNIT,q->gen,(u16)k},d*.6f*(Q->war>0?Q->war:1),e->o,SR_SQUAD);}if(!ONU(e))return;}}}}
  else if(!(E->spd>0));
  else if(e->home){e->held=0;tx=e->hx;tz=e->hz;if(dxz(tx,tz,e->x,e->z)<2){stop=1;
      // raiders at home sleep from one look around to the next. A hit wakes them
      if(!T.k&&e->look>.02f&&e->vx*e->vx+e->vz*e->vz<.3f){e->vx=e->vz=0;int w=(int)(e->look*60);UW.slp=m->n+(lazy&&w<40+(i&15)?40+(i&15):w);e->look=0;return;}}}
  else{e->held=0;if(!LIVE_(e->to)||e->to==e->o)retarget(m,e,i);
    // walkers cross anything in a straight line and leave every base but their own target alone
    if(e->type==U_boss)tx=map.core[e->to].x,tz=map.core[e->to].z;else if(!onward(m,e,&tx,&tz))stop=1;else road=e->edge!=255&&!(e->wp>=npOf(e->edge)-1&&endOf(e->edge)==e->to);}
  float dx=wr(tx-e->x),dz=wr(tz-e->z);
  if(E->spd>0){float l=sq(dx*dx+dz*dz),sp=stop?0:E->spd*(pv&&SQUAD_(e->type)?1.45f:1),sx=0,sz=0;if(l<.001f)l=1;int kx=c3(e->x),kz=c3(e->z);
    // they keep apart
    for(int a=-1;a<2;a++)for(int b=-1;b<2;b++){int u=kx+a,w_=kz+b,k=(u<0?359:u>359?0:u)*1000+(w_<0?359:w_>359?0:w_);for(int n=C->ch[chk(k)];n>=0;n=C->cn[n]){if(C->ck[n]!=k||n==i)continue;float ax=wr(e->x-C->x[n]),az=wr(e->z-C->z[n]),R2=C->r[n],M=E->r+fab(R2)+.2f,D=ax*ax+az*az;if(D<M*M&&D>1e-6f&&(R2<0)==(E->air>0)&&ONU(m->u+n)){D=sq(D);float w=(M-D)/D*.6f;sx+=ax*w;sz+=az*w;}}}
    if(road&&!sx&&!sz&&t>UW.shock&&!inWay(m,i,C,e->x,e->z,1)){e->rail=1;leg(m,i);UW.slp=m->n+(int)(mx(e->look,.1f)*60);e->look=0;if(m->tend[i]-m->n<500)return;offRail(m,i);}
    float kk=mn(1,dt*7),nx=lerp(e->vx,dx/l*sp+cl(sx*6,-4,4),kk),nz=lerp(e->vz,dz/l*sp+cl(sz*6,-4,4),kk);if(stop&&nx*nx+nz*nz<.0025f)nx=nz=0;e->vx=nx;e->vz=nz;
    if(!E->air)for(int k=0;k<C->nb;k++){const Block*v=C->b+k;float X=wr(e->x-v->p.x),Z=wr(e->z-v->p.z);if(X*X+Z*Z>=36||fab(v->p.y-e->y)>=3)continue;float A=X*v->f.x+Z*v->f.z,B=X*v->r.x+Z*v->r.z,b=v->b+E->r;if(fab(A)<v->a+E->r&&fab(B)<b){float s=(b-fab(B))*(B<0?-1:1)*.94f;e->x=wr(e->x+v->r.x*s);e->z=wr(e->z+v->r.z*s);}}
    if(m->nice&&!E->air)iceStop(m,e,E->r+(e->type==U_boss?1:.2f),(e->type==U_brute?70:28)*dt);
    // a walker flattens what stands in its way
    if(e->type==U_boss&&((e->losT-=dt)<=0)){e->losT=.4f;int i0=ifl((e->x-4+HALF)/30),i1=ifl((e->x+4+HALF)/30),j0=ifl((e->z-4+HALF)/30),j1=ifl((e->z+4+HALF)/30);for(int a=i0;a<=i1;a++)for(int b=j0;b<=j1;b++){int q=(a+36)%36*36+(b+36)%36;for(int n=map.pg[q];n<map.pg[q+1];n++){int k=map.pn[n];const Prop*o=map.prop+k;if(o->t!=P_ROCK&&!BIT(m->gone[k>>5],k&31)&&dxz(o->x,o->z,e->x,e->z)<3.4f)breakProp(m,k,V(e->vx,0,e->vz));}}}}
  if(!tc){float y=E->air?lerp(e->y,mx(hfast(e->x,e->z),0)+11,mn(1,dt*2)):mx(hfast(e->x,e->z),-1);if(fab(y-e->y)>.01f)e->y=y;}
  if(stop)e->yaw=matan2(-dx,-dz);else if(E->spd>0&&e->vx*e->vx+e->vz*e->vz>.16f)e->yaw=matan2(-e->vx,-e->vz);}
SF_(void) markN(u64*N,float x,float z){int i=gc(wr(x)),j=gc(wr(z));u64 r=0x1ffull<<(j+GN-4)%GN;r=(r|r>>GN)&((1ull<<GN)-1);for(int a=-4;a<=4;a++)N[(i+a+GN)%GN]|=r;}
// a unit thinks 15 times a second, further than 120 m from everyone half as often, a charging brute 30 times, one on rails only to look round. In between it goes straight on: ux(), uz()
void unitsStep(Match*m){if(m->pred||!m->nu||m->n&1)return;for(int i=0;i<m->nu;i++)if(m->n>=m->tend[i]){railNext(m,i);if(!m->u[i].rail)m->u[i].w.slp=0;}int full=!(m->n&3);if(!full&&!W.dash)return;W.dash=0;
  Ctx C;C.n=C.nb=0;cars(m);zero(C.near,sizeof C.near);for(int i=0;i<NV;i++){Veh*v=m->v+i;if(!v->ob.on)continue;markN(C.near,v->p.x,v->p.z);const VehT*d=VD+v->type;if(v->parked||dot(v->v,v->v)<9)C.b[C.nb++]=(Block){v->p,fwd_(v->q),qrot(v->q,V(1,0,0)),d->half[2],d->half[0]};if(LIVE_(v->o)&&!guarded(m,v))C.v[C.n++]=(PV){{T_VEH,v->gen,(u16)i},v->p,d->half[2]*.8f,0,0,v->v,v->o,d->heli&&v->alt>5};}
  for(int i=0;i<NP;i++){Player*p=m->p+i;if(!p->alive||p->out||p->veh>=0)continue;markN(C.near,p->p.x,p->p.z);if(m->t>=p->safe)C.v[C.n++]=(PV){{T_FOOT,0,(u16)i},p->p,.5f,0,0,p->v,i,0};}
  if(!full){for(int i=0;i<m->nu;i++){Unit*e=m->u+i;if(ONU(e)&&UW.cs==2){think(m,i,&C,0);tell(m,i,0);W.dash|=UW.cs==2;}}return;}
  for(int i=0;i<CHN;i++)C.ch[i]=-1;for(int i=m->nu-1;i>=0;i--){Unit*e=m->u+i;if(!ONU(e))continue;float x=C.x[i]=wr(ux(m,e)),z=C.z[i]=wr(uz(m,e));int k=c3(x)*1000+c3(z),c=chk(k);C.ck[i]=k;C.r[i]=UD[e->type].air?-UD[e->type].r:UD[e->type].r;C.cn[i]=C.ch[c];C.ch[c]=i;m->tk.hp[i]=HP31(e);if(e->rail&&!UD[e->type].air&&C.near[gc(x)]>>gc(z)&1)e->y=mx(hfast(x,z),-1);}
  for(int i=0;i<m->nu;i++){Unit*e=m->u+i;if(!ONU(e)||m->n<UW.slp)continue;int lazy=!(C.near[gc(C.x[i])]>>gc(C.z[i])&1);if(lazy&&((m->n>>2)+i&1)&&UW.cs!=2)continue;think(m,i,&C,lazy);tell(m,i,lazy);W.dash|=UW.cs==2;}}
// ---- everything else, once a step
void warInit(Match*m){zero(&W,sizeof W);for(int i=0;i<MAXU;i++)m->tend[i]=~0u;m->nfree=0;m->nu=0;for(int i=MAXU-1;i>=0;i--)m->u[i].used=0,m->fr[m->nfree++]=i;W.tcn=~0u;for(int i=0;i<NP;i++)W.c[i]=(Core){.ob={1,1,i},.p=map.core[i],.hp=8000,.maxHp=8000,.hit=-9,.by=255};for(int i=0;i<NBM;i++){Boom*b=W.bm+i;b->ob.o=NEU;b->by=255;if(i>=NBM-KBM)b->kb=1,b->at=1e9f,b->p.y=-99;else if(i<map.nboom)b->p=map.boom[i],b->ob.on=1;}
  for(int i=0;i<map.npack;i++)W.pk[i]=2+rnd(m)*3;for(int k=0;k<map.nsup;k++)W.ncr+=map.sup[k].ab0>=0&&!map.sup[k].rev;W.ncr+=5+map.ntun;for(int i=0;i<W.ncr;i++)W.cr[i].n=-1;W.tr.at=60;W.tr.who=W.tr.by=255;W.dr.n=-1;W.dr.by=255;for(int i=0;i<NLV;i++)W.lv[i].s=i;relink(m);grid(m);}
void warWorld(Match*m){teles(m);if(m->pred)return;crush(m);if(!m->phase){packs(m);troops(m);if(m->n%6==0)objectives(m);crates(m);raids(m);}barrels(m);
  // rolling on with nobody at the wheel
  for(int i=0;i<NV;i++){Veh*v=m->v+i;if(v->ob.on&&!v->driver&&!v->parked&&m->t>v->flat){float s=0;hazVeh(m,v,&s,v->o);}}}
