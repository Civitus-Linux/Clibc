.globl _start
_start:
    xor  %rbp, %rbp
    mov  (%rsp), %rdi        # argc
    lea  8(%rsp), %rsi       # argv
    lea  16(%rsp,%rdi,8), %rdx
    and  $-16, %rsp          # 16 bytes
    call main
    mov  %eax, %edi          # output
    mov  $60, %eax           # exit
    syscall