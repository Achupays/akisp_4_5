bits 64
default rel

global multiply:function (multiply.end - multiply)

section .text

multiply:
    test rdi, rdi
    jz .return
    test rdx, rdx
    jz .return

    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    mov r11, rdx
    lea r10, [r11*4]
.row:
    xor ebx, ebx
.column:
    xor r14d, r14d
    xor r15d, r15d
    mov rbp, rsi
    test rbp, rbp
    jz .store

    mov r12, rcx
    lea r13, [r8 + rbx*4]
.term:
    movsxd rax, dword [r12]
    movsxd rdx, dword [r13]
    imul rax, rdx
    cqo
    add r14, rax
    adc r15, rdx

    add r12, 4
    add r13, r10
    dec rbp
    jnz .term

.store:
    mov [r9], r14
    mov [r9 + 8], r15
    add r9, 16

    inc rbx
    cmp rbx, r11
    jb .column
    lea rcx, [rcx + rsi*4]
    dec rdi
    jnz .row

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
.return:
    ret
.end:

section .note.GNU-stack noalloc noexec nowrite progbits
