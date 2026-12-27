// ---- the sports: the same hands for all of them, each with its own weight. turn: how fast it steers, grip: how soon the slide sideways is over, pop: the jump, acc: its own push below top speed, pump: speed out of going from one edge to the other, snap: a landing fits every half turn or only a whole one, fwd: faces ahead
enum{SNOWB,SKATEB,SURF,MOTO,BLADES};enum{T_SNOW,T_CITY,T_SEA,T_DIRT,T_ICE};
typedef struct{F turn,grip,pop,grav,top,drag,spin,flip,acc,pump,snap;int fwd;const char*grab[5],*rail[5],*press[2];}Sport;
static const Sport SPT[]={
 {2.6,6,5,21,34,.0061,9.2,8.6,0,2.4,PI,0,{"Indy","Melon","Nose grab","Tail grab","Method"},{"50-50","Boardslide","Nose slide","Tail slide","Blunt"},{"Tail press","Nose press"}},
 {3.1,9.5,6.3,23,33,.0061,10.6,7.8,1.5,1.4,PI,0,{"Kickflip","Heelflip","Impossible","Shove-it","360 flip"},{"50-50","Boardslide","Nosegrind","5-0","Bluntslide"},{"Manual","Nose manual"}},
 {3,3.6,5.2,19,32,.0060,8.4,8.4,1.5,6.5,PI,0,{"Indy","Mute","Nose grab","Stalefish","Method"},{"Floater","Board slide","Nose slide","Tail slide","Layback"},{"Tail stall","Hang ten"}},
 {2.2,7.5,4.6,21,36,.0052,6.2,9.6,6,0,TAU,1,{"Can-can","Nac-nac","Superman","Cliffhanger","Heel clicker"},{"Log ride","Sideways","Front wheel","Back wheel","Scrub"},{"Wheelie","Stoppie"}},
 {3.2,4.2,4.8,22,37,.0052,10.4,7.6,1,3.2,PI,1,{"Mute","Safety","Japan","Stale","Liu kang"},{"Frontside","Soul","Makio","Fishbrain","Royale"},{"Heel roll","Toe roll"}}};
static const Sport*SP=SPT;static int THM;static F GV=21;
#define G GV
// ---- the courses: one lap each, written as a row of sections. Letter, metres, then up to two numbers. All are stretched a little to fill the lap
// S start, rollers | J jumps, size 0-3, 1 rails behind the side ones 2 hoop 4 only the middle, wide 8 a second one behind | T bend, degrees (right +), 1 wall on the outside 2 rail 4 rollers | R rails, pattern, 1 logs | P pipe, side -1 0 1, half width | H half pipe sides, in the middle: 0 nothing 1 moguls 2 rail 3 spine 4 rollers | C canyon | W waves, height in dm, length | X a drop, dm | M moguls
typedef struct{int sport,theme;F hw,hill,day0,day1;const char*s;}Course;
static const Course CRS[]={
 {SNOWB,T_SNOW,42,3,1,.55,"S100,2 J150,1,2 T150,45 R140,0 H150,2 J160,2,1 T150,-40 P170,0,12 J150,1,1 T140,38,2 R140,3,1 C330 T140,-35 J150,1,2 H110,1"},
 {SKATEB,T_CITY,33,2,.75,.3,"S80 R140,3 X120,22 T150,55 J140,0,1 H160,2 X120,26 R150,1 T140,-60 J150,1,3 P170,0,11 X120,30 R140,4 T130,50,2 J150,1,1 R130,2"},
 {SURF,T_SEA,46,5,1,.6,"S90 W170,16,34 T180,42,1 J150,1,2 W150,22,38 P200,-1,11 T180,-48,1 J160,2,2 H180,3 W160,18,30 T170,40,1 P190,1,11 J160,1,1"},
 {MOTO,T_DIRT,36,5,.95,.5,"S80 J140,1,4 W120,11,9 T150,70,1 J170,2,12 J170,2,2 T140,-75,1 W130,12,10 X130,45 R130,0,1 T150,60,1 J190,3,4 T140,-50,1 W110,10,8 J150,1,1"},
 {BLADES,T_ICE,23,6,-.75,-1,"S80 X130,50 T150,80 W110,10,18 T150,-85 X120,40 J150,1,4 T140,75 R130,1 T140,-80 X130,55 W120,12,20 T150,70 J160,2,6 T150,-60 R120,0"},
 {SNOWB,T_SNOW,40,6,.45,-.1,"S90 J150,1,1 C330 T150,-50 H160,3 J185,3,6 T140,45,1 R130,2 C330 T150,-45,1 J160,2,2 R120,4"},
 {SKATEB,T_CITY,36,3,-.7,-1,"S70 J140,1,1 T140,-65 R170,3 X130,34 P190,0,12 T140,60,2 X120,28 J160,2,2 H180,2 T150,-55 R150,4 X130,40 J150,1,8 T140,50 R110,1"},
 {SURF,T_SEA,50,7,.25,-.2,"S80 T190,-50,1 W180,28,44 J180,3,6 P210,0,13 T190,55,1 C330 W170,24,36 J160,2,2 T190,-45,1 P190,-1,12"},
 {MOTO,T_DIRT,38,8,.3,-.05,"S70 W130,12,9 J170,2,12 T150,-80,1 X130,60 J190,3,2 T150,75,1 C330 W130,13,10 T140,-65,1 J170,2,8 R120,3,1 T140,60,1 J160,2,2"},
 {BLADES,T_ICE,21,9,.35,-.3,"S70 X130,60 T140,-90 T150,85 J150,2,4 W120,12,18 X130,70 T150,-80 C330 T150,90 R120,0 X120,50 T140,-75 J160,2,6 T140,60"},
 {SKATEB,T_CITY,40,5,.12,-.35,"S70 P200,0,14 J150,2,2 H200,3 T140,55 P180,-1,10 X130,45 J160,2,1 T140,-60 H190,2 J160,2,10 C330 T140,45 R130,3"},
 {SNOWB,T_SNOW,40,9,-.5,-1,"S70 X130,60 J185,3,6 T150,60,1 R130,3 C330 T140,-65,1 P180,0,12 J185,3,3 T140,55,1 H140,1 J160,2,10 X120,50 T140,-50 R110,2"}};
static const Course*CR=CRS;static int crI=-1;
typedef struct{char k;F s,l;int a,b;}Sec;static Sec SC2[24];static int nSec;static F secSum;
static int pInt(const char**p){int g=1,v=0;if(**p=='-'){g=-1;++*p;}while(**p>='0'&&**p<='9')v=v*10+*(*p)++-'0';return g*v;}
