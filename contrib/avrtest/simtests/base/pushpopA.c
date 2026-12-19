/* at:cflags { -xassembler-with-cpp base/test-pushpopA.asm -xnone } */

void test_pushpopA (void);

int main ()
{
    test_pushpopA ();
    return 0;
}
