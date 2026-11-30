#include "base.h"

NI void test1 (uint32_t x)
{
    L z1 = fp64_uint32_to_float64 (x);
    L z2 = avrtest_u32tod64 (x);
    if (z1 != z2)
    {
        printf ("\n%s (%lu)\n", "u32tod", x);
        printf ("result: %+.16De = %+.13Da\n", z1, z1);
        printf ("expect: %+.16De = %+.13Da\n", z2, z2);

        if (!dont_exit)
            exit (66);
    }
}

NI void test2 (uint32_t x)
{
    test1 (x);
    test1 (-x);
}

int main (void)
{
    test2 (0);
    test2 (1);

    for (int i = 0; i < 31; ++i)
    {
        test2 (255UL << i);
    }

    return 0;
}
