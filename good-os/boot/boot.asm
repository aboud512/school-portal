; boot.asm - نقطة الدخول + ترويسة Multiboot2
; يطلب وضع رسومي 640x480x32 من GRUB

bits 32

; Multiboot2 header - MUST be first thing in the binary
section .multiboot_header progbits noalloc align=8
header_start:
    dd 0xe85250d6           ; magic number
    dd 0                    ; architecture (x86-32)
    dd header_end - header_start  ; header length
    dd 0x10000000 - (0xe85250d6 + 0 + (header_end - header_start))  ; checksum

    ; Framebuffer tag - طلب وضع رسومي 640x480x32
    dw 5                  ; type (framebuffer)
    dw 0                  ; flags
    dd 20                 ; size
    dd 640                ; width
    dd 480                ; height
    dd 32                 ; depth (bits per pixel)

    ; End tag
    dw 0                  ; type (end)
    dw 0                  ; flags
    dd 8                  ; size
header_end:

section .text
global _start
extern kmain

_start:
    mov esp, stack_top
    push ebx
    push eax
    call kmain
cli
hlt_loop:
    hlt
    jmp hlt_loop

section .bss
align 16
stack_bottom:
    resb 8192
stack_top:
