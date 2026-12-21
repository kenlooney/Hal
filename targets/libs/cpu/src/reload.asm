bits 64
section .text
global reload
reload:
    lgdt [rdi]
    push 8
    lea rax,[rel .code]
    push rax
    retfq
.code:
    mov ax,16
    mov ds,ax
    mov es,ax
    mov ss,ax
    ret
