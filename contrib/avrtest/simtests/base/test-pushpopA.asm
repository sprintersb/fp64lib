#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"

ENTRY test_pushpopA

	X_movw ZL, YL

	ldi rA0, 0x88
	ldi rA1, 0x11
	ldi rA2, 0x22
	ldi rA3, 0x33
	ldi rA4, 0x44
	ldi rA5, 0x55
	ldi rA6, 0x66
	ldi rA7, 0x77
	ldi YL, 0xaa
	ldi YH, 0xbb

	XCALL __fp64_pushA

	clr rA0
	clr rA1
	X_movw	rA2, rA0
	X_movw	rA4, rA0
	X_movw	rA6, rA0

	XCALL __fp64_popA

	cpi rA0, 0x88	$	 brne bad
	cpi rA1, 0x11	$	 brne bad
	cpi rA2, 0x22	$	 brne bad
	cpi rA3, 0x33	$	 brne bad
	cpi rA4, 0x44	$	 brne bad
	cpi rA5, 0x55	$	 brne bad
	cpi rA6, 0x66	$	 brne bad
	cpi rA7, 0x77	$	 brne bad
	cpi YL, 0xaa	$	 brne bad
	cpi YH, 0xbb	$	 brne bad

	X_movw YL, ZL
	ret

bad:
	AVRTEST_ABORT

ENDFUNC
