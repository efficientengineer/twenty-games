// ---- the game's core: C, built to WebAssembly. All memory is fixed: nothing is ever allocated
typedef double F;typedef float f32;typedef unsigned char u8;
#define EX(n) __attribute__((export_name(#n)))
#define IM(n) __attribute__((import_module("e"),import_name(#n)))
#define NEL(a) ((int)(sizeof(a)/sizeof*(a)))
#define FOR(i,n) for(int i=0;i<(n);i++)
IM(sin)F sin(F);IM(cos)F cos(F);IM(tan)F tan(F);IM(exp)F exp(F);IM(atan2)F atan2(F,F);IM(pow)F pow(F,F);
#define sqrt __builtin_sqrt
#define floor __builtin_floor
#define ceil __builtin_ceil
#define fabs __builtin_fabs
#define PI 3.141592653589793
#define TAU (PI*2)
static inline F mn(F a,F b){return a<b?a:b;}
static inline F mx(F a,F b){return a>b?a:b;}
static inline F clamp(F x,F a,F b){return x<a?a:x>b?b:x;}
static inline F lerp(F a,F b,F t){return a+(b-a)*t;}
static inline F ss(F a,F b,F x){x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static inline F rnd0(F x){return floor(x+.5);}
static inline F sgn(F x){return x>0?1:x<0?-1:0;}
static inline F hyp(F a,F b){return sqrt(a*a+b*b);}
static inline F hyp3(F a,F b,F c){return sqrt(a*a+b*b+c*c);}
static inline int imod(int a,int n){a%=n;return a<0?a+n:a;}
static inline F md(F a,F n){F r=a-n*floor(a/n);return r<0?r+n:r>=n?r-n:r;}
void*memset(void*d,int c,unsigned long n){__builtin_memset(d,c,n);return d;}
void*memcpy(void*d,const void*s,unsigned long n){__builtin_memcpy(d,s,n);return d;}
void*memmove(void*d,const void*s,unsigned long n){__builtin_memmove(d,s,n);return d;}
// the game's own dice; the page sets the seed
static long long SEED=1;static __attribute__((noinline)) F rnd(void){SEED=SEED*48271%2147483647;return SEED/2147483647.;}
EX(seed)void seed(int s){SEED=s>0?s:1;}
static void norm(F*v){F l=hyp3(v[0],v[1],v[2]);if(!l)l=1;FOR(i,3)v[i]/=l;}
