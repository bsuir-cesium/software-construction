        org 100h
EntryPoint:
        push    [X]
        call    GetSumOfDigits

        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

GetSumOfDigits:
        push    bp
        mov     bp, sp
        push    bx
        push    dx
        push    cx
        mov     ax, [bp + 4]
        mov     bx, 10
        xor     cx, cx
.digits_loop:
        xor     dx, dx
        div     bx
        push    dx
        inc     cx
        test    ax, ax
        jnz     .digits_loop
.sum_loop:
        pop     dx
        add     ax, dx
        loop    .sum_loop
        pop     cx
        pop     dx
        pop     bx
        pop     bp
        ret     2

PrintNumber:
        push    cx
        push    bx
        push    dx
        xor     cx, cx
        mov     bx, 10
.push_loop:
        xor     dx, dx
        div     bx
        add     dl, '0'
        push    dx
        inc     cx
        test    ax, ax
        jnz     .push_loop
.print_loop:
        mov     ah, 02h
        pop     dx
        int     21h
        loop    .print_loop
        pop     dx
        pop     bx
        pop     cx
        ret
X       dw      564