        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    ArraySum

        push    dx
        call    PrintNumber

        mov     ah, 01h
        int     21H

        ret

ArraySum:
        push    bp
        mov     bp, sp
        push    cx
        push    si
        push    ax
        mov     cx, [bp + 4]
        mov     si, [bp + 6]
        xor     dx, dx
.sum_loop:
        lodsw
        add     dx, ax
        loop    .sum_loop

        pop     ax
        pop     si
        pop     cx
        pop     bp
        ret     4

PrintNumber:
        push    bp
        mov     bp, sp
        pusha
        mov     ax, [bp+4]
        test    ax, ax
        jns     .positive
        neg     ax
        push    ax
        mov     ah, 02h
        mov     dl, '-'
        int     21h
        pop     ax
.positive:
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
        pop     dx
        mov     ah, 02h
        int     21h
        loop    .print_loop

        pop     bp
        popa
        ret     2



array   dw 10, 11, 12, 13
array_len dw ($ - array) / 2