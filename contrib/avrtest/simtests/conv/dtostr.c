#include "base.h"

NI void test1 (L x)
{
    char *end;
    const char *str = fp64_to_string (x, 15, 0);
    L z1 = avrtest_strtod64 (str, &end);

    if (z1 != x || *end)
    {
        printf ("\n%s (%.16Df)\n", "to_string", x);
        printf ("result: \"%s\" = %.16Df = %.13Da\n", str, z1, z1);
        printf ("expect: %.16Df = %.13Da\n", x, x);

        if (! dont_exit)
            exit (77);
    }
}

NI void test1_ulp (L x, uint16_t ulp_max)
{
    char *end;
    const char *str = fp64_to_string (x, 15, 0);
    L z1 = avrtest_strtod64 (str, &end);

    L ulp = avrtest_ulp_d64 (z1, x);
    ulp = avrtest_fabs_d64 (ulp);

    if (avrtest_cmp_d64 (ulp, avrtest_u32tod64 (ulp_max)) > 0)
    {
        printf ("\n%s (%.16Df) ULPs %Df exceeds %u ULPs\n",
                "to_string", x, ulp, (int) ulp_max);
        printf ("result: \"%s\" = %.16Df = %.13Da\n", str, z1, z1);
        printf ("expect: %.16Df = %.13Da\n", x, x);

        if (! dont_exit)
            exit (88);
    }
}

NI void test2 (L x)
{
    test1 (x);
    test1 (x ^ L_m0);
}

NI void test2_ulp (L x, uint16_t ulp_max)
{
    test1_ulp (x,  ulp_max);
    test1_ulp (x ^ L_m0,  ulp_max);
}

int main (void)
{
    test2 (V (0));
    test2 (V (1));
    test2 (V (inf));

    for (int i = 0; i < 100; ++i)
    {
        L x = avrtest_s32tod64 (i);
        for (int ex = -6; ex <= 6; ++ex)
        {
            L xx = avrtest_ldexp_d64 (x, ex);
            test2 (xx);
        }
    }

    L x = V (1);
    L _10 = V (10);
    for (int i = 1; i <= 24; ++i)
    {
        // FIXME: This breaks for 1E25.  It's unclear if that's a genuine
        //        bug or a limitation of the implementation.
        x = avrtest_mul_d64 (x, _10);
        test2 (x);
    }

    for (int i = 25; i <= 87; ++i)
    {
        x = avrtest_mul_d64 (x, _10);
        test2_ulp (x, 2);
    }

    x = V (1);
    for (int i = 1; i <= 34; ++i)
    {
        x = avrtest_div_d64 (x, _10);
        test2_ulp (x, 2);
    }

    return 0;
}
