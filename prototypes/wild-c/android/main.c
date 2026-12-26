// The phone's half: window, fingers, sound and files. The same game code as in the browser, no Java
#include <android_native_app_glue.h>
#include <android/asset_manager.h>
#include <android/imagedecoder.h>
#include <android/log.h>
#include <aaudio/AAudio.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#define LOG(...) __android_log_print(ANDROID_LOG_INFO,"wild",__VA_ARGS__)
void*file_buf(void);int init(int n,int touch);void gl_init(void);void frame(float dt,float w,float h,float dpr);void key(int c,int d);void blur(void);void touch(int id,int ph,float x,float y);int stat(int k);float*snd_mix(int n,float rate);
static struct android_app*app;static EGLDisplay dp;static EGLSurface sf;static EGLContext cx;static EGLConfig cf;static int ready,seen,W,H;static float sx=1,sy=1;static AAudioStream*au;static int save[4]={-1,-1,-1,-1};
void h_lock(int on){}
static void path(char*p){snprintf(p,500,"%s/save",app->activity->internalDataPath);}
void h_save(int k,int v){char p[500];path(p);save[k&3]=v;FILE*f=fopen(p,"wb");if(f){fwrite(save,1,sizeof save,f);fclose(f);}}
int h_load(int k){return save[k&3];}
static void*asset(const char*n,void*to,long max,long*len){AAsset*a=AAssetManager_open(app->activity->assetManager,n,AASSET_MODE_BUFFER);*len=AAsset_getLength(a);if(!to)to=malloc(*len);else if(*len>max)*len=max;AAsset_read(a,to,*len);AAsset_close(a);return to;}
void h_ground(unsigned t){long n;void*j=asset("ground.jpg",0,0,&n);AImageDecoder*d;if(!AImageDecoder_createFromBuffer(j,n,&d)){const AImageDecoderHeaderInfo*i=AImageDecoder_getHeaderInfo(d);int w=AImageDecoderHeaderInfo_getWidth(i),h=AImageDecoderHeaderInfo_getHeight(i);AImageDecoder_setAndroidBitmapFormat(d,ANDROID_BITMAP_FORMAT_RGBA_8888);size_t s=AImageDecoder_getMinimumStride(d);void*p=malloc(s*h);AImageDecoder_decodeImage(d,p,s,s*h);glBindTexture(GL_TEXTURE_2D,t);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,p);glGenerateMipmap(GL_TEXTURE_2D);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);free(p);AImageDecoder_delete(d);}free(j);}
// at most 900 lines are drawn, the screen scales them up for nothing
static void surface(void){if(!dp){dp=eglGetDisplay(EGL_DEFAULT_DISPLAY);eglInitialize(dp,0,0);EGLint n=0;for(int ms=4;ms>=0&&!n;ms-=4){EGLint a[]={EGL_RENDERABLE_TYPE,0x40,EGL_SURFACE_TYPE,EGL_WINDOW_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_DEPTH_SIZE,24,EGL_SAMPLES,ms,EGL_NONE};eglChooseConfig(dp,a,&cf,1,&n);}}
  int w=ANativeWindow_getWidth(app->window),h=ANativeWindow_getHeight(app->window);float k=h>900?900.f/h:1;W=(int)(w*k)&~1;H=(int)(h*k)&~1;sx=(float)W/w;sy=(float)H/h;ANativeWindow_setBuffersGeometry(app->window,W,H,0);sf=eglCreateWindowSurface(dp,cf,app->window,0);
  int fresh=!cx;if(cx&&!eglMakeCurrent(dp,sf,sf,cx)){eglDestroyContext(dp,cx);cx=0;fresh=1;}if(!cx){EGLint a[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};cx=eglCreateContext(dp,cf,0,a);eglMakeCurrent(dp,sf,sf,cx);}eglSwapInterval(dp,1);
  if(!seen){seen=1;long n;asset("world.bin",file_buf(),4<<20,&n);LOG("start %d %s %dx%d",init(n,1),glGetString(GL_RENDERER),W,H);}else if(fresh)gl_init();ready=1;}
static void unsurface(void){ready=0;if(sf){eglMakeCurrent(dp,0,0,0);eglDestroySurface(dp,sf);sf=0;}}
static void sound(int on){if(!on){if(au){AAudioStream_requestStop(au);AAudioStream_close(au);au=0;}return;}if(au)return;AAudioStreamBuilder*b;if(AAudio_createStreamBuilder(&b))return;AAudioStreamBuilder_setFormat(b,AAUDIO_FORMAT_PCM_FLOAT);AAudioStreamBuilder_setChannelCount(b,1);AAudioStreamBuilder_setPerformanceMode(b,AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);if(AAudioStreamBuilder_openStream(b,&au))au=0;AAudioStreamBuilder_delete(b);if(au){AAudioStream_setBufferSizeInFrames(au,AAudioStream_getSampleRate(au)/18);AAudioStream_requestStart(au);}}
// as much as fits, once a picture. A block that found no room is kept for the next one
static void play(void){static float B[256];static int have;if(save[1]!=1){sound(0);return;}sound(1);if(!au)return;for(int i=0;i<16;i++){if(!have){memcpy(B,snd_mix(256,AAudioStream_getSampleRate(au)),sizeof B);have=256;}int n=AAudioStream_write(au,B+256-have,have,0);if(n<0){sound(0);return;}have-=n;if(have)return;}}
static void cmd(struct android_app*a,int32_t c){switch(c){case APP_CMD_INIT_WINDOW:if(a->window)surface();break;case APP_CMD_TERM_WINDOW:unsurface();break;case APP_CMD_LOST_FOCUS:case APP_CMD_PAUSE:if(seen)blur();sound(0);break;case APP_CMD_WINDOW_RESIZED:case APP_CMD_CONFIG_CHANGED:if(ready){unsurface();surface();}break;}}
static int32_t input(struct android_app*a,AInputEvent*e){if(AInputEvent_getType(e)==AINPUT_EVENT_TYPE_KEY){if(AKeyEvent_getKeyCode(e)==AKEYCODE_BACK){if(AKeyEvent_getAction(e)==AKEY_EVENT_ACTION_UP){if(stat(3)==1)key('P',1);else ANativeActivity_finish(a->activity);}return 1;}return 0;}
  int m=AMotionEvent_getAction(e),k=m&255,i=m>>8&255,n=AMotionEvent_getPointerCount(e);
#define TP(j,p) touch(AMotionEvent_getPointerId(e,j),p,AMotionEvent_getX(e,j)*sx,AMotionEvent_getY(e,j)*sy)
  if(k==0||k==5)TP(i,0);else if(k==1||k==6)TP(i,2);else for(int j=0;j<n;j++)TP(j,k==2?1:2);return 1;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
void android_main(struct android_app*a){app=a;a->onAppCmd=cmd;a->onInputEvent=input;ANativeActivity_setWindowFlags(a->activity,0x400|0x80,0);{char p[500];path(p);FILE*f=fopen(p,"rb");if(f){if(fread(save,1,sizeof save,f)!=sizeof save)save[0]=-1;fclose(f);}}
  double last=now(),cost=0;int n=0;for(;;){struct android_poll_source*s;int r;while((r=ALooper_pollOnce(ready?0:-1,0,0,(void**)&s))>=0||r==ALOOPER_POLL_CALLBACK){if(r>=0&&s)s->process(a,s);if(a->destroyRequested){sound(0);unsurface();return;}}
    if(!ready)continue;double t=now();float dt=t-last;last=t;frame(dt,W,H,H/420.f);play();cost+=now()-t;if(++n==600){LOG("%.2f ms of work a picture, %d draws, %d triangles",cost/n*1e3,stat(0),stat(1));n=0;cost=0;}if(!eglSwapBuffers(dp,sf)&&eglGetError()==EGL_CONTEXT_LOST){eglDestroyContext(dp,cx);cx=0;unsurface();if(a->window)surface();}}}
