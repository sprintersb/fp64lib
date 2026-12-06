#include "base.h"

NI void test1 (L x, int nn)
{
    L z1 = fp64_powi (x, nn);
    L z2 = avrtest_powi_d64 (x, nn);

    if (same (z1, z2))
        return;

    printf ("\n%s (%+.16De, %d)\n",
            "powi", x, nn);
    printf ("result: %+.16De = %+.13Da\n", z1, z1);
    printf ("expect: %+.16De = %+.13Da\n", z2, z2);

    if (! dont_exit)
        exit (2);
}

NI void test4 (L x, int nn)
{
    test1 (x, +nn);
    test1 (x, -nn);
    test1 (x ^ L_m0, +nn);
    test1 (x ^ L_m0, -nn);
}

int main (void)
{
    test4 (L_pinf, 0);
    test4 (L_pinf, 1);
    test4 (L_pinf, 10);

    test4 (L_p0, 0);
    test4 (L_p0, 1);
    test4 (L_p0, 10);

    test4 (L_p1, 0);
    test4 (L_p1, 1);
    test4 (L_p1, 10);

    return 0;
}
