/* at:cflags { -xassembler-with-cpp base/test-pushA.asm -xnone } */

void test_pushA (void);

int main ()
{
    test_pushA ();
    return 0;
}
