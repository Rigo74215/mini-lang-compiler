section .data
    fmt_int db "%d", 10, 0

section .bss
    x resd 1

section .text
    global main
    extern printf

main:
    mov eax, 5
    mov [x], eax
    mov eax, [x]
    push eax
    mov eax, 3
    mov ebx, eax
    pop eax
    cmp eax, ebx
    jle L0
    mov eax, [x]
    push eax
    push fmt_int
    call printf
    add esp, 8
    jmp L1
L0:
    mov eax, 0
    push eax
    push fmt_int
    call printf
    add esp, 8
L1:
L2:
    mov eax, [x]
    push eax
    mov eax, 0
    mov ebx, eax
    pop eax
    cmp eax, ebx
    jle L3
    mov eax, [x]
    push eax
    push fmt_int
    call printf
    add esp, 8
    mov eax, [x]
    push eax
    mov eax, 1
    mov ebx, eax
    pop eax
    sub eax, ebx
    mov [x], eax
    jmp L2
L3:
    mov eax, 0
    ret
section .note.GNU-stack noalloc noexec nowrite progbits
