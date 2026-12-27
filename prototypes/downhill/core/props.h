// ---- the shapes, made once at the start in a scratch area
static int sN,iN;
static void v3p(F a,F b,F c){SC_[sN++]=a;SC_[sN++]=b;SC_[sN++]=c;}
static void nrm3(F*v){norm(v);}static void crs(const F*a,const F*b,F*o){F x=a[1]*b[2]-a[2]*b[1],y=a[2]*b[0]-a[0]*b[2],z=a[0]*b[1]-a[1]*b[0];o[0]=x;o[1]=y;o[2]=z;}static F dot(const F*a,const F*b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
// a flat triangle: place, way up, colour
static void tri(const F*a,const F*b,const F*c,const F*k){F u[3],w[3],n[3];FOR(i,3){u[i]=b[i]-a[i];w[i]=c[i]-a[i];}crs(u,w,n);nrm3(n);const F*q[]={a,b,c};FOR(i,3){v3p(q[i][0],q[i][1],q[i][2]);v3p(n[0],n[1],n[2]);if(k)v3p(k[0],k[1],k[2]);}}
static void cube(F x,F y,F z,F a,F b,F c,const F*k){static const F Q[8][3]={{-.5,-.5,-.5},{.5,-.5,-.5},{.5,.5,-.5},{-.5,.5,-.5},{-.5,-.5,.5},{.5,-.5,.5},{.5,.5,.5},{-.5,.5,.5}};static const u8 S[6][4]={{0,3,2,1},{4,5,6,7},{0,4,7,3},{1,2,6,5},{3,7,6,2},{0,1,5,4}};F v[8][3];FOR(i,8){v[i][0]=x+Q[i][0]*a;v[i][1]=y+Q[i][1]*b;v[i][2]=z+Q[i][2]*c;}FOR(i,6){const u8*q=S[i];tri(v[q[0]],v[q[1]],v[q[2]],k);tri(v[q[0]],v[q[2]],v[q[3]],k);}}
// ---- what stands beside the run, by world. One mesh of small things and one of big ones; the shader gives each its own shade. A colour over 1 shines at night
static void cone(F y,F h,F r,F r1,int n,const F*k){FOR(i,n){F a=i*TAU/n,b=(i+1)*TAU/n,A[]={cos(b)*r,y,sin(b)*r},D[]={cos(a)*r,y,sin(a)*r},E[]={cos(a)*r1,y+h,sin(a)*r1},Q[]={cos(b)*r1,y+h,sin(b)*r1};tri(A,D,E,k);if(r1>0)tri(A,E,Q,k);}}
static void propMesh(void){sN=0;
  if(THM==T_SNOW){static const F T[]={.26,.18,.12},g[]={.07,.22,.17},g2[]={.10,.29,.22},w[]={.88,.93,1};cone(-1,2.2,.26,.2,6,T);FOR(z,4){F y=.8+z*1.3,r=1.8-z*.38,h=2.4-z*.12,A[3],D[3],T[]={0,y+h,0},Q[]={0,y+h*1.02,0};FOR(i,9){F a=(i+z*.5)*TAU/9,b=a+TAU/9;for(int q=0;q<2;q++){F e=q?.62+.14*(i%3):1,e2=q?.62+.14*((i+1)%9%3):1,f=q?h*(1.02-e)*.92+.03:i&1?-.22:.06,f2=q?h*(1.02-e2)*.92+.03:i<8&&!(i&1)?-.22:.06;A[0]=cos(b)*r*e2;A[1]=y+f2;A[2]=sin(b)*r*e2;D[0]=cos(a)*r*e;D[1]=y+f;D[2]=sin(a)*r*e;tri(A,D,q?Q:T,q?w:z&1?g2:g);}}}}
  // street trees and lamps in one: a round tree
  else if(THM==T_CITY){static const F w[]={.30,.20,.14},g[]={.16,.42,.20},g2[]={.22,.52,.24};cone(-1,3.4,.22,.16,6,w);cone(2,1.5,.9,1.9,7,g);cone(3.5,1.5,1.9,1.5,7,g2);cone(5,.9,1.5,0,7,g2);}
  // a buoy
  else if(THM==T_SEA){static const F o[]={1,.27,.07},w[]={1,.97,.9},l[]={1.6,1.3,.5};cone(-1,1.6,1.1,1.1,8,o);cone(.6,.5,1.1,.5,8,w);cone(1.1,2,.35,.12,6,o);cone(3.1,.5,.22,0,6,l);}
  // a cactus
  else if(THM==T_DIRT){static const F g[]={.25,.42,.20},h[]={.32,.50,.24};cone(-1,4.6,.42,.38,7,g);cone(3.6,.5,.38,0,7,h);cube(.75,1.7,0,1.2,.4,.4,g);cube(1.25,2.4,0,.42,1.8,.42,h);cube(-.7,2.2,0,1.1,.38,.38,g);cube(-1.15,2.8,0,.4,1.5,.4,h);}
  // needles of ice
  else{static const F a[]={.55,.78,.95},b[]={.75,.92,1};cone(-1,6,.9,0,5,a);cone(-1,3.8,.8,0,5,b);FOR(i,2){F s=i?1:-1;static F q[3][3];for(int z=0;z<5;z++){F u=z*TAU/5,v=(z+1)*TAU/5,A[]={s*1.1+cos(v)*.5,-1,sin(v)*.5},D[]={s*1.1+cos(u)*.5,-1,sin(u)*.5},E[]={s*1.7,i?2.6:1.9,0};tri(A,D,E,b);}}}}
static void win(F y,F w,F d,const F*k){cube(0,y,0,w,1.5,d,k);}
static f32 MI[720][4],ME_[200][2];
