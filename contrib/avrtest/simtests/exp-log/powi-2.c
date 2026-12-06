#include "base.h"

NI void test1 (L x, int nn, float rel_max)
{
    L z1 = fp64_powi (x, nn);
    L z2 = avrtest_powi_d64 (x, nn);

    if (same (z1, z2))
        return;

    L delta = avrtest_sub_d64 (z1, z2);

    if (avrtest_cmp_d64 (delta, 0) == 0)
        return;

    L rel = avrtest_div_d64 (delta, z2);
    rel = avrtest_fabs_d64 (rel);

    if (avrtest_cmp_d64 (rel, avrtest_ftod64 (rel_max)) > 0)
    {
        printf ("\n%s (%+.16De, %d) REL error %.3De exceeds %.3e\n",
                "powi", x, nn, rel, rel_max);
        printf ("result: %+.16De = %+.13Da\n", z1, z1);
        printf ("expect: %+.16De = %+.13Da\n", z2, z2);

        if (! dont_exit)
            exit (2);
    }
}

void many_tests (L x)
{
    float me = 2e-14;

    for (int nn = 0; nn <= 300; ++nn)
        test1 (x, nn, me);

    for (int nn = 1; nn <= 300; ++nn)
        test1 (x, -nn, me);
}

int main (void)
{
    many_tests (V (+1.75));
    many_tests (V (+1.0e+15));
    many_tests (V (-1.0e-15));

    return 0;
}
