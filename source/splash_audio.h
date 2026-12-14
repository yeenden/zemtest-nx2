#pragma once
#ifdef SIM
static int cuePlaying;
static void cue_start(void){cuePlaying=1;}
static void cue_stop(void){cuePlaying=0;}
#else
// sound.py writes a canonical stereo PCM WAV. Embed just its sample payload.
asm(".pushsection .rodata\n.balign 4096\nink_pcm:\n.incbin \"assets/ink.wav\",44\nink_end:\n.balign 4096\n.popsection");
extern const unsigned char ink_pcm[],ink_end[];
static AudioOutBuffer cue;
static int cuePlaying;
static void cue_stop(void){
 if(!cuePlaying)return;
 audoutStopAudioOut();
 audoutExit();
 cuePlaying=0;
}
static void cue_start(void){
 size_t size=(uintptr_t)ink_end-(uintptr_t)ink_pcm;
 if(size!=INTRO_MS*48u*4u || R_FAILED(audoutInitialize()))return;
 cue=(AudioOutBuffer){.buffer=(void*)ink_pcm,.buffer_size=(size+4095)&~(size_t)4095,.data_size=size};
 if(audoutGetSampleRate()!=48000 || audoutGetChannelCount()!=2 ||
    audoutGetPcmFormat()!=PcmFormat_Int16 ||
    R_FAILED(audoutAppendAudioOutBuffer(&cue)) || R_FAILED(audoutStartAudioOut())){
  audoutExit();
  return;
 }
 cuePlaying=1;
}
#endif
