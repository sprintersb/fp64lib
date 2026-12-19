/* at:cflags { -xassembler-with-cpp base/test-pushB.asm -xnone } */

void test_pushB (void);

int main ()
{
    test_pushB ();
    return 0;
}
