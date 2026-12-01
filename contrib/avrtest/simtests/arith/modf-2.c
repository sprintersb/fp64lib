#include "base.h"

NI void test1 (L x)
{
    L i1, i2;
    L z1 = fp64_modf (x, &i1);
    L z2 = avrtest_modf_d64 (x, &i2);

    if (i1 != i2 || z1 != z2)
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

NI void test6 (L x)
{
    test2 (x);
    test2 (x - 1);
    test2 (x + 1);
}

int main (void)
{
    L one = V (1);
    L half = V (0.5);

    for (int i = -10; i <= 60; ++i)
    {
        L x = avrtest_ldexp_d64 (one, i);
        test6 (x);
        x = avrtest_add_d64 (x, half);
        test6 (x);
    }

    return 0;
}
