#define FUN acos

#include "func1.h"

NI void test2 (L x)
{
    atest1 (x);
    atest1 (x ^ L_m0);
}

int main (void)
{
    // atest1: compare fp64_FUN(x) against avrtest_FUN_d64(x)
    test2 (L_nan);
    test2 (L_pinf);

    atest1_ulp (L_p0, 1);
    atest1_ulp (L_m1, 1);
    atest1_ulp (L_p1, 1);
    atest1_ulp (L_m1 + 1, 1);
    atest1_ulp (L_p1 + 1, 1);

    return 0;
}
