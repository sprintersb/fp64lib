#include "base.h"

NI bool samef (float x, float y)
{
    uint32_t ux, uy;
    __asm ("" : "=r" (ux) : "0" (x));
    __asm ("" : "=r" (uy) : "0" (y));
    bool nanx = (ux << 1) > 0xff000000;
    bool nany = (uy << 1) > 0xff000000;
    return nanx + nany == 2 || ux == uy;
}

NI void test1 (L x)
{
    float z1 = fp64_ds (x);
    float z2 = avrtest_d64tof (x);

    if (! samef (z1, z2))
    {
        printf ("\n%s (%+.16De)\n", "dtof", x);
        printf ("result: %+.8e = %+.6a\n", z1, z1);
        printf ("expect: %+.8e = %+.6a\n", z2, z2);

        if (!dont_exit)
            exit (55);
    }
}

NI void test2 (L x)
{
    test1 (x);
    test1 (x ^ L_m0);
}

NI void test1_ulp (L x, uint16_t max_ulp)
{
    float z1 = fp64_ds (x);
    float z2 = avrtest_d64tof (x);
    float ulp = avrtest_ulpf (z1, z2);
    ulp = avrtest_fabsf (ulp);

    if (ulp > avrtest_u32tof (max_ulp))
    {
        printf ("\n%s (%+.16De) ULPs %.1f exceeds %u\n",
                "dtof", x, ulp, max_ulp);
        printf ("result: %+.8e = %+.6a\n", z1, z1);
        printf ("expect: %+.8e = %+.6a\n", z2, z2);

        if (! dont_exit)
            exit (55);
    }
}

int main (void)
{
    test1 (L_nan);

    test2 (L_p0);
    test2 (L_pinf);

    for (int i = 0; i < 500; ++i)
    {
        L x;
        do
            x = rand_u64 ();
        while (fp64_isnan (x));

        test1_ulp (x, 1);
    }
    return 0;
}
