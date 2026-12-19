/* at:cflags { -xassembler-with-cpp base/test-popA.asm -xnone } */

void test_popA (void);

int main ()
{
    test_popA ();
    return 0;
}
