#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"
#include "cmp-regs.h"

ENTRY test_popB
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

	clr rB0
	clr rB1
	X_movw	rB2, rB0
	X_movw	rB4, rB0
	X_movw	rB6, rB0

	XCALL __fp64_popB

    .get_SP XL

    .compare_regs
    clr r1

    .pop_regs_ret
ENDFUNC
