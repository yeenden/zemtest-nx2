#define main launcher_main
#include "../source/main.c"
#undef main
int main(void){
 pitch=1280;pixels=screen;
 if(unpack(0,background,sizeof background)||unpack(34,logo,sizeof logo))return 1;
 for(int i=0;i<132;i++){
  if(i<102)ink(i/30.f);
  else memcpy(screen,background,sizeof screen);
  if(i==101)assert(!memcmp(screen,background,sizeof screen));
  fwrite(screen,1,sizeof screen,stdout);
 }
}
