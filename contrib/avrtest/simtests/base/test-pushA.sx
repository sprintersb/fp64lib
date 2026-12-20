#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"
#include "cmp-regs.h"

ENTRY test_pushA
    .push_regs

    .init_regs
    .get_SP XL

    .store_regs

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

    .compare_regs
    clr r1

    .pop_regs_ret
ENDFUNC
