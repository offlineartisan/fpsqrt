#include "fpsqrt.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 131072
static int32_t in[N],out[N];
int main(int argc, char **argv) {
    if(argc!=3)return 1;
    int mode=atoi(argv[1]),loops=atoi(argv[2]);
    uint32_t x=13;
    for(unsigned i=0;i<N;i++) {
        x^=x<<13; x^=x>>17; x^=x<<5;
        in[i]= mode==2 ? i : mode==3 ? i%1024 : x>>(1+mode);
    }
    clock_t a=clock();
    for(int r=0;r<loops;r++)
        for(unsigned i=0;i<N;i++)
            out[i]=(mode&1)?sqrt_i32_to_fx16_16(in[i]):sqrt_fx16_16_to_fx16_16(in[i]);
    double t=1e9*(clock()-a)/CLOCKS_PER_SEC/N/loops;
    for(unsigned i=0;i<N;i++){
        uint64_t q=(uint32_t)out[i], v=(uint64_t)in[i]<<((mode&1)?32:16);
        if(q*q>v || (q+1)*(q+1)<=v) return 2;
    }
    printf("%.8f\n",t);
}
