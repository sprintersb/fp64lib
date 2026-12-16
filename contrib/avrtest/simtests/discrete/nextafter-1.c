#define FUN nextafter

#include "func2.h"

void test4 (L x, L dir)
{
    atest2 (x, dir);
    atest2 (x, dir ^ L_m0);
    atest2 (x ^ L_m0, dir);
    atest2 (x ^ L_m0, dir ^ L_m0);
}

int main (void)
{
    test4 (L_nan, L_p1);
    test4 (L_pinf,L_p1);
    test4 (L_pinf, L_pinf);
    test4 (L_p0, L_p0);
    test4 (L_p0, L_p1);
    test4 (L_p1, L_p1);
    test4 (0x1, L_p1);
    test4 (0x2, L_p1);
    test4 (L_pinf - 1, L_pinf);
    test4 (L_pinf - 1, L_pinf - 2);
    test4 (0xffff, L_p1);
    test4 (0x10000, L_p1);

    return 0;
}
