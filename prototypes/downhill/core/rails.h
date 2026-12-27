// ---- rails to grind: steel and logs. A point: x, s, y about 3 m apart, y as in the height map (no slope), at the top of the rail where the board slides
enum{RAIL,LOG};static const F RLR[]={.1,.4};
#define RLMAX 900
#define RMAX 90
static Rail RL[RMAX];static int nRL,rlN,rpN;static F RP[RLMAX+RMAX][3],RA[RLMAX+RMAX],rlT;static f32 rlA[RLMAX*4],rlD[RLMAX*4];

static int railAdd(F(*c)[3],int n,int kind,const char*name,int col){static F Q[900][3],A[900];int m=0;if(nRL>=RMAX||rlN+30>RLMAX)return 0;
#define CP(i,k) c[(i)<0?0:(i)>n-1?n-1:(i)][k]
  FOR(i,n-1)FOR(j,12){F t=j/12.;FOR(k,3){F a=CP(i-1,k),b=CP(i,k),d=CP(i+1,k),e=CP(i+2,k);Q[m][k]=k==1&&n==2?lerp(b,d,t):b+.5*t*(d-a+t*(2*a-5*b+4*d-e+t*(3*(b-d)+e-a)));}m++;}FOR(k,3)Q[m][k]=c[n-1][k];m++;
  A[0]=0;for(int i=1;i<m;i++)A[i]=A[i-1]+hyp3(Q[i][0]-Q[i-1][0],Q[i][1]-Q[i-1][1],Q[i][2]-Q[i-1][2]);F len=A[m-1];int q=(int)mx(2,rnd0(len/3));if(rlN+q>RLMAX)return 0;F(*p)[3]=RP+rpN,*at_=RA+rpN;
  for(int i=0,j=0;i<=q;i++){F d=len*i/q;while(j<m-2&&A[j+1]<d)j++;F w=A[j+1]-A[j],f=clamp((d-A[j])/(w!=0?w:1),0,1);FOR(k,3)p[i][k]=lerp(Q[j][k],Q[j+1][k],f);}
  F lo=kind==LOG?.5:.45;FOR(i,q+1)p[i][2]=mx(p[i][2],bil(B,p[i][0],p[i][1])+lo);FOR(r,2)for(int i=1;i<q;i++)p[i][2]=mx(p[i][2],(p[i-1][2]+p[i+1][2])/2);
  Rail*r=RL+nRL++;*r=(Rail){kind,col,q,rlN,rpN,-1,0,1,p[0][1],p[q][1],1e9,-1e9,0};F L=0;at_[0]=0;
  FOR(i,q+1){r->x0=mn(r->x0,p[i][0]);r->x1=mx(r->x1,p[i][0]);if(i){L+=hyp3(p[i][0]-p[i-1][0],p[i][1]-p[i-1][1],p[i][2]-p[i-1][2]);at_[i]=L;}}r->len=L;
  FOR(i,q){int k=rlN++*4;rlA[k]=p[i][0];rlA[k+1]=p[i][1];rlA[k+2]=p[i][2]-RLR[kind];rlA[k+3]=(kind==LOG?4:col)+(i?i==q-1?.2:0:.1);FOR(e,3)rlD[k+e]=p[i+1][e]-p[i][e];rlD[k+3]=-1e3;}rpN+=q+1;return 1;}
typedef struct{Rail*r;int i;F f,u,x,s,y,dx,ds,dy;}Hit;
static Hit rlHit(Rail*r,int i,F f,F s){F*a=RP[r->p0+i],*b=RP[r->p0+i+1],l=RA[r->p0+i+1]-RA[r->p0+i],X=b[0]-a[0],S=b[1]-a[1],Y=b[2]-a[2],z=a[1]+S*f;return(Hit){r,i,f,RA[r->p0+i]+l*f,a[0]+X*f,z+LOOP*rnd0((s-z)/LOOP),a[2]+Y*f,X/l,S/l,Y/l};}
// the nearest rail within rx to the side and ry up or down of a point; y in map height. The s that comes back is on the caller's round
static Hit railNear(F x,F s,F y,F rx,F ry){Rail*br=0;int bi=0;F bf=0,bd=1e9;FOR(q,nRL){Rail*r=RL+q;if(x<r->x0-rx||x>r->x1+rx)continue;F z=r->s0+md(s-r->s0+3,LOOP)-3;if(z>r->s1+1)continue;
    FOR(i,r->n){F*a=RP[r->p0+i],*b=RP[r->p0+i+1];if(b[1]<z-2||a[1]>z+2)continue;F X=b[0]-a[0],S=b[1]-a[1],f=((x-a[0])*X+(z-a[1])*S)/(X*X+S*S);if((f<0&&(i||f<-.35))||(f>1&&(i<r->n-1||f>1.05)))continue;F g=clamp(f,0,1),h=hyp(x-a[0]-X*g,z-a[1]-S*g),v=fabs(y-lerp(a[2],b[2],g));if(h>rx||v>ry)continue;F d=hyp(h,v);if(d<bd){bd=d;br=r;bi=i;bf=g;}}}
  return br?rlHit(br,bi,bf,s):(Hit){0};}
// a rail at u metres along it, on the rider's round
static Hit railAt(Rail*r,F u){u=clamp(u,0,r->len);F*A=RA+r->p0;int i=(int)mn(r->n-1,(int)(u/r->len*r->n));while(i&&A[i]>u)i--;while(i<r->n-1&&A[i+1]<u)i++;return rlHit(r,i,(u-A[i])/(A[i+1]-A[i]),P.s);}
// is there a rail within w to the side, from a metres before its start to 6 after its end
static int railBy(F x,F s,F w,F a){FOR(q,nRL){Rail*r=RL+q;if(x<r->x0-w-3||x>r->x1+w+3)continue;F z=r->s0+md(s-r->s0+a,LOOP)-a;if(z>r->s1+6)continue;int i=(int)clamp(rnd0((z-r->s0)/(r->s1-r->s0)*r->n),0,r->n);if(fabs(RP[r->p0+i][0]-x)<w)return 1;}return 0;}
// ---- the rails of a course, by the letters of its recipe
typedef struct{const char*name;F pts,s0,a,r0,s1,b,r1,x0,x1;}Gap;static Gap GAPS[10];static int nGap,GS[10],rCol;static struct{F x,s,h;int got;}LT3[3];
// lane o, from s, l long, d: how far it goes to the side, up: how much higher its end is
static void rail(int kind,F s,F o,F l,F d,F up){F lo=kind==LOG?.8:.9,c[4][3];FOR(i,4){F u=i/3.;c[i][0]=o+d*u*u;c[i][1]=s+l*u;c[i][2]=bil(B,c[i][0],c[i][1])+lo+up*u;}int k=(rCol=rCol*5%7+(rCol==0));railAdd(c,4,kind,0,k%4);}
static void park(void){static const char*GN[]={"Mind the gap","Banana split","Pipe dream","Long distance log","Short circuit","Slide show","Brass monkey","No spill","Encore","Round trip"};rCol=1+crI%6;nRL=rlN=rpN=nGap=0;int lt=0;F o=lane();
  FOR(i,nSec){Sec*q=SC2+i;F a=q->s,l=q->l,m=a+l/2;int z=q->a,kd=CR->sport==MOTO?LOG:RAIL;
    if(q->k=='J'){if(lt<3&&i>1){int sd_=lt%2?1:-1;F x=wide(q)?0:sd_*o,s=a+LIP+18;LT3[lt].x=x;LT3[lt].s=s;LT3[lt++].h=3.6+(wide(q)?z:z>0?z-1:0)*1.1;}
      if(q->b&1&&!wide(q)&&l>125)FOR(e,2){F s0=a+LIP+(e?-7:-14),s=s0+42;rail(e?kd:LOG,s,e?o:-o,mn(40,a+l-s-4),0,0);if(nGap<10){GAPS[nGap]=(Gap){GN[(nGap+crI*3)%10],400,s0,e?o:-o,5,s+4,e?o:-o,8};nGap++;}}}
    if(q->k=='T'&&q->b&2)rail(kd,a+l*.25,-sgn(z)*o*.7,l*.5,0,0);
    if(q->k=='H'&&z==2){rail(kd,a+l*.2,0,l*.3,0,0);rail(kd,a+l*.62,0,l*.28,0,0);}
    if(q->k=='P'){F X=rnd0(z*(CR->hw-20)/C_)*C_,w=rnd0((q->b?q->b:12.5)/C_)*C_+1.6,h=.6;FOR(e,2){F s=a+(e?l*.42:l*.2),c[2][3]={{X+(e?w:-w),s,0},{X+(e?w:-w),s+l*.38,0}};FOR(n,2)c[n][2]=mx(bil(B,c[n][0],c[n][1]),mx(bil(B,c[n][0]-.6,c[n][1]),bil(B,c[n][0]+.6,c[n][1])))+h;railAdd(c,2,RAIL,0,e*3);}}
    if(q->k=='R'){int lg=q->b?LOG:kd;F p=mn(o,CR->hw-9);
      if(z==0){rail(lg,a+8,0,l*.36,0,0);rail(LOG,a+24,-p,l*.36,0,0);rail(lg,a+l*.55,p,l*.36,0,0);rail(kd,a+l*.6,-3,l*.34,0,0);}
      else if(z==1){rail(kd,a+10,0,l*.75,0,0);rail(lg,a+20,-p,l*.4,2,0);rail(lg,a+l*.45,p,l*.45,-2,0);}
      else if(z==2){rail(kd,a+8,-3,l*.4,-3.5,0);rail(kd,a+8,3,l*.4,3.5,0);rail(LOG,a+l*.58,0,l*.36,0,0);}
      else if(z==3){FOR(e,3)rail(e==1?lg:kd,a+6+e*l*.32,e==1?3:0,l*.24,0,.5);rail(LOG,a+l*.3,-p,l*.45,0,0);rail(LOG,a+l*.2,p,l*.45,0,0);}
      else{rail(kd,a+12,-p,l*.3,1.5,1.2);rail(kd,a+l*.5,-p+3,l*.42,0,0);rail(kd,a+12,p,l*.3,-1.5,1.2);rail(kd,a+l*.5,p-3,l*.42,0,0);rail(lg,a+l*.3,0,l*.4,0,0);}}}
  while(lt<3){LT3[lt].x=0;LT3[lt].s=300+lt*600;LT3[lt++].h=3;}}
static void railReset(void){rlT+=1/60.;FOR(i,3)LT3[i].got=0;}
