        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    GetMinElem

        push    bx
        call    PrintNumber

        mov     ah, 01h
        int     21h

        ret

GetMinElem:
        push    bp
        mov     bp, sp
        push    si
        push    cx
        push    ax
        mov     si, [bp + 6]
        mov     cx, [bp + 4]

        lodsw
        mov     bx, ax
        dec     cx
.min_loop:
        lodsw
        cmp     ax, bx
        jge     .skip
        mov     bx, ax
.skip:
        loop    .min_loop

        pop     ax
        pop     cx
        pop     si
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


array   dw      10, -15, -1, 15, -100
array_len dw    ($ - array) / 2