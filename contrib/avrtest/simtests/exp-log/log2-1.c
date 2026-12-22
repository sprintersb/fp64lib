// Test specific values against AVRtest's and abort on mismatch.

#define FUN log2

#include "func1.h"

NI void test2 (L x)
{
    atest1 (x);
    atest1 (x ^ L_m0);
}

int main (void)
{
    test2 (L_nan);
    test2 (L_pinf);
    test2 (L_p0);
    test2 (L_ptiny);

    atest1 (L_p1);
    atest1 (avrtest_ftod64 (0.5f));
    atest1 (avrtest_ftod64 (2.0f));
    atest1 (avrtest_ftod64 (65536.0f));

    return 0;
}
