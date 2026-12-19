#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"
#include "cmp-regs.h"

ENTRY test_pushB
    .push_regs

    .init_regs
    .get_SP XL

    .store_regs

	XCALL __fp64_pushB

    pop rB0
    pop rB1
    pop rB2
    pop rB3
    pop rB4
    pop rB5
    pop rB6
    pop rB7

    .get_SP XL

    .compare_regs
    clr r1

    .pop_regs_ret
ENDFUNC
