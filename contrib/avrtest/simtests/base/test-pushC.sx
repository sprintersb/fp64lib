#include "fp64asm.h"
#include "fp64def.h"

#include "avrtest.h"
#include "cmp-regs.h"

ENTRY test_pushC
    .push_regs

    .init_regs
    .get_SP XL

    .store_regs

	XCALL __fp64_pushCB         ; does pushBC actually

    pop rC0
    pop rC1
    pop rC2
    pop rC3
    pop rC4
    pop rC5
    pop rC6
    pop rC7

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
