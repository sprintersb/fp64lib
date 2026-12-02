#define FUN pow

#include "func2.h"

NI void test4 (L x, L y)
{
    atest2 (x, y);
    atest2 (x, y ^ L_m0);
    atest2 (x ^ L_m0, y);
    atest2 (x ^ L_m0, y ^ L_m0);
}

int main (void)
{
    test4 (L_p0, L_p1);
    test4 (L_p1, L_p0);
    test4 (L_p0, V (2));

    test4 (V (16), V (0.25));

    atest2 (V (10), L_pinf);
    atest2 (V (10), L_minf);
    atest2 (1, L_pinf);
    atest2 (1, L_minf);

    atest2 (V (+8), L_p1);
    atest2 (V (-8), L_p1);
    atest2_ulp (V (+8), V (+2), 0);
    atest2_ulp (V (-8), V (-2), 0);
    atest2_ulp (V (+8), L_m1, 0);
    atest2_ulp (V (-8), L_m1, 0);

    L p3 = V (+0.333333333333333333333333);
    L m3 = V (-0.333333333333333333333333);

    atest2_ulp (V (+8), p3, 0);
    atest2_ulp (V (-8), p3, 0);
    atest2_ulp (V (+8), m3, 0);
    atest2_ulp (V (-8), m3, 0);

    return 0;
}
