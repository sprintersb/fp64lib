#define FUN nextafter

#include "func2.h"

int main (void)
{
    for (uint16_t i = 0; i < 500; ++i)
    {
        L x = rand_u64 ();
        L y = rand_u64 ();

        atest2 (x, y);
    }

    return 0;
}
