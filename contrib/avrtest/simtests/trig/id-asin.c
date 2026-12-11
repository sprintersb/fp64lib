#include "base.h"

NI void test_sin_asin (L x, float max_rel_err)
{
    L z1 = fp64_sin (fp64_asin (x));

    atest1_rel_name (x, z1, x, max_rel_err, "sin o asin");
}

int main (void)
{
    L x0 = V (-1);
    L x1 = V (+1);
    float max_rel_err = 2.5e-16;

    for (int i = 0; i < 1000; ++i)
    {
        L x = avrtest_prand_d64 (x0, x1);
        test_sin_asin (x, max_rel_err);
    }

    return 0;
}
