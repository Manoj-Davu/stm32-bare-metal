.syntax unified
.cpu cortex-m4
.thumb

.global Reset_Handler
.global g_pfnVectors

.extern main

.extern _sidata
.extern _sdata
.extern _edata
.extern _sbss
.extern _ebss

.section .isr_vector, "a", %progbits
.align 2
.type g_pfnVectors, %object

g_pfnVectors:
    .word 0x20010000
    .word Reset_Handler

.section .text.Reset_Handler, "ax", %progbits
.align 2
.type Reset_Handler, %function
.thumb_func

Reset_Handler:

    /* Copy initialized data from Flash to RAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

copy_data:
    cmp r1, r2
    bcs zero_bss

    ldr r3, [r0]
    str r3, [r1]

    adds r0, r0, #4
    adds r1, r1, #4

    b copy_data

    /* Clear the BSS section */
zero_bss:
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0

clear_bss:
    cmp r1, r2
    bcs call_main

    str r3, [r1]
    adds r1, r1, #4

    b clear_bss

    /* Start the C application */
call_main:
    bl main

    /* main() should not return */
halt:
    b halt
