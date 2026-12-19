#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"

ENTRY test_pushpopB

    push rB7
    push rB6
    push rB5
    push rB4
    push rB3
    push rB2
    push rB1
    push rB0

	X_movw ZL, YL

	ldi rB7, 0x88  $  mov rB0, rB7
	ldi rB7, 0x11  $  mov rB1, rB7
	ldi rB7, 0x22  $  mov rB2, rB7
	ldi rB7, 0x33  $  mov rB3, rB7
	ldi rB7, 0x44  $  mov rB4, rB7
	ldi rB7, 0x55  $  mov rB5, rB7
	ldi rB6, 0x66
	ldi rB7, 0x77
	ldi YL, 0xaa
	ldi YH, 0xbb

	XCALL __fp64_pushB

	clr rB0
	clr rB1
	X_movw	rB2, rB0
	X_movw	rB4, rB0
	X_movw	rB6, rB0

	XCALL __fp64_popB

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

	X_movw YL, ZL

    pop rB0
    pop rB1
    pop rB2
    pop rB3
    pop rB4
    pop rB5
    pop rB6
    pop rB7

    ret

bad:
	AVRTEST_ABORT

ENDFUNC
