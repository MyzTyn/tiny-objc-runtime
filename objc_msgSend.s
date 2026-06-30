.text
.globl _objc_msgSend

_objc_msgSend:
    stp x29, x30, [sp, #-16]!
    mov x29, sp

    // Save the original arguments so the resolved IMP sees the same registers.
    stp x0, x1, [sp, #-16]!
    stp x2, x3, [sp, #-16]!
    stp x4, x5, [sp, #-16]!
    stp x6, x7, [sp, #-16]!

    bl _objc_msg_lookup_or_die
    mov x16, x0

    ldp x6, x7, [sp], #16
    ldp x4, x5, [sp], #16
    ldp x2, x3, [sp], #16
    ldp x0, x1, [sp], #16

    ldp x29, x30, [sp], #16
    br x16
