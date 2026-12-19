#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"

ENTRY test_pushA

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
    ldi rA0, 0xa0
    ldi rA1, 0xa1
    ldi rA2, 0xa2
    ldi rA3, 0xa3
    ldi rA4, 0xa4
    ldi rA5, 0xa5
    ldi rA6, 0xa6
    ldi rA7, 0xa7

    .get_SP ZL

    XCALL __fp64_pushA

    pop rA0
    pop rA1
    pop rA2
    pop rA3
    pop rA4
    pop rA5
    pop rA6
    pop rA7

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
