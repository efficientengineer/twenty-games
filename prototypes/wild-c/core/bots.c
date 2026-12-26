// Bots: they fill in the same In as a person, nothing else. They think 6 times a second, spread over the steps
#include "sim.h"
static int clear_(const Ball*b,float y,float far){far=mx(1,far*mn(1,b->ls)+mx(0,(b->s-1)*4));for(float r=3;r<far;r+=2.5f)if(pitB(b,b->p.x-msin(y)*r,b->p.z-mcos(y)*r,2)>=0)return 0;return 1;}
static float yawTo(V3 d){return matan2(-d.x,-d.z);}
// with sizes: someone about as big, sometimes someone far bigger
static void pickG(Match*m,int i){Ball*b=m->b+i;static TLS_ i16 L[2048];float R=48*b->ls,B=1e9f;int T=-1,brave=(i+(int)(m->t*.05f))%4==0,n=near_(m,b->p.x,b->p.z,R,L,2048);for(int k=0;k<n;k++){int j=L[k];Ball*o=m->b+j;if(j==i||!o->on||m->t<o->safeT||o->p.y<-4)continue;float r=o->s/b->s,D=dxz(o->p.x,o->p.z,b->p.x,b->p.z)-o->s*BR;if(D>R||(r>2&&!brave)||(r<.4f&&b->st>1&&(j+i)%3))continue;D=mx(D,1)*(1.3f-mn(o->pct,150)*.004f)*(b->b.tgt==j?.75f:1)*(r>2?.7f:r<.4f?2:1);if(D<B){B=D;T=j;}}b->b.tgt=T;}
// the nearest scrap that is worth it
static int scrap(Match*m,int i,V3*P){Ball*b=m->b+i;int G=m->gn,r=b->st>2?22:b->st>1?7:b->st?3:1,X=(int)((b->p.x+HALF)*.1f)+G,Z=(int)((b->p.z+HALF)*.1f)+G,f=0;float B=1e9f,yv=yawTo(b->v);for(int a=-r;a<=r;a++)for(int c=-r;c<=r;c++)for(int k=m->og[(X+a)%G*G+(Z+c)%G];k>=0;k=m->onx[k]){Orb*o=m->orb+k;if(!eats(b,o->v)||(o->c==i&&m->t<o->t-33))continue;V3 d=wv(V(o->x,o->y,o->z),b->p);float D=(sq(d.x*d.x+d.z*d.z)+4)*(1+.5f*fab(ang(yawTo(d)-yv)))/sq(o->v);if(D<B){B=D;f=1;*P=V(o->x,b->p.y,o->z);}}return f;}
static void pick(Match*m,int i){if(m->grow){pickG(m,i);return;}Ball*b=m->b+i;float B=1e9f;int T=-1;for(int R=20;T<0&&R<200;R=R<40?40:R<80?80:200)FORNEAR(m,b->p.x,b->p.z,mn(R,140),j){Ball*o=m->b+j;if(j==i||!o->on||m->t<o->safeT||o->p.y<-4)continue;float D=dxz(o->p.x,o->p.z,b->p.x,b->p.z);if(D>R)continue;D=D*(1.3f-mn(o->pct,150)*.004f)*(b->b.tgt==j?.75f:1);if(D<B){B=D;T=j;}}b->b.tgt=T;}
void bot_think(Match*m,int i){Ball*b=m->b+i;Bot*a=&b->b;int k=a->k,due=(m->n+i)%10==0;V3 p=b->p;
  // holding a punch: aim every step, let go when it is charged and they are in reach
  if(b->pw==1){Ball*o=a->ptgt>=0?m->b+a->ptgt:0;V3 d;if(a->up)d=a->up==2?V(a->dir.x,.12f,a->dir.z):V(a->dir.x*.6f,1.2f,a->dir.z*.6f);else if(!o||!o->on||b->ph>2.5f){b->pw=0;a->k&=~K_PUNCH;goto drive;}else{d=wv(o->p,p);float l=len(d);d=add(d,mul(o->v,l/55));if(b->pc>=a->pc&&l<56)k&=~K_PUNCH;}a->ay=yawTo(d);a->ap=masin(norm(d).y);a->k=k;}
  drive:if(!due&&b->pw!=1)goto put;
  if(due){if(((m->n+i)%30==0&&m->t>a->turnT+2)||a->tgt<0||!m->b[a->tgt].on)pick(m,i);Ball*o=a->tgt>=0?m->b+a->tgt:0;float s=b->speed,yv=s>4?yawTo(b->v):b->yaw,D=o?mx(1,len(wv(o->p,p))-(o->s+b->s-2*mn(1,b->s))*BR)/b->ls:99;V3 E=p;int fd=m->grow&&(D>26||i%3==0)&&!b->pw&&scrap(m,i,&E);if(fd){Ball*q=o;o=0;(void)q;}k&=K_PUNCH|K_HOOK;
    if(!b->ground&&pitB(b,p.x,p.z,0)>=0&&b->v.y<1&&b->air>.15f){ // falling: punch up, or hook the rim
      float B=60;V3 e=p;for(int n=0;n<16;n++)for(float r=3;r<B;r+=3){float x=p.x+msin(n*.3927f)*r,z=p.z+mcos(n*.3927f)*r;if(pitAt(x,z,1)<0){B=r;e=V(x,hfast(x,z),z);}}
      if(B<60){V3 d=wv(e,p);a->dir=norm(V(d.x,0,d.z));a->ay=yawTo(d);a->ap=.3f;k|=K_F|K_BOOST;if(!b->pw&&p.y<e.y-3&&m->t>=mx(a->fiT,mx(b->puT,b->stunT))){k|=K_PUNCH;a->up=1;a->pc=.35f+rnd(m)*.6f;a->sideT=m->t+a->pc;}if(!b->r.k&&p.y<e.y+5&&m->t>=mx(b->grT,b->stunT)&&rnd(m)<.12f){hookAt(m,i,-1,wrap(V(e.x+a->dir.x*3,e.y+.3f,e.z+a->dir.z*3)));k|=K_HOOK;a->hkE=m->t+1.5f;}}
      a->k=k;goto put;}
    if(o||fd){V3 g=fd?wv(E,p):add(wv(o->p,p),mul(o->v,mn(.9f,D/mx(18,s+8))));int big=!fd&&m->grow&&o->st&&o->s>1.3f*b->s,bh=big&&behind(b,o);if(big){/* round it, to its back */float y=o->yaw,R=BR*o->s,x=msin(y),z=mcos(y),q=wv(p,o->p).x*z-wv(p,o->p).z*x>0?1:-1;g=add(g,bh?V(x*R,0,z*R):V((z*q*1.5f+x*.4f)*R,0,(-x*q*1.5f+z*.4f)*R));}
      // from the side away from the nearest pit, so the hit sends them in
      if(!fd&&!big&&D>14){int h=pitAt(o->p.x,o->p.z,30);if(h<0)h=pitAt(o->p.x,o->p.z,20);if(h>=0){V3 q=norm(twv(o->p,V(W_.pit[h].x,o->p.y,W_.pit[h].z)));g=add(g,mul(q,mn(13,D*.4f)));}}
      float want=yawTo(g),far=3+s*.55f,best=want,c=1e9f;for(int n=-6;n<=6;n++){float y=want+n*.5f,e=fab(ang(y-want))+.3f*fab(ang(y-yv));if(e<c&&clear_(b,y,far))c=e,best=y;}
      if(c>1e8f||!clear_(b,yv,far)&&s>9){k|=K_BRAKE;if(c<1e8f)k|=K_F;}else{k|=K_F;if(D>16||b->boost>.5f)if(fab(ang(best-yv))<.5f)k|=K_BOOST;}
      a->ay=best;a->ap=0;
      if(fd){if(fab(ang(best-yv))>1&&s>12*b->vs)k|=K_BRAKE;}
      else if(!b->pw&&m->t>=mx(a->fiT,mx(b->puT,b->stunT))&&b->ground){V3 d=wv(o->p,p);a->fiT=m->t+.25f;if(big){if(bh&&D<14){k|=K_PUNCH;a->up=0;a->ptgt=a->tgt;a->pc=.6f;a->fiT=m->t+4+rnd(m)*3;a->ay=yawTo(d);}}else if(D>7&&D<62&&fab(ang(yawTo(d)-yv))<1.2f&&seen(m,add(p,V(0,1.1f,0)),o->p)){k|=K_PUNCH;a->up=0;a->ptgt=a->tgt;a->pc=.5f+rnd(m)*.5f;a->fiT=m->t+5+rnd(m)*3;a->ay=want;}}
      // now and then it hooks somebody
      else if(!b->pw&&!b->r.k&&m->t>a->hkT&&D>9&&D<38&&m->t>=mx(b->grT,b->stunT)){V3 d=wv(o->p,p);a->hkT=m->t+5+rnd(m)*7;if(rnd(m)<.6f&&seen(m,add(p,V(0,1.1f,0)),o->p)){hookAt(m,i,a->tgt,o->p);k|=K_HOOK;a->hkE=m->t+1.7f;a->ay=yawTo(d);}}}
    else k|=K_F;
    // on the way: a hook on a tree or a ring ahead, a punch along the open road
    if(!b->pw&&!b->r.k&&b->s<2&&!fd&&D>22&&b->ground&&s>6&&m->t>a->sideT&&m->t>=mx(b->grT,b->stunT)){a->sideT=m->t+.8f+rnd(m)*2.2f;float B=1e9f,yg=a->ay;V3 P=p;for(int n=0;n<W_.nst+W_.nring;n++){V3 q;if(n<W_.nst){const Still*S=W_.st+n;if(S->t!=0)continue;q=V(S->x,S->y+2.5f,S->z);}else q=W_.ring[n-W_.nst];V3 d=twv(q,p);float l=len(d);if(l<16||l>75||l>B||fab(ang(yawTo(d)-yg))>.45f)continue;q=wrap(add(p,d));if(n<W_.nst&&gone_(m,q.x,q.z,n))continue;B=l;P=q;}
      if(B<1e8f&&seen(m,add(p,V(0,1.1f,0)),P)){hookAt(m,i,-1,P);k|=K_HOOK;a->hkE=m->t+1.5f;}
      else if(D>62&&m->t>=mx(a->fiT,b->puT)&&clear_(b,yv,30)&&fab(ang(yg-yv))<.3f){k|=K_PUNCH;a->up=2;a->dir=norm(b->v);a->pc=.3f+rnd(m)*.3f;a->sideT=m->t+a->pc;a->fiT=m->t+5+rnd(m)*3;}}
    // hooked: some punch back
    if(!b->pw&&m->t>a->esN&&m->t>=mx(b->puT,b->stunT)){int h=hooker(m,i);if(h>=0&&m->b[h].r.t>.3f){a->esN=m->t+2;if(rnd(m)<.6f){a->esN=m->t+4+rnd(m)*3;k|=K_PUNCH;a->ptgt=h;a->pc=.1f;a->up=0;}}}
    // side by side at the same speed nobody gets hurt: turn off and look for someone else
    if(o&&D<7&&len(sub(b->v,o->v))<5)a->queue++;else if(a->queue)a->queue--;if(a->queue>6&&!b->pw){a->queue=0;a->sideT=a->turnT=m->t+1.1f;a->side=rnd(m)<.5f;a->tgt=-1;for(int n=0;n<8&&a->tgt<0;n++){int j=rnd(m)*m->np;if(j!=i&&m->b[j].on&&dxz(m->b[j].p.x,m->b[j].p.z,p.x,p.z)<120)a->tgt=j;}}
    if(m->t<a->turnT){float y=yv+(a->side?1.3f:-1.3f);if(clear_(b,y,8+s*.6f))a->ay=y;k=(k&~K_BRAKE)|K_F;}
    a->stuck=s<1.5f&&b->ground?a->stuck+1:0;if(a->stuck>8){a->stuck=0;a->rev=m->t+1.2f;a->side=rnd(m)<.5f;}if(m->t<a->rev)k=(k&~(K_F|K_BOOST))|K_B|(a->side?K_L:K_R);
    a->k=k;}
  put:if(a->up&&b->pw==1&&m->t>a->sideT)a->k&=~K_PUNCH;if(!b->pw&&a->k&K_PUNCH&&b->latJ==2)a->k&=~K_PUNCH;if(a->k&K_HOOK&&(m->t>a->hkE||!b->r.k||(b->r.k==ROPE_WORLD&&b->ground&&dxz(b->r.p.x,b->r.p.z,p.x,p.z)<5+b->speed*.12f)))a->k&=~K_HOOK;if(b->pw==2)a->k&=~K_PUNCH;
  b->in.k=a->k;b->in.yaw=(int)(ang(a->ay)*(65536/(2*PI)))&65535;b->in.pit=cl(a->ap,-1.4f,1.4f)*(65536/PI);}
