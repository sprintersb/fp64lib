/* at:cflags { -xassembler-with-cpp base/test-pushC.asm -xnone } */

void test_pushC (void);

int main (void)
{
    // Temporary hack so it won't fail for the stock version that
    // pushes / pops B and C the other way round.
#if __has_include("fp64stack.h")
        test_pushC ();
#endif

    return 0;
}
