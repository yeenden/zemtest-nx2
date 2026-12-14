#define INTRO_MS 3400
#define RGB(c) (0xff000000u | (((c)&255u)<<16) | ((c)&0xff00u) | ((c)>>16))
static u32 logo[480][600];
// Smooth unions in a quarter-resolution distance field give the paint
// a continuous meniscus even as thin streams pinch off into droplets.
typedef float Field[181][321];
static Field teal,coral,drain;
static float sat(float x){return fminf(1,fmaxf(0,x));}
static float ease(float x){x=sat(x);return x*x*(3-2*x);}
static float join(float a,float b,float k){
 float h=fmaxf(0,k-fabsf(a-b));return fmaxf(a,b)+h*h*.25f/k;
}
static void bead(Field f,float x,float y,float r){
 if(r<1)return;
 float k=fminf(23,r*.65f),m=r+k+10;
 int x1=fmaxf(0,(x-m)/4),x2=fminf(320,(x+m)/4+1);
 int y1=fmaxf(0,(y-m)/4),y2=fminf(180,(y+m)/4+1);
 for(int j=y1;j<=y2;j++){
  float h=r*r-(j*4-y)*(j*4-y);
  for(int i=x1;i<=x2;i++){
   float d=(h-(i*4-x)*(i*4-x))/(2*r);
   f[j][i]=join(f[j][i],d,k);
  }
 }
}
// Two cubic strokes, each with a heavy base, narrow neck and rounded lip.
static void pour(Field f,int reverse,float t){
 float u=ease((t-.08f)/1.12f), swell=ease((t-1.22f)/.89f);
 if(u<=0)return;
 float x=0,y=0;
 for(int i=0;i<=40;i++){
  float s=u*i/40.f,q=1-s;
  x=-240*q*q*q+3*190*q*q*s+3*306*q*s*s+655*s*s*s;
  y=882*q*q*q+3*725*q*q*s+3*222*q*s*s+337*s*s*s;
  float radius=24+230*q*q+17*sinf(7*s)+swell*(375-130*s);
  bead(f,reverse?1280-x:x,reverse?720-y:y,radius);
 }
 bead(f,reverse?1280-x:x,reverse?720-y:y,37+33*u+355*swell);
 // A pair of smaller drops travels just ahead of the main stroke.
 if(u>.12f&&u<1){
  float amount=ease((u-.12f)*5)*ease((1-u)*4);
  float ax=x+114,ay=y-85*(1-u)-43;
  bead(f,reverse?1280-ax:ax,reverse?720-ay:ay,17*amount);
  ax+=43;ay-=26;
  bead(f,reverse?1280-ax:ax,reverse?720-ay:ay,7*amount);
 }
 // The two pressure fronts fan out away from the collision.
 float p=ease((t-1.04f)/.69f);
 if(p<=0)return;
 for(int i=0;i<=25;i++){
  float s=p*i/25.f;
  float a=605-470*s+194*s*s,b=347-736*s+335*s*s;
  float r=47-40*s+240*swell*swell;
  bead(f,reverse?1280-a:a,reverse?720-b:b,r);
 }
 bead(f,reverse?1280-(605-470*p+194*p*p):605-470*p+194*p*p,
      reverse?720-(347-736*p+335*p*p):347-736*p+335*p*p,32+144*swell);
 bead(f,reverse?1260:20,reverse?700:20,420*swell);
}
static void spray(Field f,int rev,float t){
 static const float drops[][5]={
  {0,-405,-537,34,1},{.065f,-533,-441,14,.9f},{.035f,-315,-622,13,.96f},
  {.1f,-695,-152,28,.9f},{.14f,-740,-112,10,.93f},{.13f,111,-663,21,.81f},
  {.16f,216,-574,9,.85f},{.02f,-660,-346,8,.88f}};
 for(int i=0;i<8;i++){
  const float *d=drops[i];float u=t-1.005f-d[0];
  if(u<=0||u>d[4])continue;
  float x=617+d[1]*u*1.47f,y=323+d[2]*u*1.49f+345*u*u;
  bead(f,rev?1280-x:x,rev?720-y:y,d[3]*ease((d[4]-u)*7));
 }
}
static float surface(float t,int i){
 float front=935-1240*ease((t-2.01f)/1.31f);
 return front+58*sinf(i*.031f+t*2)+21*cosf(i*.087f-t*3)+.43f*(150-i);
}
static void fields(float t){
 for(int i=0;i<=320;i++){
  float lip=surface(t,i);
  for(int j=0;j<=180;j++){
   teal[j][i]=coral[j][i]=-100;
   drain[j][i]=lip-4*j;
  }
 }
 pour(teal,0,t);pour(coral,1,t-.08f);
 spray(teal,0,t);spray(coral,1,t-.08f);
 // Hanging paint stretches and separates under gravity as the picker appears.
 static const int rivulets[][3]={{55,91,18},{189,215,39},{268,122,14},{456,157,31},{614,85,15},{729,218,48},{841,128,19},{1060,183,37},{1190,127,15}};
 if(t>2.1f)for(int n=0;n<9;n++){
  int x=rivulets[n][0],r=rivulets[n][2];
  float release=2.63f+.027f*(n%4)+.012f*n;
  float dt=t-release, u=ease((dt+.33f)/.33f);
  float y=surface(t,x/4);
  float tip=surface(release,x/4)+rivulets[n][1]*.53f;
  float end=dt<0?y*(1-u)+tip*u:tip+230*dt+3150*dt*dt;
  float neck=1-ease((dt+.11f)/.15f);
  if(neck*r>4)for(int j=0;j<=52;j++){
   float s=j/52.f;
   bead(drain,x+7*s,y+s*(end-y),r*(.44f+.82f*(1-s))*neck);
  }
  bead(drain,x+7,end,r*(1-.32f*u));
 }
}
static inline float sampleField(Field f,int x,int y){
 int i=x>>2,j=y>>2;float a=(x&3)*.25f,b=(y&3)*.25f;
 return (1-b)*((1-a)*f[j][i]+a*f[j][i+1])+b*((1-a)*f[j+1][i]+a*f[j+1][i+1]);
}
static u32 mixInk(u32 a,u32 b,float v){
 if(v<=0)return a;if(v>=1)return b;
 unsigned k=v*256,l=256-k;
 return 0xff000000u|((((a&0xff00ff)*l+(b&0xff00ff)*k)>>8)&0xff00ff)|((((a&0xff00)*l+(b&0xff00)*k)>>8)&0xff00);
}
static void ink(float t){
 fields(t);
 const u32 dark=RGB(0x0d1020);
 float fade=1-ease((t-1.17f)/.24f);
 int wave[600];
 for(int i=0;i<600;i++)wave[i]=370-312*ease(t/1.06f)+12*sinf(.034f*i+8*t)+4*cosf(.063f*i-7*t);
 float blend=ease((t-1.37f)/.25f);
 for(int y=0;y<720;y++){
  float seam=638+156*sinf(.0078f*y+2.4f*t)+41*sinf(.014f*y+1.52f*t);
  seam+=(676-seam)*ease((t-2.36f)/.33f);
  u32 *row=pixels+y*pitch;
  for(int x=0;x<1280;x++){
   float cut=-sampleField(drain,x,y);
   if(cut>1){row[x]=background[y][x];continue;}
   float a=sampleField(teal,x,y),b=sampleField(coral,x,y);
   float dist=join(a,b,26);
   u32 c=dark;
   if(dist>-1){
    float side=(a-b)*(1-blend)+blend*(seam-x);

    float rim=fminf(dist,-cut);
    int blue=side>0;
    c=blue?RGB(0x00d6cb):RGB(0xff4361);
    if(rim<7){
     float slope=(blue?teal:coral)[y/4+1][x/4]-(blue?teal:coral)[y/4][x/4];
     if(-cut<dist)slope=3;
     c=mixInk(c,slope>0?(blue?RGB(0x98fff0):RGB(0xffad92)):(blue?RGB(0x008caa):RGB(0xc11852)),sat((7-rim)*.27f)*sat(fabsf(slope)*.3f));
    }
    if(fabsf(side)<7)c=mixInk(c,RGB(0x582259),sat((7-fabsf(side))*.22f));
    c=mixInk(dark,c,dist+.5f);
   }
   if(fade>0&&x>=350&&x<950&&y>=120&&y<600){
    int sx=x-350,sy=y-120;u32 m=logo[sy][sx];
    if(m>>24){
     int z=sy-wave[sx];
     u32 fill=z<0?RGB(0x192638):z<6?RGB(0xb1fff2):RGB(0x00adac);
     c=mixInk(c,(m&255)>100?RGB(0xffffff):fill,fade*(m>>24)/255.f);
    }
   }
   row[x]=mixInk(c,background[y][x],cut+.5f);
  }
 }
}
