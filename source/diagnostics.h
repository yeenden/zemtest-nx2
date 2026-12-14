static int zone=10,light,rumbling;
static u64 now,stopAt,noticeUntil;
static const char *notice="";
#ifndef SIM
static HidVibrationDeviceHandle motors[2];
static int motorCount;
static int vibrate(PadState *pad,int on){
 if(on){
  u32 styles=padGetStyleSet(pad)&31;
  if(!styles)return 0;
  u32 style=padIsHandheld(pad)?HidNpadStyleTag_NpadHandheld:styles&-styles;
  motorCount=style>=8?1:2;
  if(R_FAILED(hidInitializeVibrationDevices(motors,motorCount,padIsHandheld(pad)?HidNpadIdType_Handheld:HidNpadIdType_No1,style)))return 0;
 }
 float amp=on?0.45f:0;
 HidVibrationValue values[2]={{amp,160,amp,320},{amp,160,amp,320}};
 return !R_FAILED(hidSendVibrationValues(motors,values,motorCount));
}
#else
static int vibrate(PadState *pad,int on){return 1;}
#endif
static struct {
 u64 sampleAt,start[16],duration[16],previous;
 double sum[2];
 int samples,done,history[6],length;
} state;
static const char *names[]={"A","B","X","Y","LS","RS","L","R","ZL","ZR","+","-","LEFT","UP","RIGHT","DOWN"};
static void measure(PadState *pad,u64 down){
 u64 keys=padGetButtons(pad)&65535;
 if(!padIsConnected(pad)){memset(&state,0,sizeof state);return;}
 if(down&256 && zone>0)zone--;
 if(down&512 && zone<40)zone++;
 if(down&1024){
  if(rumbling)vibrate(pad,0);
  rumbling=vibrate(pad,1);stopAt=now+400;
  notice=rumbling?"Pulse sent":"Unavailable";noticeUntil=now+1500;
 }
 if(down&2048){
  state.sampleAt=now+750;state.done=state.samples=0;
  state.sum[0]=state.sum[1]=0;
 }
 if(state.sampleAt && now>=state.sampleAt && !state.done){
  for(int j=0;j<2;j++){
   HidAnalogStickState v=padGetStickPos(pad,j);
   state.sum[j]+=hypot(v.x,v.y)/327.68;
  }
  state.samples++;
  if(now>=state.sampleAt+2000)state.done=state.samples>=10?1:-1;
 }
 for(int i=0;i<16;i++){
  u64 bit=1ULL<<i;
  if(keys&bit){
   if(!(state.previous&bit)){
    state.start[i]=now;
    memmove(state.history+1,state.history,5*sizeof(int));
    state.history[0]=i;if(state.length<6)state.length++;
   }
   state.duration[i]=now-state.start[i];
  }else if(state.previous&bit)state.duration[i]=now-state.start[i];
 }
 state.previous=keys;
}
static void details(void){
 char t[64];
 snprintf(t,sizeof t,"%d%%",zone);label(670,661,t);
 if(now<noticeUntil)label(836,34,notice);
 for(int j=0;j<2;j++){
  int x=152+976*j;
  if(zone){
   int r=(zone*82+50)/100;
   for(int a=-r;a<=r;a++)for(int b=-r;b<=r;b++)
    if(a*a+b*b<=r*r)pixels[(342+a)*pitch+x+b]=light?0xffcbddfbu:0xff364870u;
  }
  if(!state.sampleAt)snprintf(t,sizeof t,"Zone %d%%",zone);
  else if(now<state.sampleAt)strcpy(t,"Release sticks");
  else if(!state.done)strcpy(t,"Sampling...");
  else if(state.done<0)strcpy(t,"Retry");
  else {
   double avg=state.sum[j]/state.samples;
   snprintf(t,sizeof t,"%s %.1f%%",avg>zone?"Drift":"Within",avg);
  }
  label(x-7*strlen(t),473,t);
 }
 if(!state.length)label(380,566,"--");
 for(int i=0;i<state.length;i++){
  int id=state.history[i],x=401+i*87;
  const char *key=names[id];
  int width=strlen(key)>2?20:0;
  u32 old=mint;
  u32 fill=i==0?mint:light?0xff505050u:0xffeeeeeeu;
  for(int y=-20;y<=20;y++){
   int r=width+(int)sqrtf(400-y*y);
   for(int k=-r;k<=r;k++)pixels[(581+y)*pitch+x+k]=fill;
  }
  mint=light?0xffffffffu:0xff252525u;
  label(x-(13*(int)strlen(key)+3)/2,566,key);
  mint=old;
 }
 if(state.length){
  int id=state.history[0];
  for(int i=0;i<state.length;i++)if(state.previous&(1ULL<<state.history[i])){id=state.history[i];break;}
  snprintf(t,sizeof t,"%s %.3fs",names[id],fmin(9999.999,state.duration[id]*.001));
  label(972,562,t);
 }else label(972,562,"--");
}
