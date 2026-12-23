bits 64
section .text
extern dispatch
%assign i 0
%rep 256
stub%+i:
%if i!=8 && i!=10 && i!=11 && i!=12 && i!=13 && i!=14 && i!=17 && i!=21 && i!=29 && i!=30
    push 0
%endif
    push i
    jmp save
%assign i i+1
%endrep
save:
    cld
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    lea rdi,[rsp+120]
    mov rbx,rsp
    and rsp,-16
    call dispatch
    extern resumeStack
    mov rsp,rbx
    cmp qword [rel resumeStack], 0
    je restore
    mov rsp, [rel resumeStack]
    mov qword [rel resumeStack], 0
restore:
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    add rsp,16
    iretq
section .rodata
global stubs
stubs:
%assign i 0
%rep 256
    dq stub%+i
%assign i i+1
%endrep
