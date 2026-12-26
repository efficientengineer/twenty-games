// The drop: water with a world of its own. Flat, loops every DS. A cell stops when it stops swimming, eats with its front, and climbs out onto the land when it has eaten enough
#include "sim.h"
static float w_(float x){return x-DS*__builtin_floorf(x/DS+.5f);}
static int gc(float x,float z){return(int)((w_(x)+DS*.5f)*(DG/DS))%DG*DG+(int)((w_(z)+DS*.5f)*(DG/DS))%DG;}
static void dev(Drop*D,int k,int a,int b,float x,float z,float v){D->e[D->ne++%64]=(DEv){x,z,v,a,b,k};}
static void bit_(Match*m,int k,float x,float z,float v,int c){m->d.b[k]=(Bit){w_(x),(rnd(m)-.5f)*.5f,w_(z),v,c};}
static void fresh_(Match*m,int k){bit_(m,k,rnd(m)*DS,rnd(m)*DS,k%12==0?.4f:.09f,-1);}
static void bits(Drop*D){__builtin_memset(D->bg,255,sizeof D->bg);for(int k=0;k<NBIT;k++){int g=gc(D->b[k].x,D->b[k].z);D->bn[k]=D->bg[g];D->bg[g]=k;}}
static void fish(Match*m,Fish*f){f->x=(rnd(m)-.5f)*DS;f->z=(rnd(m)-.5f)*DS;f->yaw=rnd(m)*6.28f;f->v=0;f->sd=rnd(m);}
void d_init_(Match*m){for(int k=0;k<NFISH;k++)fish(m,m->d.f+k);for(int k=0;k<NBIT;k++)fresh_(m,k);bits(&m->d);}
static float rad(float m){return .36f*mpow(m,.58f);}
// where on land this water lies: the pond nearest to where you fell
void d_home(Match*m,Ball*b,V3 p){float B=1e9f;for(int k=0;k<W_.npond;k++)for(int a=0;a<m->K;a++)for(int c=0;c<m->K;c++){V3 q=V(W_.pond[k].x+a*TS,W_.pond[k].y,W_.pond[k].z+c*TS);q=wrap(q);float d=dxz(q.x,q.z,p.x,p.z);if(d<B){B=d;b->hp=q;}}}
int d_join(Match*m,int i,float mass){Drop*D=&m->d;int s=-1;for(int k=0;k<NC&&s<0;k++){int q=(D->last+k)%NC;if(!D->c[q].on)s=q;}if(s<0)return 0;D->last=s+1;Cell*c=D->c+s;float x=0,z=0;
  for(int k=0;k<12;k++){x=(rnd(m)-.5f)*DS;z=(rnd(m)-.5f)*DS;int ok=1;for(int q=0;q<NC&&ok;q++)if(D->c[q].on&&D->c[q].m>2.5f*mass){float X=w_(D->c[q].x-x),Z=w_(D->c[q].z-z);ok=X*X+Z*Z>130;}if(ok)break;}
  zero(c,sizeof*c);c->on=1;c->x=c->px=x;c->z=c->pz=z;c->m=mass;c->r=rad(mass);c->yaw=rnd(m)*6.28f;c->who=i;c->tg=c->tb=-1;c->boost=1;c->safeT=m->t+3;c->kind=i%3;c->sd=rnd(m);Ball*b=m->b+i;b->cell=s+1;b->on=0;b->wet=0;b->in.yaw=(int)(c->yaw*(65536/(2*PI)))&65535;D->n++;return 1;}
void d_leave(Match*m,int i){Ball*b=m->b+i;if(!b->cell)return;m->d.c[b->cell-1].on=0;b->cell=0;b->wet=0;m->d.n--;}
static void eaten(Match*m,int k,int by){Drop*D=&m->d;Cell*c=D->c+k;Ball*b=m->b+c->who;dev(D,DE_DIE,k,by,c->x,c->z,c->r);for(int q=0;q<9;q++)bit_(m,(int)(rnd(m)*NBIT),c->x+(rnd(m)-.5f)*2*c->r,c->z+(rnd(m)-.5f)*2*c->r,c->m*.05f+.05f,c->who);int w=c->who;if(by>=0)m->b[D->c[by].who].kos++;d_leave(m,w);b->wet=1;b->backT=m->t+1.6f;}
static void think(Match*m,int k){Drop*D=&m->d;Cell*c=D->c+k;Ball*b=m->b+c->who;float fx=0,fz=0,B=1e9f,X=0,Z=0;int prey=0,run=0,G=(int)((c->x+DS*.5f)*(DG/DS))+DG,H=(int)((c->z+DS*.5f)*(DG/DS))+DG;
  for(int a=-2;a<=2;a++)for(int e=-2;e<=2;e++){int g=(G+a)%DG*DG+(H+e)%DG;for(int q=D->g[g];q>=0;q=D->nx[q]){if(q==k)continue;Cell*o=D->c+q;float x=w_(o->x-c->x),z=w_(o->z-c->z),d=sq(x*x+z*z)+.01f;if(m->t<o->safeT)continue;float bk=(x*msin(o->yaw)+z*mcos(o->yaw))/d;if(o->r>.8f*c->r&&bk<-.6f&&d<4.5f+o->r&&(k+(int)(m->t*.3f))%3){if(d-o->r-c->r<B){B=mx(.1f,d-o->r-c->r);X=x+msin(o->yaw)*o->r;Z=z+mcos(o->yaw)*o->r;prey=2;}}else if(o->r>1.25f*c->r&&d<3+2*o->r){fx-=x/d/d;fz-=z/d/d;run=1;}else if(d<7&&(o->r<.62f*c->r||(k+(int)(m->t*.2f))%5==0)&&d<B){B=d;X=x;Z=z;prey=1;}}
    if(!prey)for(int q=D->bg[g];q>=0;q=D->bn[q]){float x=w_(D->b[q].x-c->x),z=w_(D->b[q].z-c->z),d=x*x+z*z;d=(d+.3f)/D->b[q].v;if(d<B){B=d;X=x;Z=z;}}}
  int kk=K_F;if(run&&prey<2){X=fx;Z=fz;kk|=K_BOOST;}else if(B>1e8f){X=-msin(c->yaw+.3f);Z=-mcos(c->yaw+.3f);}else if(prey){if(prey>1)kk|=K_BOOST;if(B<2.2f+(prey<2?c->r:0)&&c->cd<=0&&rnd(m)<.3f)kk|=K_PUNCH;}
  b->in.yaw=(int)(matan2(-X,-Z)*(65536/(2*PI)))&65535;b->in.k=kk;}
// small ones nobody plays: they flee, and anyone may eat them
static void fishes(Match*m){Drop*D=&m->d;for(int k=0;k<NFISH;k++){Fish*f=D->f+k;if((m->n+k)%6==0){int G=(int)((f->x+DS*.5f)*(DG/DS))+DG,H=(int)((f->z+DS*.5f)*(DG/DS))+DG;float B=3.2f,X=0,Z=0;int r=0;for(int a=-1;a<2;a++)for(int e=-1;e<2;e++)for(int q=D->g[(G+a)%DG*DG+(H+e)%DG];q>=0;q=D->nx[q]){Cell*c=D->c+q;float x=w_(f->x-c->x),z=w_(f->z-c->z),d=sq(x*x+z*z)-c->r;if(d<B)B=d,X=x,Z=z,r=1;}
    float w=r?matan2(-X,-Z)+.6f*msin(m->t*3+k):f->yaw+(rnd(m)-.5f)*1.4f;f->yaw=ang(f->yaw+cl(ang(w-f->yaw),-.7f,.7f));f->v+=((r?3.4f:.9f)-f->v)*.4f;f->run=r;}
  f->x=w_(f->x-msin(f->yaw)*f->v*DT);f->z=w_(f->z-mcos(f->yaw)*f->v*DT);f->ph+=(1+f->v)*DT;f->ph-=ifl(f->ph);if(!f->run)continue;int G=(int)((f->x+DS*.5f)*(DG/DS))+DG,H=(int)((f->z+DS*.5f)*(DG/DS))+DG;
  for(int a=-1,go=1;a<2&&go;a++)for(int e=-1;e<2&&go;e++)for(int q=D->g[(G+a)%DG*DG+(H+e)%DG];q>=0;q=D->nx[q]){Cell*c=D->c+q;if(!c->on)continue;float x=w_(f->x-c->x),z=w_(f->z-c->z),R=c->r+.2f;if(x*x+z*z<R*R&&-x*msin(c->yaw)-z*mcos(c->yaw)>0){c->m+=.55f;c->gulp=1;dev(D,DE_EAT,q,0,f->x,f->z,.55f);fish(m,f);go=0;break;}}}}
void d_step(Match*m){Drop*D=&m->d;__builtin_memset(D->g,255,sizeof D->g);for(int k=0;k<NC;k++)if(D->c[k].on){int g=gc(D->c[k].x,D->c[k].z);D->nx[k]=D->g[g];D->g[g]=k;}
  fishes(m);if(m->n%3==0)bits(D);
  for(int k=0;k<NC;k++){Cell*c=D->c+k;if(!c->on)continue;Ball*b=m->b+c->who;if(b->bot&&(m->n+k)%8==0)think(m,k);int kk=b->in.k;float r=c->r,want=b->in.yaw*(2*PI/65536);c->px=c->x;c->pz=c->z;c->yaw0=c->yaw;c->yaw=ang(c->yaw+cl(ang(want-c->yaw)*12,-1,1)*9/(.6f+1.4f*r)*DT);
    float fx=-msin(c->yaw),fz=-mcos(c->yaw),x=0,z=0;if(kk&K_F)x+=fx,z+=fz;if(kk&K_B)x-=fx*.6f,z-=fz*.6f;if(kk&K_R)x-=fz,z+=fx;if(kk&K_L)x+=fz,z-=fx;float l=sq(x*x+z*z);if(l>1)x/=l,z/=l;
    int bo=kk&K_BOOST&&c->boost>.02f&&l>.1f;c->boost=cl(c->boost+(bo?-DT/2:DT/5),0,1);float sp=(5.4f-1.3f*r)*(bo?1.6f:1);
    // no coasting: water is thick at this size
    float a=mn(1,(kk&K_BRAKE?20:9)*DT);if(c->lt>0){c->lt-=DT;}else{c->vx+=(x*sp-c->vx)*a;c->vz+=(z*sp-c->vz)*a;}
    c->cd=mx(0,c->cd-DT);c->hurt=mx(0,c->hurt-DT*3);if(kk&K_PUNCH&&c->cd<=0){c->pw=mn(1,c->pw+DT*1.8f);c->safeT=mn(c->safeT,m->t);}else if(c->pw>0){float v=8+9*c->pw;c->vx=fx*v;c->vz=fz*v;c->lt=.16f+.1f*c->pw;c->cd=.8f+.5f*c->pw;c->hit=0;c->pw=0;dev(D,DE_LUNGE,k,-1,c->x,c->z,r);}
    // the tongue: what is smaller comes, to what is bigger you go
    if(kk&K_HOOK&&c->tc<=0){float R=5+4*r;if(c->tg<0&&c->tb<0){float W=.4f;int g=-1,t=-1,GX=(int)((c->x+DS*.5f)*(DG/DS))+DG,GZ=(int)((c->z+DS*.5f)*(DG/DS))+DG;for(int A=-4;A<=4;A++)for(int E=-4;E<=4;E++){int h=(GX+A)%DG*DG+(GZ+E)%DG;for(int q=D->g[h];q>=0;q=D->nx[q])if(q!=k){float X=w_(D->c[q].x-c->x),Z=w_(D->c[q].z-c->z),d=sq(X*X+Z*Z),e=fab(ang(matan2(-X,-Z)-want));if(d<R+D->c[q].r&&e<W+.1f&&e-.12f<W){W=e-.12f;g=q;t=-1;}}for(int q=D->bg[h];q>=0;q=D->bn[q]){float X=w_(D->b[q].x-c->x),Z=w_(D->b[q].z-c->z),d=sq(X*X+Z*Z),e=fab(ang(matan2(-X,-Z)-want));if(d<R&&e<W){W=e;t=q;g=-1;}}}c->tg=g;c->tb=t;c->tt=0;if(g>=0){c->tw=D->c[g].who;c->safeT=mn(c->safeT,m->t);}if(g>=0||t>=0)dev(D,DE_TONG,k,g,c->x,c->z,r);}
      if(c->tg>=0){Cell*o=D->c+c->tg;float X=w_(o->x-c->x),Z=w_(o->z-c->z),d=sq(X*X+Z*Z)+.01f;c->tt+=DT;if(!o->on||o->who!=c->tw||d>R*1.6f||c->tt>1.6f){c->tg=-1;c->tc=1;}else if(d>r+o->r*.6f){if(o->r<1.15f*r){o->vx-=X/d*55*DT;o->vz-=Z/d*55*DT;}else{c->vx+=X/d*70*DT;c->vz+=Z/d*70*DT;}}}
      else if(c->tb>=0){Bit*o=D->b+c->tb;float X=w_(o->x-c->x),Z=w_(o->z-c->z),d=sq(X*X+Z*Z)+.01f;o->x=w_(o->x-X/d*15*DT);o->z=w_(o->z-Z/d*15*DT);if(d<r+.3f||d>R*1.5f)c->tb=-1;}}
    else{if(c->tg>=0)c->tc=.6f;c->tg=c->tb=-1;c->tc=mx(0,c->tc-DT);}
    c->x=w_(c->x+c->vx*DT);c->z=w_(c->z+c->vz*DT);float v=sq(c->vx*c->vx+c->vz*c->vz);c->ph+=DT*(1.2f+v*.55f)/(.5f+r);c->ph-=ifl(c->ph);
    // eating: only the front does it
    int G=(int)((c->x+DS*.5f)*(DG/DS))+DG,H=(int)((c->z+DS*.5f)*(DG/DS))+DG,ex=0;
    for(int A=-1;A<=1;A++)for(int E=-1;E<=1;E++){int g=(G+A)%DG*DG+(H+E)%DG;for(int q=D->bg[g];q>=0;q=D->bn[q]){Bit*o=D->b+q;float X=w_(o->x-c->x),Z=w_(o->z-c->z),d=X*X+Z*Z;if(d<(r+.22f)*(r+.22f)&&X*fx+Z*fz>-.3f*r){c->m+=o->v;c->gulp=1;dev(D,DE_EAT,k,o->c,o->x,o->z,o->v);fresh_(m,q);}}
      for(int q=D->g[g];q>=0&&!ex;q=D->nx[q]){Cell*o=D->c+q;if(q==k||!o->on)continue;float X=w_(o->x-c->x),Z=w_(o->z-c->z),d=sq(X*X+Z*Z)+.001f;if(d>r+o->r)continue;float f=(X*fx+Z*fz)/d;int ok=m->t>c->safeT&&m->t>o->safeT;
        if(ok&&f>.5f&&o->r<.62f*r&&d<r+.4f*o->r){c->m+=o->m*.6f;c->gulp=1;eaten(m,q,k);continue;}
        /* a lunge from behind: size does not count */if(ok&&f>.4f&&c->lt>0&&o->r>.62f*r&&(X*msin(o->yaw)+Z*mcos(o->yaw))/d<-.5f){c->m+=mn(o->m*.5f,3+c->m);c->gulp=1;c->hit=1;eaten(m,q,k);continue;}
        if(ok&&f>.4f&&c->lt>0&&!c->hit){float w=mn(o->m,o->m*.28f+.35f*c->m*.3f);c->hit=1;o->m-=w;o->r=rad(mx(.3f,o->m));o->hurt=1;o->vx+=fx*7;o->vz+=fz*7;o->tg=-1;for(int n=0;n<3;n++)bit_(m,(int)(rnd(m)*NBIT),c->x+X*.8f+(rnd(m)-.5f)*r,c->z+Z*.8f+(rnd(m)-.5f)*r,w*.28f,o->who);dev(D,DE_BITE,k,q,o->x,o->z,w);c->vx*=.2f;c->vz*=.2f;if(o->m<.7f){eaten(m,q,k);continue;}}
        float s=(r+o->r-d)*.25f,wa=o->r/(r+o->r);c->x=w_(c->x-X/d*s*wa);c->z=w_(c->z-Z/d*s*wa);o->x=w_(o->x+X/d*s*(1-wa));o->z=w_(o->z+Z/d*s*(1-wa));}}
    c->gulp=mx(0,c->gulp-DT*4);c->r+=(rad(c->m)-c->r)*mn(1,DT*6);
    if(c->m>=OUTM){int i=c->who;dev(D,DE_OUT,k,i,c->x,c->z,r);d_leave(m,i);b->wet=2;b->backT=m->t;}}}
