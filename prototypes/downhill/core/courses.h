// ---- the sports. Each has a file of its own in core/sports, with its numbers, its courses and whatever it does in its own way: a table of functions, 0 where the common one will do. The numbers of the common ride: turn: how fast it steers, grip: how soon the slide sideways is over, pop: the jump, acc: its own push below top speed, pump: speed out of going from one edge to the other, snap: a landing fits every half turn or only a whole one, fwd: faces ahead
enum{SNOWB,SKATEB,SURF,MOTO,BLADES};enum{T_SNOW,T_CITY,T_SEA,T_DIRT,T_ICE};
typedef struct{F turn,grip,pop,grav,top,drag,spin,flip,acc,pump,snap;int fwd;const char*grab[5],*rail[5],*press[2];}Sport;
typedef struct{int sport,theme;F hw,hill,day0,day1,slope,lap;const char*s;}Course;
struct Player_;typedef struct Player_ Player;
typedef struct{Sport sp;
  void(*world)(void);     // makes B (heights) and RQ (paint), and all lists of the course; common: world() from the recipe
  void(*park)(void);      // rails, gaps, letters; common: park()
  void(*hoop)(void);      // hoops; common: hoops()
  void(*mesh)(void);      // after the common meshes of a course: own buffers and textures
  void(*start)(void);     // the rider at the start line, after the common reset
  void(*move)(F dt);      // one step of 1/120 s of the ride: reads in, moves P; common: ride_()
  void(*after)(F dt);     // after each step, before the camera
  void(*view)(F dt,F sx); // the camera: cam, camA, P.look, P.roll, P.fov; common: view()
  void(*rivals)(F dt);    // moves rv; common: rivals_()
  void(*ground)(int r0);  // draws the ground; common: the grid over B with the world's own ground shader
  void(*draw)(void);      // more things into the scene, before the riders
  void(*pose)(const void*p,F now); // last word on the pose T_, before it is eased
  void(*light)(F*zen,F*dc); // last word on the light LI, the top of the sky, the colour of the sun's disc
  void(*riv)(int i,Player*z);   // what else the picture of a rival needs
  F(*ht)(F x,F s);        // the height of the ground where the map is too coarse for it; flat courses only
  void(*airt)(F dt,F x,F y,int tk,int hit); // Trick in the air; common: grabs
}Game;
// slope: metres down per metre along, 0 is flat. lap: metres of a lap; the world itself always repeats after LOOP metres, so LOOP must be a multiple of the lap or the course must not mind (a surf wave)
static const Game GM_SNOW,GM_SKATE,GM_SURF_,GM_MOTO_,GM_ICE_;static const Game*const GMS[]={&GM_SNOW,&GM_SKATE,&GM_SURF_,&GM_MOTO_,&GM_ICE_};
static const Course C_SNOW[3],C_SKATE[3],C_SURF_[2],C_MOTO_[2],C_ICE_[2];
// the career, in the order of RACES in js/career.js
static const Course*const CRS[]={C_SNOW+0,C_SKATE+0,C_SURF_+0,C_MOTO_+0,C_ICE_+0,C_SNOW+1,C_SKATE+1,C_SURF_+1,C_MOTO_+1,C_ICE_+1,C_SKATE+2,C_SNOW+2};
// ---- the recipe of a lap, for the sports that use the common world: a row of sections. Letter, metres, then up to two numbers. All are stretched a little to fill the lap
// S start, rollers | J jumps, size 0-3, 1 rails behind the side ones 2 hoop 4 only the middle, wide 8 a second one behind | T bend, degrees (right +), 1 wall on the outside 2 rail 4 rollers | R rails, pattern, 1 logs | P pipe, side -1 0 1, half width | H half pipe sides, in the middle: 0 nothing 1 moguls 2 rail 3 spine 4 rollers | C canyon | W waves, height in dm, length | X a drop, dm | M moguls
static const Course*CR=C_SNOW;static const Game*GM=&GM_SNOW;static const Sport*SP;static int THM;static F GV=21,SL=.32;
#define G GV
static int crI=-1;
typedef struct{char k;F s,l;int a,b;}Sec;static Sec SC2[24];static int nSec;static F secSum;
static int pInt(const char**p){int g=1,v=0;if(**p=='-'){g=-1;++*p;}while(**p>='0'&&**p<='9')v=v*10+*(*p)++-'0';return g*v;}
