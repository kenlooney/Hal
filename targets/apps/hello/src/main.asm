bits 64
section .text
global _start
_start:
    mov eax,1
    mov edi,85
    int 0x80
    xor eax,eax
    int 0x80
    ud2
