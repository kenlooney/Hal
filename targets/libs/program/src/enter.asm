bits 64
section .bss
saved: resq 1
section .text
global enter,leave_user
enter:
    cli
    mov [rel saved],rsp
    push 27
    mov rax,0x8000003000
    push rax
    push 2
    push 35
    mov rax,0x8000000000
    push rax
    iretq
leave_user:
    mov rsp,[rel saved]
    sti
    ret
section .rodata
global app,appEnd
app: incbin "hello.elf"
appEnd:
