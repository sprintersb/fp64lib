#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"
#include "cmp-regs.h"

ENTRY test_popC
    .push_regs

    .init_regs
    .get_SP XL

    .store_regs

	push rB7
	push rB6
	push rB5
	push rB4
	push rB3
	push rB2
	push rB1
	push rB0

	push rC7
	push rC6
	push rC5
	push rC4
	push rC3
	push rC2
	push rC1
	push rC0

	clr rB0
	clr rB1
	X_movw	rB2, rB0
	X_movw	rB4, rB0
	X_movw	rB6, rB0
	X_movw	rC6, rB0
	X_movw	rC4, rB0
	X_movw	rC2, rB0
	X_movw	rC0, rB0

    seh
	XCALL __fp64_popBC          ; does popCB actually

    .get_SP XL

    .compare_regs
    clr r1

    .pop_regs_ret
ENDFUNC
