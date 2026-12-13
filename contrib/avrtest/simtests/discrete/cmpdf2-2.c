#include "base.h"

extern int __cmpdf2 (L, L);

NI void test1 (L x, L y)
{
    int z1 = __cmpdf2 (x, y);
    int8_t z2 = avrtest_cmp_d64 (x, y);
    bool same = (z1 == z2) || (z2 == -128 && z1 == 1);
    if (! same)
        {
            printf ("\n%s (%+.16De, %+.16De)\n", "__cmpdf2", x, y);
            printf ("result: %d\n", z1);
            printf ("expect: %d\n", z2);
            if (! dont_exit)
                exit (88);
        }
}


NI void test2 (L x, L y)
{
    test1 (x, y);
    test1 (y, x);
}

NI void test8 (L x, L y)
{
    test1 (x, y);
    test1 (x, y ^ L_m0);
    test1 (x ^ L_m0, y);
    test1 (x ^ L_m0, y ^ L_m0);
}

NI void test72 (L x, L y)
{
    test8 (x, y);
    test8 (x, y + 1);
    test8 (x, y - 1);
    test8 (x + 1, y);
    test8 (x + 1, y + 1);
    test8 (x + 1, y - 1);
    test8 (x - 1, y);
    test8 (x - 1, y + 1);
    test8 (x - 1, y - 1);
}


int main (void)
{
    test8 (L_p0, L_p0);
    test8 (L_p0, L_p1);
    test8 (L_p0, L_pinf);
    test8 (L_p1, L_pinf);
    test8 (1, L_pinf);
    test8 (1, L_p0);

    for (int i = 0; i < 500; ++i)
    {
        L x = rand_u64 ();
        L y = rand_u64 ();

        test72 (x, y);
    }

    return 0;
}
