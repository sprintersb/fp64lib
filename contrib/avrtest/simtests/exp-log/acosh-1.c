// Test specific values against AVRtest's and abort on mismatch.

#define FUN acosh

#include "func1.h"

int main (void)
{
    // atest1: compare fp64_FUN(x) against avrtest_FUN_d64(x)
    atest1 (L_nan);
    atest1 (L_nan ^ L_m0);
    atest1 (L_pinf);
    atest1 (L_minf);
    atest1 (L_p1);
    atest1 (L_p1);

    return 0;
}
