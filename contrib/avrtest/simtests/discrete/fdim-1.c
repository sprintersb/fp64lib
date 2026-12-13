#define FUN fdim

#include "func2.h"

NI void test2 (L x, L y)
{
    atest2 (x, y);
    atest2 (y, x);
}

NI void test8 (L x, L y)
{
    test2 (x, y);
    test2 (x, y ^ L_m0);
    test2 (x ^ L_m0, y);
    test2 (x ^ L_m0, y ^ L_m0);
}

const __flash char* const __flash s_vals[] =
{
    _(nan), _(inf),
    _(0), _(1), _(2), _(1.5)
};

int main (void)
{
    for (size_t ix = 0; ix < ARRAY_SIZE (s_vals); ++ix)
    {
        L x = avrtest_fstrtod64 (s_vals[ix], NULL);

        for (size_t iy = 0; iy < ARRAY_SIZE (s_vals); ++iy)
        {
            L y = avrtest_fstrtod64 (s_vals[iy], NULL);

            test8 (x, y);
        }
    }

    return 0;
}
