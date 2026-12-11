// Test specific values against AVRtest's and abort on mismatch.

#define FUN tanpi

#include "func1.h"

NI void test2 (L x)
{
    atest1 (x);
    atest1 (x ^ L_m0);
}

int main (void)
{
    // sinpi etc require MPFR >= 4.2
    if (avrtest_can_mpfr () < 4020)
        return AVRTEST_EXIT_NO_MPFR;

    test2 (L_nan);
    test2 (L_pinf);
    test2 (L_p0);

    for (int n = -20; n <= 20; ++n)
    {
        L x = avrtest_ldexp_d64 (avrtest_s32tod64 (n), -1);
        atest1_rel (x, 0.0f);
    }

    return 0;
}
