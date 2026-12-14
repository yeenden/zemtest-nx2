#define main launcher_main
#include "../source/main.c"
#undef main
int main(void){
 static u32 idle[720*1280];
 pitch=1280;pixels=screen;
 for(light=0;light<2;light++)for(int skin=0;skin<8;skin++){
  mint=light?0xff767900u:0xffd7f261u;
  assert(!unpack(17*light+8+skin,idle,sizeof idle));
  for(int key=6;key<=9;key++){
   memcpy(screen,idle,sizeof screen);
   shoulder(skin,key);
   int count=0;
   int x=(key&1)?963:317;
   int y=skin<3?(key>=8?302:376):(key>=8?235:303);
   for(int n=0;n<1280*720;n++)if(screen[n]!=idle[n]){
    int dx=n%1280-x,dy=n/1280-y;
    assert(dx*dx+dy*dy<=31*31);
    count++;
   }
   assert(count>1600);
  }
 }
}
