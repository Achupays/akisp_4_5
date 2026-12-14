bits 64
default rel

global _start:function (done.end - _start)
global input:data (result - input)
global result:data (result.end - result)
global pair, done

section .data
input:  dd 1, 2, 3, 4, 5, 5, 4, 3, 2, 1
result: db 0
.end:

section .text
_start:
    lea rdi, [input]
    xor ecx, ecx
    mov edx, 9

pair:
    mov eax, [rdi + rcx*4]
    cmp eax, [rdi + rdx*4]
    jne different
    inc ecx
    dec edx
    cmp ecx, 5
    jb pair
    mov eax, 1
    jmp save_result

different:
    xor eax, eax

save_result:
    mov [result], al
    xor edi, edi
    mov eax, 60

done:
    syscall
.end:

section .note.GNU-stack noalloc noexec nowrite progbits
