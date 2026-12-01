#include "base.h"

NI void test1 (L x, int32_t z2)
{
    int32_t z1 = fp64_to_int32 (x);
    if (z1 != z2)
    {
        printf ("\n%s (%.16Df)\n", "tos32", x);
        printf ("result: %ld\n", z1);
        printf ("expect: %ld\n", z2);

        if (!dont_exit)
            exit (66);
    }
}

int main (void)
{
    test1 (0, 0);
    test1 (1, 0);
    test1 (V(+1), 1);
    test1 (V(+1) - 1, 0);
    test1 (V(+1) + 1, 1);

    test1 (V(+0.5), 0);
    test1 (V(+0.5) - 1, 0);
    test1 (V(+0.5) + 1, 0);

    test1 (V(-0.5), 0);
    test1 (V(-0.5) - 1, 0);
    test1 (V(-0.5) + 1, 0);

    test1 (V(-1), -1);
    test1 (V(-1) - 1, -0);
    test1 (V(-1) + 1, -1);

    test1 (V(2147483647), INT32_MAX);
    test1 (V(2147483647) - 1, INT32_MAX - 1);
    test1 (V(2147483648) - 1, INT32_MAX);

    test1 (V(-2147483647), INT32_MIN + 1);
    test1 (V(-2147483648), INT32_MIN);
    test1 (V(-2147483648) - 1, INT32_MIN + 1);
    test1 (V(-2147483649) - 1, INT32_MIN);

    L x0 = V(-2147483648);
    L x1 = V(+2147483647);

    for (int i = 0; i < 1000; ++i)
    {
        char s[50];
        L x = avrtest_prand_d64 (x0, x1);
        L t = avrtest_trunc_d64 (x);
        avrtest_sprintf (s, "%.0Df", t);
        int32_t n = avrtest_strtol (s, NULL, 10);

        test1 (x, n);
    }

    return 0;
}
