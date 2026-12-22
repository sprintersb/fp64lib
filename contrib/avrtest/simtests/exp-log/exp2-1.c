// Test specific values against AVRtest's and abort on mismatch.

#define FUN exp2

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

    test2 (L_p1);
    test2 (avrtest_ftod64 (+0.5f));
    test2 (avrtest_ftod64 (+2.0f));
    test2 (avrtest_ftod64 (+12.0f));

    return 0;
}
