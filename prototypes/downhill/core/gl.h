// ---- drawing: numbers go to the page's small WebGL layer (js/gl.js) and nothing comes back. Programs and uniforms are in the order of the lists there
// Those from 20 on belong to the worlds (js/worlds): ground shaders G_WORLD+world with uniform U_ROW0+4*world; a sport's own programs, uniforms, vertex arrays and buffers start at 40+20*sport, OWN(n)
#define OWN(n) (40+20*CR->sport+(n))
enum{G_WORLD=20};enum{G_NONE,G_MANY,G_PIECE,G_SKY,G_PUFF,G_SNOW,G_LINES,G_FIRE,G_RAIL,G_BOX,G_HOOP,G_SHOW,G_HUD};
enum{U_ROW0=140,U_D=1,U_FX,U_FY,U_FZ,U_ZEN,U_SD,U_DC,U_PPX,U_SPX,U_STM,U_WTM,U_WU,U_WAS,U_FTM,U_FU,U_RT,U_XT,U_HWD_,U_HT,U_HK,U_UV,U_SZ};
enum{V_G1,V_G2,V_TR,V_FL,V_LF,V_PM,V_NONE,V_QUAD,V_PUFF,V_FIRE,V_TUBE,V_BOX,V_HOOP,V_BG,V_HUD};
enum{B_G1,B_G2,B_TR,B_TRI,B_FL,B_FLI,B_LF,B_LFI,B_LFE,B_PM,B_PI,B_QUAD,B_PUFF,B_FIRE,B_TUBE,B_RA,B_RD,B_BOX,B_BP,B_BQ,B_HOOP,B_HA,B_HS,B_HUD,B_BG,B_BGI};
enum{TRIS=4,STRIP=5,PTS=0,CULL=0xB44,DEPTH=0xB71,BLEND=0xBE2};
IM(prog)void gprog(int);IM(u1)void u1(int,F);IM(ui)void ui(int,int);IM(u3)void u3(int,F,F,F);IM(vao)void vao(int);IM(data)void gdata(int b,const void*p,int bytes,int dyn);IM(sub)void gsub(int b,int off,const void*p,int bytes);IM(ubo)void ubo(const void*p);
IM(idx)void gidx(const void*p,int bytes);IM(attr)void attr(int b,int loc,int n,int stride,int off,int div);IM(da)void da(int m,int f,int n);IM(dai)void dai(int m,int f,int n,int c);IM(de)void de(int n,int off);IM(dei)void dei(int n,int c);
IM(cap)void cap(int c,int on);IM(dmask)void dmask(int);IM(tex)void gtex(int u,int w,int h,int kind);IM(trow)void trow(int u,int kind,int w,int j,int n,const void*p);IM(scene)void gscene(void);IM(show)void gshow(void);
