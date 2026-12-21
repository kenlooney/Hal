bits 64
section .entry progbits alloc exec nowrite
global start
extern kernel, zero_begin, zero_end
start:
    cli
    cld
    mov rsp, 0x2800000
    mov r8, rcx
    mov rdi, zero_begin
    mov rcx, zero_end
    sub rcx, rdi
    xor eax, eax
    rep stosb
    mov rdi, r8
    call kernel
.stop:
    hlt
    jmp .stop
