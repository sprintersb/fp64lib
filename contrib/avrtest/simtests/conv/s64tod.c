#include "base.h"

NI void test1 (int64_t x)
{
    L z1 = fp64_int64_to_float64 (x);
    L z2 = avrtest_s64tod64 (x);
    if (z1 != z2)
    {
        printf ("\n%s (%lld)\n", "s64tod", x);
        printf ("result: %+.16De = %+.13Da\n", z1, z1);
        printf ("expect: %+.16De = %+.13Da\n", z2, z2);

        if (!dont_exit)
            exit (66);
    }
}

int main (void)
{
    test1 (0);

    for (int i = 0; i < 63; ++i)
    {
        test1 (255LL << i);
        test1 ((-255ULL) << i);
    }

    return 0;
}
