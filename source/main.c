#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <switch.h>
#ifdef GL_BUILD
#include <EGL/egl.h>
#include <GLES3/gl3.h>

typedef struct {
    EGLDisplay display;
    EGLContext context;
    EGLSurface surface;
} Window;
static void fail(const char *what)
{
    printf("%s failed: EGL error 0x%x\n", what, eglGetError());
    exit(1);
}

static void create_window(Window *w)
{
    w->display = eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if (!eglInitialize(w->display, NULL, NULL))
        fail("eglInitialize");

    eglBindAPI(EGL_OPENGL_ES_API);

    const EGLint config_attributes[] = {
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_NONE
    };

    EGLConfig config;
    EGLint count;

    if (!eglChooseConfig(w->display, config_attributes,
                         &config, 1, &count) || count == 0)
        fail("eglChooseConfig");

    w->surface = eglCreateWindowSurface(
        w->display, config, nwindowGetDefault(), NULL);

    if (w->surface == EGL_NO_SURFACE)
        fail("eglCreateWindowSurface");

    const EGLint context_attributes[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_NONE
    };

    w->context = eglCreateContext(
        w->display, config, EGL_NO_CONTEXT, context_attributes);

    if (w->context == EGL_NO_CONTEXT)
        fail("eglCreateContext");

    if (!eglMakeCurrent(w->display, w->surface,
                        w->surface, w->context))
        fail("eglMakeCurrent");
}

static GLuint compile_shader(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        printf("Shader error: %s\n", log);
        exit(1);
    }

    return shader;
}

static Window window;
static int setup(void){
 create_window(&window);
 GLuint p=glCreateProgram();
 glAttachShader(p,compile_shader(GL_VERTEX_SHADER,"#version 300 es\nout vec2 uv; void main(){vec2 q=vec2((gl_VertexID<<1)&2,gl_VertexID&2);uv=vec2(q.x,1.-q.y);gl_Position=vec4(q*2.-1.,0,1);}"));
 glAttachShader(p,compile_shader(GL_FRAGMENT_SHADER,"#version 300 es\nprecision highp float; in vec2 uv; uniform sampler2D tex;out vec4 color;void main(){color=texture(tex,uv);}"));
 glLinkProgram(p);GLint ok;glGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok)return 1;
 glUseProgram(p);GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
 glTexStorage2D(GL_TEXTURE_2D,1,GL_RGBA8,1280,720);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 return 0;
}
static u32 frame[720][1280];
#else
static Framebuffer fb;
static int setup(void){
 return R_FAILED(framebufferCreate(&fb,nwindowGetDefault(),1280,720,PIXEL_FORMAT_RGBA_8888,2))||R_FAILED(framebufferMakeLinear(&fb));
}
#endif
#include <zlib.h>
#include "art.h"
asm(".pushsection .rodata\nart_data:\n.incbin \"art.bin\"\n.popsection");
extern const unsigned char art_data[];
static u32 background[720][1280],*pixels;
static int pitch;
static u32 mint;
static void label(int x,int y,const char *s){
 for(;*s;s++,x+=13)for(int j=0;j<30;j++)for(int i=0;i<16;i++){
  int a=atlas[j*1536+(*s-32)*16+i];
  unsigned char *p=(unsigned char*)&pixels[(y+j)*pitch+x+i];
  for(int k=0;k<3;k++)p[k]=(p[k]*(255-a)+((mint>>(k*8))&255)*a)/255;
 }
}
static void ring(int x,int y,int r){
 for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
  int d=i*i+j*j;if(d<=r*r && d>=(r-4)*(r-4))pixels[(y+j)*pitch+x+i]=mint;
 }
}
#include "diagnostics.h"
// Tint only the antialiased foreground of the detached button glyph.
static void shoulder(int skin,int key){
 int cx=640+(key%2?323:-323);
 int cy=skin>=3?(key>=8?235:303):(key>=8?302:376);
 for(int y=cy-27;y<=cy+27;y++)for(int x=cx-27;x<=cx+27;x++){
  u32 *p=pixels+y*pitch+x;
  int shade=*p&255,base=light?247:45;
  int amount=light?base-shade:shade-base;
  if(amount<=0)continue;
  int scale=light?206:205;
  if(amount>scale)amount=scale;
  u32 out=0xff000000u;
  for(int k=0;k<3;k++){
   int channel=(mint>>(8*k))&255;
   out|=(u32)(base+(channel-base)*amount/scale)<<(8*k);
  }
  *p=out;
 }
}
// Only enable for a controller profile that explicitly routes paddles to SL/SR.
#ifdef PADDLES_VIA_SL_SR
static void rear_fill(int side){
 for(int r=1;r<84;r++){
  int y=360+r;
  for(int dx=paddle[r][0]+1;dx<paddle[r][1];dx++){
   int x=640+side*(323+dx);
   u32 *p=pixels+y*pitch+x;
   int v=*p&255;
   if(light)v=255-v;
   int weight=v<76?0:(v>212?255:(v-76)*255/136);
   *p=0xff000000u | ((118+137*weight/255)<<16) | ((121+134*weight/255)<<8) | weight;
  }
 }
}
#endif
static void live(int skin,PadState *pad){
 int joy=skin==1||skin==2;
 u64 keys=padGetButtons(pad);
#ifdef PADDLES_VIA_SL_SR
 if(skin>=3){
  if(keys&HidNpadButton_AnySL)rear_fill(-1);
  if(keys&HidNpadButton_AnySR)rear_fill(1);
 }
#endif
 for(int j=0;j<2;j++){
  HidAnalogStickState v=padGetStickPos(pad,j);
  int x=640+(j?1:-1)*(joy?104:(!j&&skin<6)?140:78);
  int y=j?(joy?390:356):(skin>=6?356:287);
  ring(152+j*976+v.x*78/32768,342-v.y*78/32768,7);
  ring(x+v.x*22/32768,y-v.y*22/32768,4);
  if(keys&(16<<j))ring(x,y,34);
  char t[24];snprintf(t,sizeof t,"X%+4d  Y%+4d",(int)round(v.x/327.68),(int)round(v.y/327.68));
  label(74+976*j,440,t);
 }

 int dx[]={1,0,0,-1,-1,0,1,0},dy[]={0,1,-1,0,0,-1,0,1};
 char t[24]="";int count=0;
 for(int i=0;i<16;i++)if(keys&(1ULL<<i)){
  if(count<3){if(count)strcat(t," ");strcat(t,names[i]);}count++;
  int s=i%2?1:-1;
  if(i<4)ring((joy?744:780)+32*dx[i],287+32*dy[i],19);
  else if(i>=12)ring((joy?536:skin>=6?500:562)+29*dx[i-8],(skin>=6?287:joy?390:356)+29*dy[i-8],16);
  else if(i>=10)ring(640-s*(joy?64:54),joy?231:235,16);
  else if(i>=6)shoulder(skin,i);
 }
#ifdef PADDLES_VIA_SL_SR
 if(skin>=3)for(int side=0;side<2;side++){
  if(!(keys&(side?HidNpadButton_AnySR:HidNpadButton_AnySL)))continue;
  if(count<3){if(count)strcat(t," ");strcat(t,skin==3?(side?"GR":"GL"):(side?"P1":"P2"));}
  count++;
 }
#endif
 if(count>3||strlen(t)>17)snprintf(t,sizeof t,"%d HELD",count);
 label(65,562,!padIsConnected(pad)?"OFFLINE":count?t:"IDLE");
}
static int unpack(int n,void *dst,uLong size){
 return uncompress(dst,&size,art_data+assets[n][0],assets[n][1])!=Z_OK;
}
#include "ink.h"
int main(void){
 if(setup())return 1;
 padConfigureInput(1,HidNpadStyleSet_NpadStandard);
 PadState pad;padInitializeDefault(&pad);
 int home=0,skin=0,test=0,last=-1;
 const u64 back=HidNpadButton_L|HidNpadButton_R|HidNpadButton_B;
 u64 boot=armGetSystemTick();
 int splash=1;
 if(unpack(34,logo,sizeof logo))return 2;
 while(appletMainLoop()){
  now=armTicksToNs(armGetSystemTick()-boot)/1000000;
  padUpdate(&pad);u64 down=padGetButtonsDown(&pad);
  if(now>=INTRO_MS)splash=0;
  if(splash && (down&65535)){splash=0;down=0;}
  if(splash)down=0;
  if(!test && (down&4))light=!light;
  mint=light?0xff767900u:0xffd7f261u;
  if(home){
   if(down&HidNpadButton_Plus)break;
   if(down&HidNpadButton_A)home=0;
  }else if(test){
   if((padGetButtons(&pad)&back)==back)test=0;
  }else if(down&HidNpadButton_B)home=1;
  else if(down&HidNpadButton_A)test=1;
  else if(down&HidNpadButton_AnyDown)skin=(skin+1)%8;
  else if(down&HidNpadButton_AnyUp)skin=(skin+7)%8;
  if(rumbling && (now>=stopAt || !test || !padIsConnected(&pad))){
   vibrate(&pad,0);rumbling=0;
  }
  if(!test){memset(&state,0,sizeof state);noticeUntil=0;}
  int page=light*17+(home?16:skin+test*8);
  if(page!=last){
   if(unpack(page,background,sizeof background))return 2;
   last=page;
  }
#ifdef GL_BUILD
  pixels=frame[0];pitch=1280;
#else
  u32 stride;pixels=framebufferBegin(&fb,&stride);if(!pixels)break;pitch=stride/4;
#endif
  if(splash)ink(now*.001f);
  else for(int y=0;y<720;y++)memcpy(pixels+y*pitch,background[y],5120);
  if(test){measure(&pad,down);details();live(skin,&pad);}
#ifdef GL_BUILD
  glTexSubImage2D(GL_TEXTURE_2D,0,0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
  glDrawArrays(GL_TRIANGLES,0,3);eglSwapBuffers(window.display,window.surface);
#else
  framebufferEnd(&fb);
#endif
 }
 if(rumbling)vibrate(&pad,0);
#ifdef GL_BUILD
 eglMakeCurrent(window.display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
 eglDestroyContext(window.display,window.context);eglDestroySurface(window.display,window.surface);eglTerminate(window.display);
#else
 framebufferClose(&fb);
#endif
 return 0;
}
#ifdef SIM
#include <assert.h>
static void check_frame(void){
 if(step==21)assert(!memcmp(screen,background,sizeof screen));
 if(step==57){
  assert(state.done==1 && state.samples>=20);
  assert(state.sum[0]/state.samples<zone && state.sum[1]/state.samples>zone);
 }
 if(step==60)assert(rumbling && zone==11);
 if(step==72)assert(!rumbling && state.duration[0]==700 && state.history[0]==0 && state.length==6);
 if(step==74)assert(state.duration[0]==800);
 if(step==75)assert(!state.length);
 if(step==121)assert(light && zone==12 && state.done && state.duration[0]==300);
}
#endif
