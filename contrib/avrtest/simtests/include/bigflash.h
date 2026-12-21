#ifndef BIGFLASH_H
#define BIGFLASH_H

#ifdef __AVR_HAVE_ELPM__
// On devices with ELPM / RAMPZ, push code beyond 0x10000 for testing.
#ifdef __ASSEMBLER__
	.pushsection .lowtext
	.skip 0x10000
	.popsection
#else
__asm (".pushsection .lowtext\n"
       ".skip 0x10000\n"
       ".popsection");
#endif
#endif

#endif /* BIGFLASH_H */
