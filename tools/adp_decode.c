/* Kao tadp: native 0x4068b0 IMA decoder, planar channels, low nibble first.
 * Header/channels/rate verified against 0x4066f0, 0x4065d0, 0x406b00.
 * Portable C99 converter, no external libraries. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int steps[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
static const int indices[8]={-1,-1,-1,-1,2,4,6,8};
static uint32_t u32(const uint8_t*b){return b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;}
static void w16(FILE*f,uint16_t x){fputc(x&255,f);fputc(x>>8,f);}
static void w32(FILE*f,uint32_t x){w16(f,x&65535);w16(f,x>>16);}
static int decode(int nib,int *sample,int *index){int step=steps[*index];int delta=step>>3;if(nib&1)delta+=step>>2;if(nib&2)delta+=step>>1;if(nib&4)delta+=step;*sample+=(nib&8)?-delta:delta;if(*sample>32767)*sample=32767;if(*sample<-32768)*sample=-32768;*index+=indices[nib&7];if(*index<0)*index=0;if(*index>88)*index=88;return *sample;}
int main(int argc,char**argv){if(argc!=3){fprintf(stderr,"Usage: adp_decode input.adp output.wav\n");return 2;}FILE*f=fopen(argv[1],"rb");if(!f)return 3;fseek(f,0,SEEK_END);long length=ftell(f);rewind(f);if(length<8)return 4;uint8_t*d=malloc((size_t)length);if(!d||fread(d,1,(size_t)length,f)!=(size_t)length)return 5;fclose(f);uint32_t n=u32(d+4);if(memcmp(d,"tadp",4)||!n||length!=8+(long)n*2)return 6;f=fopen(argv[2],"wb");if(!f)return 7;fwrite("RIFF",1,4,f);w32(f,36+n*8);fwrite("WAVEfmt ",1,8,f);w32(f,16);w16(f,1);w16(f,2);w32(f,44100);w32(f,176400);w16(f,4);w16(f,16);fwrite("data",1,4,f);w32(f,n*8);int smp[2]={0,0},idx[2]={0,0};for(uint32_t i=0;i<n*2;i++){for(int c=0;c<2;c++){int b=d[8+c*n+i/2];int nib=(i&1)?b>>4:b&15;w16(f,(uint16_t)decode(nib,&smp[c],&idx[c]));}}free(d);return fclose(f)?8:0;}
