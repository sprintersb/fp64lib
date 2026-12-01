#include "base.h"

NI void test1 (L x)
{
    L i1, i2;
    L z1 = fp64_modf (x, &i1);
    L z2 = avrtest_modf_d64 (x, &i2);

    if (! same (i1, i2) || ! same (z1, z2))
    {
        printf ("\n%s (%+.16De)\n", "modf", x);
        printf ("result: %+.16De = %+.13Da\n", z1, z1);
        printf ("      : %+.16De = %+.13Da\n", i1, i1);
        printf ("expect: %+.16De = %+.13Da\n", z2, z2);
        printf ("      : %+.16De = %+.13Da\n", i2, i2);

        if (!dont_exit)
            exit (66);
    }
}

NI void test2 (L x)
{
    test1 (x);
    test1 (x ^ L_m0);
}

int main (void)
{
    test1 (L_nan);

    test2 (L_p0);
    test2 (L_ptiny);
    test2 (L_pbig);
    test2 (L_pinf);

    return 0;
}
