#include "base.h"

NI void test1 (L x)
{
    int ex1, ex2;
    L z1 = fp64_frexp (x, &ex1);
    L z2 = avrtest_frexp_d64 (x, &ex2);
    if (ex1 != ex2 || ! same (z1, z2))
    {
        printf ("\n%s (%+.16De = %+.13Da)\n", "frexp", x, x);
        printf ("result: %+.16De = %+.13Da E %d\n", z1, z1, ex1);
        printf ("expect: %+.16De = %+.13Da E %d\n", z2, z2, ex2);

        if (!dont_exit)
            exit (82);
    }
}

NI void test2 (L x)
{
    test1 (x);
    test1 (x ^ L_m0);
}

int main (void)
{
    test2 (L_p0);
    test2 (L_pinf);
    test2 (L_pinf - 1);
    test2 (L_ptiny);

    for (int i = 0; i < 1000; ++i)
    {
        L x;
        do
            x = rand_u64 ();
        while (fp64_isNaN (x));

        test1 (x);
    }

    return 0;
}
