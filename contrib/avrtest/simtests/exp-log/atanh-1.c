#define FUN atanh

#include "func1.h"

NI void test2 (L x)
{
    atest1 (x);
    atest1 (x ^ L_m0);
}

int main (void)
{
    // atest1: compare fp64_FUN(x) against avrtest_FUN_d64(x)
    atest1 (L_nan);
    atest1 (L_pinf);
    atest1 (L_p0);
    atest1 (L_p1);
    atest1 (L_p1 + 1);

    return 0;
}
