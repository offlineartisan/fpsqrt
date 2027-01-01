#include "fpsqrt.h"
#include <stdio.h>
extern uint32_t select_digit(uint32_t, uint32_t, uint32_t, uint32_t);
static int32_t checked(uint32_t x) {
    uint32_t q=(x&1)<<15,r=x>>1;
    for(uint32_t b=0x20000000;b>0x20;b>>=1) {
        uint32_t t=q+b;
        q=select_digit(q,t+b,r,t);
        r=select_digit(r,r-t,r,t)<<1;
    }
    return q>>7;
}
int main(void) {
    for(uint64_t j=0;j<=INT32_MAX;j+=4093)
        if(checked(j)!=sqrt_fx16_16_to_fx16_16(j)) return 1;
    puts("FFI digit comparison passed");
}
