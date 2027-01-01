#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "fpsqrt.h"
int32_t orig_fx(int32_t);
int main(int argc,char **argv){
 unsigned start=argc>1?atoi(argv[1]):0,step=argc>2?atoi(argv[2]):4093;
 uint64_t count=0;
 for(uint64_t j=start;j<=INT32_MAX;j+=step){
    uint32_t i=j;
    uint64_t q=sqrt_fx16_16_to_fx16_16(i),sq=j<<16;
    if(q!=(uint64_t)orig_fx(i) || q*q>sq || (q+1)*(q+1)<=sq){
        fprintf(stderr,"mismatch %u\n",i);return 1;
    }
    count++;
 }
 printf("PASS %llu inputs from %u step %u\n",(unsigned long long)count,start,step);
}
