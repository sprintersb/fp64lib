#define FUN cbrt

#include "func1.h"

NI L qrand (void)
{
    L mm = avrtest_u64tod64 (rand_u64 ());
    int expo = (int) ((31 & avrtest_prand ()) - 16);
    return avrtest_ldexp_d64 (mm, expo);
}

int main (void)
{
    float max_rel_err = 4.5e-15f;

    for (uint16_t i = 0; i < 1000; ++i)
    {
        L x = qrand ();
        atest1_rel (x, max_rel_err);
    }

    return 0;
}
