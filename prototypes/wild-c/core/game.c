// Ties it together: fixed steps, the camera, what the keys mean, and what an event looks and sounds like
#include "client.h"
#define EX(n) __attribute__((export_name(n)))
Client C;static u8 file[4<<20]__attribute__((aligned(16)));static u32 fr=5;static float EZ=1;static float R1(void){return rnd_u(&fr);}static float R2(void){return rnd_u(&fr)*2-1;}
static const u8 WHITE[4]={255,255,255,255},CREAM[4]={255,242,192,255},GOLD[4]={255,177,46,255},DUST[4]={196,180,140,120},STEEL[4]={207,214,218,255},RED[4]={255,90,60,255};
enum{KW=1,KS=2,KA=4,KD=8,KSP=16,KSH=32,KL=64,KR=128};
void puff(V3 p,V3 v,const u8*c,float s,float l,int tile,int add_,float grow,float grav){s*=EZ;v=mul(v,sq(EZ));if(EZ>1)l*=sq(EZ);C.pf[C.npf++&1023]=(Puff){p,v,0,l,s,grav,grow,{c[0],c[1],c[2],c[3]},tile,add_};}
static void burst(V3 p,const u8*c,int n,float sp,float s,float l,float gr){for(int i=0;i<n;i++)puff(p,V(R2()*sp,R1()*sp*.8f,R2()*sp),c,s*(.6f+R1()*.8f),l*(.6f+R1()*.6f),0,0,-.5f,gr);}
static void star(V3 p,const u8*c,int n,float sp){for(int i=0;i<n;i++){float a=i*6.283f/n;puff(p,V(mcos(a)*sp,(R1()-.3f)*sp*.7f,msin(a)*sp),c,.5f,.4f,2,1,.5f,0);}}
static float vol(V3 p){float d=len(rel(p));return d>140?0:1/(1+d*d*.0012f);}
// the walk: a stride as long as the speed asks, and the foot that stands stays where it is
static void gait(const Ball*b,Look*l){static const float K[4][4]={{1.75f,1.5f,.9f},{.92f,.85f,1.5f},{.82f,.74f,.75f},{1.02f,.92f,.6f}};const float*k=K[b->st&3],Z=b->s;int ride=C.m.t<b->rideT,gr=b->ground||ride;V3 u=ride?sub(b->v,b->rv):b->v,n=ride?b->rn:b->ground?b->n:V(0,1,0);float h=sq(u.x*u.x+u.z*u.z),v=h/(28*b->vs),r=mn(1,DT*9*mx(b->tp,.3f));
  float y=b->pw?matan2(-b->pe.x,-b->pe.z):b->yaw,dy=ang(y-l->yaw);l->yaw=ang(l->yaw+dy*mn(1,(b->pw?14:20)*DT*b->tp));l->bend+=(cl(dy*2.2f,-1,1)-l->bend)*r;
  if(!gr){float q=len(u);V3 f=look(l->yaw,0);if(q>2)n=norm(sub(V(0,1,0),mul(f,.8f*u.y/q)));}l->up=norm(lerp3(l->up,n,r));l->air+=((gr?0:1)-l->air)*r;
  v=mn(v,1.3f);l->st=mn(2,k[2]*(.45f+.75f*v));l->du=lerp(b->st>1?.8f:.7f,b->st>1?.6f:.36f,mn(1,v));{V3 f=look(l->yaw,0);if(f.x*u.x+f.z*u.z<0)h=-h;}if(gr)l->ph+=h*DT*l->du/(l->st*Z);l->ph-=ifl(l->ph);
  float s=msin(l->yaw),c=mcos(l->yaw),d=len(rel(b->p));for(int i=0;i<4;i++){float a=0;if(gr&&!ride&&d<60*Z&&n.y>.5f){float x=(i&1?1:-1)*k[0]*Z,z=(i&2?1:-1)*k[1]*Z,X=c*x+s*z,W=-s*x+c*z;a=(hfast(b->p.x+X,b->p.z+W)-(b->p.y-(n.x*X+n.z*W+BR*Z)/n.y))/Z;}l->h[i]=lerp(l->h[i],cl(a,-.6f,.6f)*200,.3f);}}
static void snap(void){for(int i=0;i<C.np;i++){Ball*b=C.m.b+i;Look*l=C.b+i;C.a[i]=*l;if(b->on&&!l->on){l->up=V(0,1,0);l->yaw=b->yaw;l->bend=l->air=0;C.a[i].on=0;}if(b->on&&len(rel(b->p))<340*C.vf+b->s*20)gait(b,l);l->p=b->p;l->on=b->on;l->fl=mx(0,l->fl-DT*5);}}
static void events(void){for(;C.seen<C.m.nev;C.seen++){Ev*e=C.m.ev+C.seen%NEV;int me=e->a==C.view||e->b==C.view;float v=vol(e->p);V3 p=e->p;if(v<=0&&!me&&e->k!=E_KO&&e->k!=E_WIN&&e->k!=E_FOLD&&e->k!=E_OUT)continue;{int q=e->b>=0&&e->k!=E_TREE&&e->k!=E_SLAM&&e->k!=E_GROW?e->b:e->a;EZ=C.grow&&q>=0&&e->k!=E_GROW&&e->k!=E_BREAK&&e->k!=E_TREE&&e->k!=E_EAT?mx(e->k==E_KO?.4f:.08f,C.m.b[q].s>2?2*mpow(C.m.b[q].s*.5f,.55f):C.m.b[q].s):1;}switch(e->k){
  case E_HIT:{float k=mn(1.6f,e->v/30);C.b[e->b].fl=1;puff(p,V(0,0,0),WHITE,1.6f+2.6f*k,.14f,0,1,.6f,0);star(p,k>1?GOLD:CREAM,6+7*k,9+9*k);burst(p,colr(e->b),5*k,16,.2f,.6f,14);s_noise(.12f+.12f*k,900,120,(.5f+.5f*k)*v);s_tone(190-50*k,45,.18f+.14f*k,(.4f+.3f*k)*v,1);if(me)C.shake=mx(C.shake,.25f+.4f*k);if(e->b==C.view)C.hitT=C.t;
    if(me||v>.3f){Num*n=C.nm+C.nnm++%24;const u8*c=e->b==C.view?RED:e->a==C.view?GOLD:WHITE;*n=(Num){add(p,V(0,2*C.m.b[e->b].s,0)),0,C.m.b[e->b].pct,{c[0],c[1],c[2],255}};}break;}
  case E_CRUNCH:star(p,CREAM,5,8);s_tone(120,60,.12f,.3f*v,1);break;
  case E_CLANG:star(p,CREAM,7,10);s_tone(1150,820,.2f,.18f*v*mn(1,e->v/20),1);s_noise(.08f,4000,2200,.25f*v);if(e->a==C.view)C.shake=mx(C.shake,mn(.5f,e->v*.015f));break;
  case E_PUNCH:for(int i=0;i<6;i++)puff(add(p,V(R2(),R2()*.6f,R2())),mul(e->q,-6-6*R1()),WHITE,.5f,.3f,2,0,1,0);s_noise(.16f,500+900*e->v,200,(.3f+.4f*e->v)*v);s_tone(90+60*e->v,220,.12f,.25f*v,1);if(e->a==C.view)C.shake=mx(C.shake,.12f+.2f*e->v);break;
  case E_CHARGE:if(e->a==C.view)s_tone(180+e->v*260,200+e->v*300,.07f,.12f,1);break;
  case E_SLAM:puff(p,V(0,0,0),e->b?GOLD:WHITE,2,.22f,1,1,2.5f,0);s_tone(70,35,.3f,.6f*v,1);if(e->a==C.view)C.shake=mx(C.shake,.5f);break;
  case E_HOOK:s_tone(700,1300,.07f,.22f*v,1);if(e->b==C.view)s_tone(300,900,.25f,.3f,1);break;case E_UNHOOK:s_tone(900,500,.06f,.12f*v,1);break;case E_SNAP:s_tone(1400,200,.12f,.3f*v,1);star(p,WHITE,5,6);break;
  case E_YANK:star(p,GOLD,10,14);s_tone(200,900,.22f,.4f*v,1);if(me)C.shake=mx(C.shake,.4f);break;
  case E_LAND:if(e->v>6){int n=mn(9,e->v*.4f);for(int i=0;i<n;i++){float a=R1()*6.28f;puff(sub(p,V(0,1,0)),V(mcos(a)*5,1.5f,msin(a)*5),DUST,.6f,.5f,2,0,1.5f,0);}s_tone(90,45,.1f,mn(.3f,e->v*.012f)*v,1);}break;
  case E_JUMP:for(int i=0;i<14;i++)puff(p,V(R2()*6,R1()*5,R2()*6),WHITE,.7f,.5f,2,0,1,0);s_tone(180,720,.35f,.35f*v,1);break;
  case E_TREE:{static const u8 G[4]={70,130,64,255},B[4]={109,81,56,255};burst(add(p,V(0,3,0)),G,14,11,.35f,.9f,14);burst(add(p,V(0,1,0)),B,6,9,.25f,.8f,14);s_noise(.25f,1800,300,.5f*v);break;}
  case E_SPAWN:puff(p,V(0,0,0),colr(e->a),2,.5f,1,1,3,0);if(e->a==C.me){C.yaw=C.m.b[C.me].yaw;C.pit=0;C.view=C.me;}break;
  case E_KO:{if(e->b==C.me)C.by=e->a;if((C.np<=100&&!C.grow)||me)C.fd[C.nfd++%6]=(Feed){e->a,e->b,C.t,e->v>0};const u8*c=colr(e->b);if(e->v){puff(p,V(0,0,0),WHITE,14,.5f,2,1,1.5f,0);star(p,c,26,40);star(p,GOLD,18,26);s_tone(1400,2300,.5f,.3f*mx(.2f,v),1);}
    else{float y=hfast(p.x,p.z);for(int i=0;i<26;i++){float a=R1()*6.28f;puff(V(p.x+mcos(a)*2,y-8+R1()*6,p.z+msin(a)*2),V(mcos(a)*5,22+R1()*22,msin(a)*5),i%3?c:WHITE,1.6f,1.1f,2,0,.6f,0);}s_noise(.8f,300,50,.8f*v);s_tone(260,40,.7f,.5f*v,1);}
    if(e->a==C.me){C.koT=C.t;C.koBy=e->b;s_tone(520,1040,.25f,.3f,1);}if(me)C.shake=mx(C.shake,.7f);if(e->b==C.view)C.pick=e->a>=0&&e->a!=C.me?e->a:-1;break;}
  case E_FOLD:for(int i=0;i<C.np;i++){C.b[i].p=C.a[i].p=C.m.b[i].p;}C.cam=wrap(C.cam);s_tone(90,500,.7f,.4f,1);C.shake=.6f;break;
  case E_EAT:if(e->a==C.view){s_tone(500+e->v*20,900,.05f,.1f,1);puff(p,mul(wv(e->q,p),4),GOLD,.35f*mx(.1f,C.m.b[C.view].s),.2f,0,1,-.6f,0);}break;
  case E_GROW:{float z=BASE[e->b];puff(p,V(0,0,0),GOLD,5*z,.6f,1,1,3,0);star(p,colr(e->a),16,14*z);if(e->a==C.view){C.koT=C.t;C.koBy=-2-e->b;C.shake=.8f;s_tone(140,700,.8f,.5f,1);}break;}
  case E_BREAK:{float z=BASE[(int)e->v+1];puff(p,V(0,0,0),WHITE,5*z,.5f,2,1,1.6f,0);burst(p,colr(e->b),40,14*z,.5f*z,1.3f,14);star(p,GOLD,20,16*z);s_noise(.7f,600,50,.7f*v);s_tone(120,30,.7f,.6f*v,1);if(e->b==C.view){C.shake=1;C.koT=C.t;C.koBy=-10;}else if(e->a==C.me){C.koT=C.t;C.koBy=e->b;}break;}
  case E_WIN:C.endT=C.t;break;}}EZ=1;}
static void input(void){Ball*b=C.m.b+C.me;In i={0};u32 k=C.keys;if(k&KW)i.k|=K_F;if(k&KS)i.k|=K_B;if(k&KA)i.k|=K_L;if(k&KD)i.k|=K_R;if(k&KSP)i.k|=K_BRAKE;if(k&KSH)i.k|=K_BOOST;if(k&KL)i.k|=K_PUNCH;if(k&KR)i.k|=K_HOOK;
  if(C.st>=0){if(C.sy>.35f)i.k|=K_F;if(C.sy<-.35f)i.k|=K_B;if(C.sx>.38f)i.k|=K_R;if(C.sx<-.38f)i.k|=K_L;}
  i.yaw=(int)(ang(C.yaw)*(65536/(2*PI)))&65535;i.pit=C.pit*(65536/PI);if(!b->bot)m_in(&C.m,C.me,i);}
void g_start(int np){C.np=np;static u32 seed;seed+=(u32)(C.t*1000)+77;m_init(&C.m,seed,np,C.wide?KMAX:1,C.grow);C.me=C.view=0;C.m.b[0].bot=0;C.seen=C.m.nev;C.dseen=0;C.in=0;C.yaw=C.m.b[0].yaw;C.pit=0;C.acc=0;C.endT=C.koT=-99;C.nfd=C.nnm=0;C.pick=-1;zero(C.a,sizeof C.a);zero(C.b,sizeof C.b);zero(C.pf,sizeof C.pf);zero(C.nm,sizeof C.nm);snap();snap();}
void g_screen(int s){if(s==S_PLAY&&C.scr==S_MENU){g_start(C.fps);}C.scr=s;C.keys=s==S_PLAY?C.held:0;C.st=-1;C.sx=C.sy=0;for(int i=0;i<8;i++)C.tc[i].id=-1;if(s==S_END)C.endT=C.t;h_lock(s==S_PLAY);}
static void step(void){if(C.scr!=S_MENU)input();m_step(&C.m);snap();events();w_events();C.spin+=DT;Ball*b=C.m.b+C.view;
  // out for good: watch who did it, then whoever is left
  if(C.scr!=S_MENU&&C.m.b[C.me].out&&C.t-C.m.b[C.me].outT>2&&(C.view==C.me||!C.m.b[C.view].lives)){int q=C.pick;if(q<0||C.m.b[q].out)for(q=0;q<C.np&&C.m.b[q].out;)q++;if(q<C.np)C.view=q;}
  C.aimK=0;if(C.scr==S_PLAY&&b->on&&!b->bot&&!b->r.k){C.aimB=-1;C.aimK=hookAim(&C.m,C.view,&C.aimB,&C.aimP);}
  for(int i=0;i<C.np;i++){Ball*o=C.m.b+i;if(!o->on)continue;V3 r=rel(o->p);if(r.x*r.x+r.z*r.z>90*90*mx(1,o->s*o->s*.1f)||dot(r,C.fw)<-6)continue;Look*l=C.b+i;EZ=C.grow?cl(o->s*.7f,.07f,12):1;l->dust+=DT*(o->ground?mx(0,o->speed-9)*.5f:o->fly?45:0);while(l->dust>1){l->dust-=1;if(o->fly)puff(o->p,mul(o->v,.1f),o->pct>120?RED:STEEL,.7f,.5f,2,0,.4f,0);else puff(add(o->p,V(R2()*.6f*o->s,-o->s*1.1f,R2()*.6f*o->s)),V(R2(),1.4f,R2()),DUST,.5f,.6f,2,0,1.6f,0);}}EZ=1;}
static void cam(float dt){Look*A=C.a+C.view,*B=C.b+C.view;Ball*b=C.m.b+C.view;V3 p=add(B->p,mul(wv(A->on?A->p:B->p,B->p),1-C.al));if(C.scr==S_MENU){C.yaw=C.spin*.08f;C.pit=-.16f;}else if(C.m.b[C.view].bot){float y=yawOf_(b);C.yaw=ang(C.yaw+ang(y-C.yaw)*mn(1,dt*2.5f));C.pit+=(-.05f-C.pit)*mn(1,dt*3);}
  float sp=b->on?b->speed/b->vs:0,k=mn(1,dt*5),Z=b->s;C.vf+=(mn(C.grow?C.m.K*TS*.5f/330:9,Z>1?1+.32f*mln(Z):Z<1?1+.16f*mln(Z):1)-C.vf)*mn(1,dt*2);
  // the ground shakes when something huge rolls by
  for(int q=0;q<C.m.nb;q++){const Ball*o=C.m.b+C.m.bg[q];if(o->s<8*Z||o->s<5||!o->ground)continue;float d=len(rel(o->p))-o->s*BR,far=50+o->s*2;if(d<far)C.shake=mx(C.shake,mn(.85f,(1-d/far)*o->speed/o->vs*.02f));}C.D+=(7+sp*.045f+(b->boosting?1.1f:0)-C.D)*k;C.fov+=(62+.5f*mn(sp,50)+(b->boosting?7:0)-C.fov)*k;if(!b->on&&C.scr!=S_MENU){C.D+=(16-C.D)*mn(1,dt*2);p.y=mx(p.y,-30);}
  float pi=cl(.22f-C.pit,-.1f,1.3f),D=(C.scr==S_MENU?15:C.D)*eye_(Z),hd=D*mcos(pi)*1.02f;V3 c=V(p.x+msin(C.yaw)*hd,p.y+1.7f*eye_(Z)+msin(pi)*D*.85f,p.z+mcos(C.yaw)*hd);C.shake=mn(1.3f,mx(0,C.shake-dt*1.9f));float s=C.shake*C.shake*.5f;c=add(c,V(msin(C.t*71)*s*mn(Z*1.5f,4),msin(C.t*83+1)*s*mn(Z*1.5f,4),msin(C.t*97+2)*s*mn(Z*1.5f,4)));if(pitAt(c.x,c.z,-.4f)<0){float g=hfast(c.x,c.z)+.7f*Z;if(c.y<g&&(p.y>-3||pitAt(p.x,p.z,0)<0))c.y=g;}C.cam=wrap(c);}
EX("file_buf") void*file_buf(void){return file;}
EX("init") int init(int n,int touch){if(!world_init(file,n))return 0;C.touch=touch;C.st=-1;C.sound=h_load(1)==1;C.wide=h_load(2)==1;C.grow=h_load(3)!=1;C.vf=1;int k=h_load(0);C.fps=k>=8&&k<=NP?k:C.grow?2048:32;C.fov=70;C.D=12;C.t=1;for(int i=0;i<8;i++)C.tc[i].id=-1;d_init();if(C.scr==S_MENU){g_start(C.grow?256:32);C.m.b[0].bot=1;}return 1;}
EX("gl_init") void gl_init(void){d_init();}
EX("frame") void frame(float dt,float w,float h,float dpr){C.w=w;C.h=h;C.dpr=dpr;dt=cl(dt,0,.1f);C.t+=dt;C.slow+=(dt-C.slow)*.05f;
  if(C.scr!=S_PAUSE){C.acc+=dt;int n=0;while(C.acc>=DT&&n<4){C.acc-=DT;step();n++;}if(C.acc>DT)C.acc=0;C.al=C.acc/DT;for(int i=0;i<1024;i++){Puff*q=C.pf+i;if(q->t<q->l){q->t+=dt;q->v.y-=q->g*dt;q->p=wrap(add(q->p,mul(q->v,dt)));}}for(int i=0;i<24;i++)C.nm[i].t+=dt;}
  if(C.scr==S_MENU&&C.m.phase){g_start(C.grow?256:32);C.m.b[0].bot=1;}if(C.scr==S_PLAY&&C.m.phase&&C.t-C.endT>2.5f&&C.endT>0)g_screen(S_END);
  {Ball*b=C.m.b+C.view;static int was;int ce=b->cell;if(ce&&ce!=was){C.fade=C.t>1.5f;C.dr=.4f;C.yaw=C.m.d.c[ce-1].yaw;}was=ce;if(C.in&&!ce&&(b->on||!b->wet)){C.in=0;C.fade=1;}C.fade=mx(0,C.fade-dt*1.6f);if(ce&&b->bot)C.yaw=ang(C.yaw+ang(C.m.d.c[ce-1].yaw-C.yaw)*mn(1,dt*1.2f));}
  C.yaw+=C.orb;if(C.in||C.m.b[C.view].cell){w_frame(dt);C.shake=mx(0,C.shake-dt*1.9f);}else{cam(dt);d_frame();}C.yaw-=C.orb;if(!C.bare)ui_frame();}
// for pictures: look from the side, and leave the letters out
EX("orbit") void orbit(float a,int bare){C.orb=a;C.bare=bare;}
EX("key") void key(int c,int d){u32 b=c=='W'?KW:c=='S'?KS:c=='A'?KA:c=='D'?KD:c==32?KSP:c==1?KSH:0;if(d)C.held|=b;else C.held&=~b;if(c==9&&!d)C.showmap=0;if(C.scr==S_PLAY){if(b){if(d)C.keys|=b;else C.keys&=~b;}if(d&&c=='P')g_screen(S_PAUSE);if(c==9)C.showmap=d;}else if(d&&(c==13||c==32||(c=='P'&&C.scr==S_PAUSE)))g_screen(C.scr==S_END?(C.scr=S_MENU,S_PLAY):S_PLAY);if(d&&c=='M'){C.sound=!C.sound;h_save(1,C.sound);}}
EX("notouch") void notouch(void){if(C.touch){C.touch=0;C.st=-1;}}
EX("mouse") void mouse(float dx,float dy){if(C.scr!=S_PLAY||C.m.b[C.view].bot||(!C.locked&&!C.touch))return;C.yaw=ang(C.yaw-dx*.0021f);C.pit=cl(C.pit-dy*.0021f,-1.25f,1.35f);}
EX("point") void point(float x,float y){C.cx=x;C.cy=y;}
EX("btn") void btn(int b,int d,float x,float y){C.cx=x;C.cy=y;if(C.scr!=S_PLAY){if(d&&!b&&(C.scr!=S_END||C.t-C.endT>.7f))ui_click(x,y);return;}if(!C.locked&&!C.touch){if(d)h_lock(1);return;}u32 k=b==2?KR:b==0?KL:0;if(d){C.keys|=k;if(C.view!=C.me&&b==0){for(int q=0,v=C.view;q<C.np;q++){v=(v+1)%C.np;if(!C.m.b[v].out){C.view=v;break;}}}}else C.keys&=~k;}
EX("locked") void locked(int on){if(C.locked&&!on&&C.scr==S_PLAY)C.scr=S_PAUSE;C.locked=on;C.keys=0;}
EX("blur") void blur(void){C.keys=C.held=0;if(C.scr==S_PLAY&&C.m.phase==0)g_screen(S_PAUSE);}
EX("touch") void touch(int id,int ph,float x,float y){C.touch=1;C.cx=x;C.cy=y;if(C.scr!=S_PLAY){if(ph==0&&(C.scr!=S_END||C.t-C.endT>.7f))ui_click(x,y);return;}int s=-1;for(int i=0;i<8;i++)if(C.tc[i].id==id)s=i;
  if(ph==0){if(s<0)for(int i=0;i<8;i++)if(C.tc[i].id<0){s=i;break;}if(s<0)return;int b=ui_touch(id,0,x,y);C.tc[s].id=id;C.tc[s].x=x;C.tc[s].y=y;C.tc[s].b=b;if(b==-2&&C.m.b[C.me].out){btn(0,1,x,y);btn(0,0,x,y);return;}if(b==-2){if(x<C.w*.42f&&C.st<0){C.st=s;C.ox=x;C.oy=y;C.sx=C.sy=0;}else C.tc[s].b=-1;}else if(b==1)C.keys|=KL;else if(b==2)C.keys|=KR;else if(b==3)C.keys|=KSH;else if(b==4)C.keys|=KSP;else if(b==5)g_screen(S_PAUSE);return;}
  if(s<0)return;if(ph==1){if(C.st==s){float r=52*C.s,a=(x-C.ox)/r,b=(C.oy-y)/r,l=mx(1,sq(a*a+b*b));C.sx=a/l;C.sy=b/l;}else{mouse((x-C.tc[s].x)*2.6f/C.dpr,(y-C.tc[s].y)*2.6f/C.dpr);C.tc[s].x=x;C.tc[s].y=y;}return;}
  int b=C.tc[s].b;C.tc[s].id=-1;if(C.st==s){C.st=-1;C.sx=C.sy=0;}if(b==1)C.keys&=~KL;if(b==2)C.keys&=~KR;if(b==3)C.keys&=~KSH;if(b==4)C.keys&=~KSP;}
EX("stat") int stat(int k){return k==0?C.draws:k==1?C.tris:k==2?C.quads:k==3?C.scr:k==4?(int)C.m.n:k==5?C.m.alive:k==6?C.view:k==7?(int)(C.m.b[C.me].speed*10):k==8?C.m.b[C.me].pw:k==9?C.m.b[C.me].r.k:k==10?(int)(C.yaw*1000):k==11?C.keys:k==12?C.aimK:k==13?(int)C.m.b[C.me].cell:k==14?C.m.d.n:k==17?(int)C.m.b[C.me].mass:k==16?(int)(10*len(wv(C.m.b[C.me].p,C.m.b[C.me].hp))):k==15&&C.m.b[C.me].cell?(int)(C.m.d.c[C.m.b[C.me].cell-1].m*100):0;}
EX("land") void land(int i){m_land(&C.m,i);}
EX("size") void size(int i,int st,int mass){m_land(&C.m,i);m_size(&C.m,i,st,mass);}
EX("at") void at(int i,float x,float z){V3 p=C.m.b[C.me].p;C.m.b[i].p=wrap(V(p.x+x,mx(hfast(p.x+x,p.z+z),0)+C.m.b[i].s*BR+1,p.z+z));C.m.b[i].v=V(0,0,0);}
EX("start") void start(int n,int wide,int grow){C.wide=wide;C.grow=grow;C.fps=n;C.scr=S_MENU;g_screen(S_PLAY);}
EX("bench") void bench(int n){for(int i=0;i<n;i++)m_step(&C.m);}
EX("auto_") void auto_(int on,int sec){C.m.b[C.me].bot=on;for(int i=0;i<sec*60;i++){m_step(&C.m);}C.seen=C.m.nev;snap();snap();}
