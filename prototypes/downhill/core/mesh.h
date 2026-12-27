// the ground: one flat grid with fine squares near you and one with coarse squares beyond, in blocks. Neither ever changes, the shader raises the points
typedef struct{int q,a,b,o,n;}Blk;typedef struct{int v,nk;Blk k[80];}Grid;static Grid G1_,G2_;
static void grid(Grid*g,int v,int b,int c,int r0,int r1,int seam){int n=(W-1)/c+1,m=(r1-r0)/c+1,w=16/c,h=(m-1+2)/3;sN=iN=0;g->v=v;g->nk=0;FOR(j,m)FOR(i,n)v3p(i*c,r0+j*c,seam&&j==m-1&&i%2);
  for(int J=0;J<m-1;J+=h)FOR(q,8){int o=iN,e=J+h<m-1?J+h:m-1;for(int j=J;j<e;j++)for(int i=q*w;i<q*w+w;i++){int a=j*n+i,t_[]={a,a+1,a+n,a+1,a+n+1,a+n};FOR(z,6)IX[iN++]=t_[z];}g->k[g->nk++]=(Blk){q,r0+J*c,r0+e*c,o,iN-o};}
  gdata(b,SC_,sN*4,0);vao(v);attr(b,0,3,0,0,0);gidx(IX,iN*2);}
static f32 HB[8*(R/16)*2];
static void bounds(void){FOR(j,R/16)FOR(q,8){F a=1e9,b=-1e9;for(int y=0;y<=16;y++)for(int x=0;x<=16;x++){F h=B[imod(j*16+y,R)*W+q*16+x];a=mn(a,h);b=mx(b,h);}HB[(j*8+q)*2]=a-8;HB[(j*8+q)*2+1]=b+7;}}
// things that stand on the slope, in order of s; the start of the list is repeated at its end, so one stretch of it is always enough
typedef struct{int v,bi,be,n,c;f32 S[720];}Many;static Many TR_,FL_,LF_,BG_;
static void many(Many*q,int v,int b,int bi,int be,int c){q->c=0;if(!c)return;int k=0;FOR(i,c)if(MI[i][1]<430){FOR(e,4)MI[c+k][e]=MI[i][e];if(be>=0)FOR(e,2)ME_[c+k][e]=ME_[i][e];k++;}q->v=v;q->bi=bi;q->be=be;q->n=sN/9;q->c=c+k;FOR(i,c+k)q->S[i]=MI[i][1]+(i<c?0:LOOP);
  gdata(b,SC_,sN*4,0);gdata(bi,MI,(c+k)*16,0);if(be>=0)gdata(be,ME_,(c+k)*8,0);vao(v);FOR(i,3)attr(b,i,3,36,i*12,0);attr(bi,3,4,0,0,1);if(be>=0)attr(be,4,2,0,0,1);}
static int PMat[7];static void pmEnd(int i){PMat[i]=sN/6;}static F pw(F v,F e){return sgn(v)*pow(fabs(v),e);}
static void lathe(int n,int rows,int kind){static const F L[6][4]={{-.55,.001,-1,.1},{-.52,.25,-.8,.6},{-.42,.37,-.1,1},{.40,.5,.05,1},{.51,.36,.75,.7},{.55,.001,1,.1}};static const u8 Z[6][2]={{0,0},{1,1},{1,0},{0,0},{0,1},{1,1}};
  FOR(j,rows-1)FOR(i,n)FOR(z,6){F a=(F)(i+Z[z][0])/n*TAU,p[3],q[3],x=cos(a),y=sin(a);int J=j+Z[z][1];if(kind){const F*r=L[J];p[0]=x*r[1];p[1]=r[0];p[2]=y*r[1];q[0]=x*r[3];q[1]=r[2];q[2]=y*r[3];}else{F b=(J/8.-.5)*PI*.999,e=.55,c=cos(b),s=sin(b);p[0]=.5*pw(c,e)*pw(x,e);p[1]=.5*pw(s,e);p[2]=.5*pw(c,e)*pw(y,e);q[0]=pw(c,2-e)*pw(x,2-e);q[1]=pw(s,2-e);q[2]=pw(c,2-e)*pw(y,2-e);}nrm3(q);v3p(p[0],p[1],p[2]);v3p(q[0],q[1],q[2]);}}
static f32 BP_[420][4],BQ_[420][8];static int nBP,LN[3][2];
static void bpc(F x,F s,F y,F k,F w,F h,F d,F a,F ox,F oy){if(nBP>=420)return;f32*p=BP_[nBP],*q=BQ_[nBP++];p[0]=x;p[1]=s;p[2]=y;p[3]=k;q[0]=w;q[1]=h;q[2]=d;q[3]=a;q[4]=ox;q[5]=oy;q[6]=q[7]=0;}
#define HUDQ 900
static f32 hpA[16][4],hpS[16][4],tp_[44*8];static int hoopIx,tubeIx;
static void meshes(void){gtex(0,W,R,0);gtex(1,W,R,1);gtex(2,TW,TRH,2);grid(&G1_,V_G1,B_G1,1,-14,96,1);grid(&G2_,V_G2,B_G2,2,96,336,0);
  // what the rider is made of: 0 box, 1 rounded box, 2 limb, 3 snowboard in metres (nose at -z), 4 round slab, 5 the disc of the shadow
  sN=0;pmEnd(0);cube(0,0,0,1,1,1,0);pmEnd(1);lathe(16,9,0);pmEnd(2);lathe(9,6,1);pmEnd(3);{F S[17][3];FOR(i,17){F u=i/8.-1,q=fabs(u),e=mx(0,(q-.72)/.28);S[i][0]=u*.82;S[i][1]=.155*(1-.13*(1-q*q))*sqrt(mx(.02,1-e*e*.98));S[i][2]=.13*e*e;}F T=.02;FOR(i,16){F*p=S[i],*q=S[i+1],a[]={-p[1],p[2]+T,p[0]},b[]={p[1],p[2]+T,p[0]},c[]={q[1],q[2]+T,q[0]},d[]={-q[1],q[2]+T,q[0]},e[]={-p[1],p[2]-T,p[0]},f[]={p[1],p[2]-T,p[0]},g[]={q[1],q[2]-T,q[0]},h[]={-q[1],q[2]-T,q[0]};
      tri(a,d,c,0);tri(a,c,b,0);tri(e,f,g,0);tri(e,g,h,0);tri(b,c,g,0);tri(b,g,f,0);tri(a,e,h,0);tri(a,h,d,0);}}pmEnd(4);
  FOR(i,16){F a=i/16.*TAU,b=(i+1)/16.*TAU,p0=cos(a)*.5,p1=sin(a)*.5,q0=cos(b)*.5,q1=sin(b)*.5,A[]={p0,.5,p1},Z[]={q0,.5,q1},Y[]={q0,-.5,q1},D[]={p0,-.5,p1},t0[]={0,.5,0},b0[]={0,-.5,0};tri(t0,Z,A,0);tri(b0,D,Y,0);const F*v[]={A,Z,Y,A,Y,D};static const u8 w[]={0,1,1,0,1,0};FOR(k,6){v3p(v[k][0],v[k][1],v[k][2]);v3p(w[k]?q0*2:p0*2,0,w[k]?q1*2:p1*2);}}pmEnd(5);
  FOR(i,20)FOR(z,3){F a=(z==1?i+1:i)/20.*TAU,x=z?cos(a):0,y=z?sin(a):0;v3p(x,0,y);v3p(x,0,y);}pmEnd(6);gdata(B_PM,SC_,sN*4,0);gdata(B_PI,0,sizeof PCa,1);vao(V_PM);attr(B_PM,0,3,24,0,0);attr(B_PM,1,3,24,12,0);FOR(i,5)attr(B_PI,2+i,4,80,i*16,1);
  static const f32 Q[]={-1,-1,3,-1,-1,3};gdata(B_QUAD,Q,24,0);vao(V_QUAD);attr(B_QUAD,0,2,0,0,0);gdata(B_PUFF,0,sizeof pp,1);vao(V_PUFF);attr(B_PUFF,0,4,0,0,0);gdata(B_FIRE,0,sizeof tp_,1);vao(V_FIRE);attr(B_FIRE,0,4,0,0,0);
  // rails: one round bar with ends, bent into place by the shader
  sN=iN=0;FOR(cp,2)FOR(z,2)FOR(i,8){F a=(i+.5)/8*TAU;SC_[sN++]=cos(a);SC_[sN++]=sin(a);SC_[sN++]=z;SC_[sN++]=cp;}FOR(i,8){int n=8,j=(i+1)%n,q[]={i,n+i,j,j,n+i,n+j,2*n,2*n+i-1,2*n+i,3*n,3*n+i,3*n+i-1};FOR(z,i>1?12:6)IX[iN++]=q[z];}
  gdata(B_TUBE,SC_,sN*4,0);gdata(B_RA,0,sizeof rlA,1);gdata(B_RD,0,sizeof rlD,1);vao(V_TUBE);attr(B_TUBE,0,4,0,0,0);attr(B_RA,1,4,0,0,1);attr(B_RD,2,4,0,0,1);tubeIx=iN;gidx(IX,iN*2);
  sN=0;cube(0,0,0,1,1,1,0);gdata(B_BOX,SC_,sN*4,0);gdata(B_BP,0,sizeof BP_,1);gdata(B_BQ,0,sizeof BQ_,1);vao(V_BOX);attr(B_BOX,0,3,24,0,0);attr(B_BOX,1,3,24,12,0);attr(B_BP,2,4,0,0,1);attr(B_BQ,3,4,32,0,1);attr(B_BQ,4,4,32,16,1);
  // hoops
  sN=iN=0;for(int i=0;i<=28;i++)for(int j=0;j<=6;j++){SC_[sN++]=i/28.*TAU;SC_[sN++]=j/6.*TAU;}FOR(i,28)FOR(j,6){int a=i*7+j,b=a+7,q[]={a,a+1,b,b,a+1,b+1};FOR(z,6)IX[iN++]=q[z];}hoopIx=iN;gdata(B_HOOP,SC_,sN*4,0);gdata(B_HA,0,sizeof hpA,1);gdata(B_HS,0,sizeof hpS,1);vao(V_HOOP);attr(B_HOOP,0,2,0,0,0);attr(B_HA,1,4,0,0,1);attr(B_HS,2,4,0,0,1);gidx(IX,iN*2);
  // the numbers on the glass
  iN=0;FOR(i,HUDQ){int q[]={0,1,2,0,2,3};FOR(z,6)IX[iN++]=i*4+q[z];}gdata(B_HUD,0,HUDQ*80,1);vao(V_HUD);attr(B_HUD,0,4,20,0,0);attr(B_HUD,1,-4,20,16,0);gidx(IX,iN*2);}
// the big ones: houses, sails, table mountains, stands with light masts, cabins
static void bigs(void){int c=0;F gap=THM==T_CITY?13:THM==T_SNOW?170:THM==T_ICE?75:THM==T_DIRT?95:80,lo=THM==T_CITY?15:THM==T_SEA?24:THM==T_ICE?11:THM==T_DIRT?26:9;sN=0;
  if(THM==T_CITY){static const F a[]={.52,.44,.42},b[]={.16,.19,.27},l[]={1.7,1.35,.75},r[]={.30,.28,.30};cube(0,12,0,13,40,13,a);FOR(i,8){F y=2+i*3.6;cube(0,y,0,13.2,1.5,11.6,b);cube(0,y,0,11.6,1.5,13.2,b);FOR(j,3)if((i*5+j*3)%4<2){cube(0,y,-4+j*4,13.4,1.3,2,l);cube(-4+j*4,y,0,2,1.3,13.4,l);}}cube(0,32.5,0,13.8,1,13.8,r);cube(2,34,1,4,3,4,r);}
  else if(THM==T_SEA){static const F h[]={.95,.95,.97},s1[]={1,.97,.9},s2[]={1,.27,.07},m[]={.3,.2,.14};cube(0,.4,0,2.6,1.6,8,h);cube(0,-.3,0,2.7,.5,8.2,s2);cube(0,6,0,.18,11,.18,m);F A[]={0,1.6,.3},D[]={0,1.6,5},E[]={0,11,.3},A2[]={0,1.6,-.3},D2[]={0,1.6,-4},E2[]={0,9,-.3};tri(A,D,E,s1);tri(A,E,D,s1);tri(A2,D2,E2,s2);tri(A2,E2,D2,s2);}
  else if(THM==T_DIRT){static const F k[3][3]={{.62,.30,.17},{.72,.38,.21},{.55,.26,.16}};cone(-4,12,13,10.5,9,k[0]);cone(8,5,10.5,10,9,k[1]);cone(13,9,9.6,8.4,9,k[2]);cone(22,.4,8.4,0,9,k[1]);}
  else if(THM==T_ICE){static const F k[]={.16,.18,.26},l[]={2.2,2.2,2},o[]={1,.27,.07};cube(0,8,0,.6,20,.6,k);cube(0,18.5,0,.8,2.6,5.4,k);FOR(i,2)FOR(j,4)FOR(e,2)cube(e?.5:-.5,17.9+i*1.2,-1.9+j*1.27,.12,.8,.9,l);cube(0,1.2,0,1.4,3,1.4,o);}
  else{static const F w[]={.42,.26,.15},r[]={.95,.97,1},l[]={1.8,1.3,.5},d[]={.28,.16,.10};cube(0,1.4,0,6,4.4,8,w);cube(3.02,1.9,2,.1,1.2,1.4,l);cube(-3.02,1.9,2,.1,1.2,1.4,l);cube(-3.02,1.9,-2,.1,1.2,1.4,l);cube(3.02,1.2,-1.6,.1,2.4,1.3,d);FOR(e,2){F s=e?1:-1,A[]={s*3.8,3.1,-4.8},D[]={s*3.8,3.1,4.8},E[]={0,6.2,4.8},Q[]={0,6.2,-4.8};if(e){tri(A,E,D,r);tri(A,Q,E,r);}else{tri(A,D,E,r);tri(A,E,Q,r);}F z1=4,V[3][3]={{-3,3.4,z1},{3,3.4,z1},{0,6,z1}};tri(V[0],V[1],V[2],w);}}
  F q=0;for(F s=8;s<LOOP-4&&c<300;s+=gap)for(int e=-1;e<2;e+=2){F z=s+gen()*gap*.35,k=THM==T_CITY?.7+gen()*.6:.75+gen()*.6;if(k==1)k=.99;F x=e*mn(HW-8,halfB(z)+lo+(THM==T_CITY?k*4:gen()*8));if(pinch(z)>.05)continue;if(THM!=T_CITY&&gen()<.35)continue;if(THM==T_SNOW&&fabs(bil(B,x+3,z)-bil(B,x-3,z))>3.6)continue;MI[c][0]=x;MI[c][1]=z;MI[c][2]=bil(B,x,z)-(THM==T_SEA?0:.8);MI[c++][3]=k;}
  // in the order of s
  for(int i=1;i<c;i++){f32 v[4];memcpy(v,MI[i],16);int j=i;while(j&&MI[j-1][1]>v[1]){memcpy(MI[j],MI[j-1],16);j--;}memcpy(MI[j],v,16);}many(&BG_,V_BG,B_BG,B_BGI,-1,c);}
// what a course brings with it: its heights and slopes, what stands on it, its rails
static void courseMesh(void){trow(0,0,W,0,R,B);for(int j0=0;j0<R;j0+=256){FOR(y,256){int j=j0+y,a=j*W,u=imod(j-1,R)*W,d=imod(j+1,R)*W;FOR(i,W){int l=i?i-1:0,r=i<W-1?i+1:i,k=(y*W+i)*4;NX_[k]=hf((B[a+r]-B[a+l])/((r-l)*C_));NX_[k+1]=hf((B[d+i]-B[u+i])/(2*C_));NX_[k+2]=THM==T_SNOW?hf(groom(i*C_-HW,j*C_)):0;NX_[k+3]=hf(rq(a+i));}}trow(1,1,W,j0,256,NX_);}bounds();
  propMesh();
  FOR(i,nTree){MI[i][0]=trees[i].x;MI[i][1]=trees[i].s;MI[i][2]=trees[i].y-.3;MI[i][3]=trees[i].k;}many(&TR_,V_TR,B_TR,B_TRI,-1,nTree);
  bigs();
  // flags down both sides
  sN=0;static const F ko[]={1,.27,.07},kw[]={1,.97,.9},kb[]={.06,.06,.08},lb[]={.13,.14,.18},ly[]={1,.80,.10};cube(0,1.3,0,.09,3.2,.09,kb);FOR(i,4)FOR(j,3)cube(.27+i*.36,2.65-j*.36,0,.36,.36,.04,i?(i+j)%2?kb:kw:ko);cube(0,2.98,0,.2,.2,.2,ko);int c=0;
  for(F s=12;s<LOOP;s+=THM==T_SEA?60:30)for(int e=-1;e<2;e+=2){if(chasm(s)>=0)continue;F x=mid(s)+e*(half(s)-1);MI[c][0]=x;MI[c][1]=s;MI[c][2]=bil(B,x,s);MI[c++][3]=1;}many(&FL_,V_FL,B_FL,B_FLI,-1,c);
  // a chair lift
  if(THM!=T_SNOW)LF_.c=0;else{sN=0;F L=LOOP/27;cube(0,3,0,.55,18,.55,lb);cube(0,11.8,0,5.4,.45,.5,ko);for(F x=-2.5;x<3;x+=5){FOR(i,7)cube(x,11.6,-L*(i+.5)/7,.11,.11,L/7,lb);FOR(i,3){F z=-L*(i+(x>0?.3:.7))/3;cube(x,10.7,z,.09,1.8,.09,lb);cube(x,9.4,z,1.7,.16,.7,ly);cube(x,9.9,z+.35,1.7,.9,.12,ly);}}
  FOR(i,27){F s=i*L+56,x=mid(s)+halfB(s)+7;MI[i][0]=x;MI[i][1]=s;MI[i][2]=bil(B,x,s);MI[i][3]=1;}FOR(i,27){int j=(i+1)%27;ME_[i][0]=(MI[j][0]-MI[i][0])/L;ME_[i][1]=(MI[j][2]-MI[i][2]-SL*L)/L;}many(&LF_,V_LF,B_LF,B_LFI,B_LFE,27);}
  // their posts, and the letters
  nBP=0;FOR(z,nRL){Rail*r=RL+z;FOR(i,r->n+1)if(i%2==0||i==r->n){F*p=RP[r->p0+i],*a=RP[r->p0+(i?i-1:0)],*b=RP[r->p0+(i<r->n?i+1:i)],g=bil(B,p[0],p[1]),e=RLR[r->kind];int lg=r->kind==LOG;F h=p[2]-(lg?e*1.6:e)-g+.3;if(lg&&h<.35)continue;bpc(p[0],p[1],g-.3+h/2,lg,lg?.3:.1,h,lg?.3:.1,atan2(b[0]-a[0],b[1]-a[1]),0,0);}}
  static const F LT_[][6]={{0,0,1.05,1.5,.4,0},{0,0,0,1.5,.4,0},{0,0,-1.05,1.5,.4,0},{0,-.55,.52,.4,1.3,0},{0,.55,-.52,.4,1.3,0},{1,-.55,0,.42,2.5,0},{1,.12,.55,.4,1.65,-.78},{1,.12,-.55,.4,1.65,.78},{2,-.4,0,.42,2.6,-.3},{2,.4,0,.42,2.6,.3},{2,0,-.35,.9,.36,0}};
  FOR(l,3){F y=bil(B,LT3[l].x,LT3[l].s)+LT3[l].h+1;LN[l][0]=nBP;FOR(i,NEL(LT_)){const F*q=LT_[i];if(q[0]==l)bpc(LT3[l].x,LT3[l].s,y,2,q[3],q[4],.42,q[5],q[1],q[2]);}bpc(LT3[l].x,LT3[l].s,y,3,.1,26,.1,0,0,14.5);LN[l][1]=nBP-LN[l][0];}
  gsub(B_BP,0,BP_,nBP*16);gsub(B_BQ,0,BQ_,nBP*32);gsub(B_RA,0,rlA,rlN*16);gsub(B_RD,0,rlD,rlN*16);}
