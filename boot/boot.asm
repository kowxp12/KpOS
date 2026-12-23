BITS 32

section .multiboot
align 8

header_start:
    dd 0xE85250D6
    dd 0
    dd header_end - header_start
    dd -(0xE85250D6 + 0 + (header_end - header_start))

%ifdef WITH_FB
    ; Graphics build: ask GRUB for an 800x600 framebuffer, 32 bits per pixel.
    ; Flags 1 = optional, so boot still works if GRUB can't provide it.
    dw 5                    ; tag type: framebuffer
    dw 1                    ; flags: optional
    dd 20                   ; tag size (padding not included)
    dd 800                  ; width
    dd 600                  ; height
    dd 32                   ; bits per pixel
    dd 0                    ; padding to 8-byte alignment
%endif

    dw 0                    ; end tag
    dw 0
    dd 8
header_end:


section .bss
align 16

stack_bottom:
    resb 16384
stack_top:


section .text
global _start
extern kernel_main

_start:
    cli

    mov esp, stack_top
    and esp, 0xFFFFFFF0

    push ebx
    push eax

    call kernel_main

    add esp, 8

.hang:
    cli
    hlt
    jmp .hang


section .note.GNU-stack noalloc noexec nowrite progbits