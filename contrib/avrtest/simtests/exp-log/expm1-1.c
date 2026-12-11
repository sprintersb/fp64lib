// Test specific values against AVRtest's and abort on mismatch.

#define FUN expm1

#include "func1.h"

NI void test2 (L x)
{
    atest1 (x);
    atest1 (x ^ L_m0);
}

int main (void)
{
    // expm1 requires MPFR >= 2.1
    if (avrtest_can_mpfr () < 2010)
        return AVRTEST_EXIT_NO_MPFR;

    // atest1: compare fp64_FUN(x) against avrtest_FUN_d64(x)
    test2 (L_nan);
    test2 (L_pinf);
    test2 (L_p0);

    return 0;
}
