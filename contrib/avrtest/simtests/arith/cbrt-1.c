#define FUN cbrt

#include "func1.h"

int main (void)
{
    atest1 (L_nan);
    atest1 (L_pinf);
    atest1 (L_minf);
    atest1 (L_p0);
    atest1 (L_m0);
    atest1 (L_p1);
    atest1 (L_m1);

    return 0;
}
