;;; Macros used by the base/ tests.

;;; save Y, r17..r2
.macro .push_regs
    do_prologue_saves 18
.endm

;;; restore r2..r17, Y
.macro .pop_regs_ret
    do_epilogue_restores 18
.endm

;;; Init all GPRs with characteristic values.
.macro .init_regs
    ldi r25, 0xff $ mov r0, r25
    ldi r25, 0x11 $ mov r1, r25
    ;; Init rC0 with 0xc0 etc.
    ..n = 0
    .rept 8
        ldi r25, 0xc0 + ..n
        mov 2 + ..n, r25
        ..n = ..n + 1
    .endr
    ;; Init rB0 with 0xb0 etc.
    ..n = 0
    .rept 8
        ldi r25, 0xb0 + ..n
        mov 10 + ..n, r25
        ..n = ..n + 1
    .endr
    ;; Init rA0 with 0xa0 etc.
    ..n = 0
    .rept 8
        ldi 18 + ..n, 0xa0 + ..n
        ..n = ..n + 1
    .endr
    ldi r26, 0x66
    ldi r27, 0x77
    ldi r28, 0x88
    ldi r29, 0x99
    ldi r30, 0xaa
    ldi r31, 0xbb
.endm

;;; Store them GPRs in regs.
.macro .store_regs
    ..n = 0
    .rept 32
        sts regs + ..n, ..n
        ..n = ..n + 1
    .endr
.endm

;;; Compare them GPRs against the values in regs.
.macro .compare_regs
    sts regs + 32, r31          ; test r0
    lds r31, regs + 0
    cp r0, r31
    lds r31, regs + 32
    breq .+4
    AVRTEST_ABORT

    sts regs + 32, r0           ; test r1..r31
    ..n = 1
    .rept 31
        lds r0, regs + ..n
        cp  ..n, r0
        brne .Labort.\@
        .ifeq ..n - 16
            rjmp .+4
.Labort.\@:
            AVRTEST_ABORT
        .endif
        ..n = ..n + 1
    .endr
    lds r0, regs + 32
.endm

NOINIT_SECTION
OBJECT regs
    .skip 33
ENDOBJ regs
.previous
