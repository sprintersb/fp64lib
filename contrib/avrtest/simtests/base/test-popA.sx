#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"

#include "cmp-regs.h"

ENTRY test_popA
    .push_regs

    .init_regs
    .get_SP XL

    .store_regs

	push rA7
	push rA6
	push rA5
	push rA4
	push rA3
	push rA2
	push rA1
	push rA0

	clr rA0
	clr rA1
	X_movw	rA2, rA0
	X_movw	rA4, rA0
	X_movw	rA6, rA0

	XCALL __fp64_popA

    .get_SP XL

    .compare_regs
    clr r1

    .pop_regs_ret
ENDFUNC
