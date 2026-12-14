#include <stdint.h>
typedef uint32_t u32;
typedef uint64_t u64;
typedef int Framebuffer,PadState;
typedef struct {int x,y;} HidAnalogStickState;
enum {HidNpadButton_A=1,HidNpadButton_B=2,HidNpadButton_L=64,HidNpadButton_R=128,HidNpadButton_Plus=1024,HidNpadButton_AnyUp=8192,HidNpadButton_AnyDown=32768};
static int step=-1;
#define SIM 1
#define armGetSystemTick() (step<0?0ULL:(u64)step*100000000/1)
#define armTicksToNs(x) (x)
static int input[160]={
 [21]=1,[23]=32768,[25]=32768,[27]=1,[29]=2048,[58]=512,[60]=1024,
 [62]=8,[64]=4,[65]=5,[66]=5,[67]=5,[68]=5,[69]=5,[70]=5,[71]=5,[72]=5,
 [75]=194,[77]=4,[79]=1,[81]=2048,[111]=512,[113]=1024,[115]=8,[117]=4,[118]=5,[119]=5,[120]=5,[121]=5,
 [123]=194,[125]=2,[127]=1024};
static u32 screen[1280*720];
#define R_FAILED(x) 0
#define padConfigureInput(a,b)
#define padInitializeDefault(a)
#define appletMainLoop() (++step<128)
#define padUpdate(a)
#define padGetButtonsDown(a) (input[step]&~(step?input[step-1]:0))
#define padGetButtons(a) input[step]
#define padIsConnected(a) 1
#define padGetStickPos(a,j) ((HidAnalogStickState){j*12451+(1-j)*803,-j*3932})
#define framebufferBegin(a,b) (*(b)=5120,screen)
#define framebufferClose(a)
static void check_frame(void);
static void framebufferEnd(Framebuffer *f){
 check_frame();
 if(step!=25&&step!=20&&step!=72&&step!=77&&step!=121&&step!=74&&step!=60&&step!=75)return;
 char path[64];sprintf(path,"build/frame%d.raw",step);
 FILE *file=fopen(path,"wb");if(!file){perror(path);exit(1);}fwrite(screen,1,sizeof screen,file);fclose(file);
}
#define HidNpadButton_AnySL ((1u<<24)|(1u<<26))
#define HidNpadButton_AnySR ((1u<<25)|(1u<<27))
