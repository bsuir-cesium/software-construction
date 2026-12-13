        org 100h
EntryPoint:
        push    [number]
        push    num_array
        push    [array_len]
        call    GetAboves

        push    dx
        call    PrintNumber

        mov     ah, 01h
        int     21h

        ret


GetAboves:
        push    bp
        mov     bp, sp
        push    cx
        push    ax
        push    bx
        push    si
        mov     cx, [bp + 4]
        mov     si, [bp + 6]
        mov     bx, [bp + 8]
        xor     dx, dx

.above_loop:
        lodsw
        cmp     ax, bx
        jng     .skip
        inc     dx
.skip:
        loop    .above_loop


        pop     si
        pop     bx
        pop     ax
        pop     cx
        pop     bp
        ret     6

PrintNumber:
        push    bp
        mov     bp, sp
        pusha
        mov     ax, [bp+4]

        xor     cx, cx
        mov     bx, 10
.push_loop:
        xor     dx, dx
        div     bx
        add     dl, '0'
        inc     cx
        push    dx
        test    ax, ax
        jnz     .push_loop
.print_loop:
        pop     bx
        mov     ah, 02h
        int     21h
        loop    .print_loop

        popa
        pop     bp
        ret     2



number       dw 10
num_array    dw 10, 11, -1, 24, 0
array_len    dw ($ - num_array) / 2