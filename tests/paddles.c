#define PADDLES_VIA_SL_SR
#define main launcher_main
#include "../source/main.c"
#undef main
int main(void){
 pitch=1280;pixels=screen;step=0;
 static u32 original[720*1280];
 static u32 base[720*1280];
 PadState pad=0;
 for(light=0;light<2;light++)for(int i=0;i<8;i++){
  mint=light?0xff767900u:0xffd7f261u;
  assert(!unpack(17*light+8+i,screen,sizeof screen));
  input[0]=0;details();memcpy(base,screen,sizeof screen);live(i,&pad);
  memcpy(original,screen,sizeof screen);
  for(int side=-1;side<=1;side+=2){
   memcpy(screen,base,sizeof screen);
   input[0]=side<0?HidNpadButton_AnySL:HidNpadButton_AnySR;
   live(i,&pad);
   int count=0;
   for(int n=0;n<1280*720;n++)if(screen[n]!=original[n]){
    if(i>=3 && n/1280>=562 && n/1280<592 && n%1280<340)continue;
    assert(abs(n%1280-(640+side*323))<=36 && abs(n/1280-402)<=42);
    count++;
   }
   assert(i<3?count==0:count>2000);
   if((i==3 && !light && side<0)||(i==5 && light && side>0))
    fwrite(screen,1,sizeof screen,stdout);
  }
 }
}
