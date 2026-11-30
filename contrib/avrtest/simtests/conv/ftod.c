#include "base.h"

NI void test1 (float x)
{
    L z1 = fp64_sd (x);
    L z2 = avrtest_ftod64 (x);
    if (! same (z1, z2))
    {
        printf ("\n%s (%.10g = %.6a)\n", "ftod", x, x);
        printf ("result: %+.16De = %+.13Da\n", z1, z1);
        printf ("expect: %+.16De = %+.13Da\n", z2, z2);

        if (!dont_exit)
            exit (66);
    }
}

NI void test2 (float x)
{
    test1 (x);
    test1 (-x);
}

static float bang (uint32_t u)
{
    float x;
    __builtin_memcpy (&x, &u, 4);
    return x;
}

int main (void)
{
    test2 (0);
    test2 (bang (0x7fe00000));
    test2 (bang (0x7fe00000 - 1));
    test2 (bang (0x7fe00000 + 1));

    for (int i = 0; i < 31; ++i)
    {
        float x1 = bang (1ul << i);
        float x2 = bang (255ul << i);
        test2 (x1);
        test2 (x2);
    }

    for (int i = 0; i < 1000; ++i)
    {
        float x = bang (avrtest_prand ());
        test2 (x);
    }

    return 0;
}
