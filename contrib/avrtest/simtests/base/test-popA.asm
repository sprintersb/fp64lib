#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"

ENTRY test_popA

    push YH
    push YL
    push rB7
    push rB6
    push rB5
    push rB4
    push rB3
    push rB2
    push rB1
    push rB0

    .get_SP ZL

	ldi rB7, 0x88   $   mov rB0, rB7
	ldi rB7, 0x11   $   mov rB1, rB7
	ldi rB7, 0x22   $   mov rB2, rB7
	ldi rB7, 0x33   $   mov rB3, rB7
	ldi rB7, 0x44   $   mov rB4, rB7
	ldi rB7, 0x55   $   mov rB5, rB7
	ldi rB6, 0x66
	ldi rB7, 0x77
	ldi YL, 0xaa
	ldi YH, 0xbb

    ldi XL, 0xa7    $ push  XL
    ldi XL, 0xa6    $ push  XL
    ldi XL, 0xa5    $ push  XL
    ldi XL, 0xa4    $ push  XL
    ldi XL, 0xa3    $ push  XL
    ldi XL, 0xa2    $ push  XL
    ldi XL, 0xa1    $ push  XL
    ldi XL, 0xa0    $ push  XL

	clr rA0
	clr rA1
	X_movw	rA2, rA0
	X_movw	rA4, rA0
	X_movw	rA6, rA0

	XCALL __fp64_popA

    .get_SP XL

    cp  XL, ZL
    cpc XH, ZH
    brne bad

	cpi rB7, 0x77	$	brne bad
	cpi rB6, 0x66	$   brne bad
    ldi rB7, 0x55   $   cp rB7, rB5  $   brne bad
    ldi rB7, 0x44   $   cp rB7, rB4  $   brne bad
    ldi rB7, 0x33   $   cp rB7, rB3  $   brne bad
    ldi rB7, 0x22   $   cp rB7, rB2  $   brne bad
    ldi rB7, 0x11   $   cp rB7, rB1  $   brne bad
    ldi rB7, 0x88   $   cp rB7, rB0  $   brne bad
	cpi YL, 0xaa	$	brne bad
	cpi YH, 0xbb	$	brne bad
    cpi rA0, 0xa0   $   brne bad
    cpi rA1, 0xa1   $   brne bad
    cpi rA2, 0xa2   $   brne bad
    cpi rA3, 0xa3   $   brne bad
    cpi rA4, 0xa4   $   brne bad
    cpi rA5, 0xa5   $   brne bad
    cpi rA6, 0xa6   $   brne bad
    cpi rA7, 0xa7   $   brne bad

    pop rB0
    pop rB1
    pop rB2
    pop rB3
    pop rB4
    pop rB5
    pop rB6
    pop rB7
    pop YL
    pop YH
    ret

bad:
	AVRTEST_ABORT

ENDFUNC
