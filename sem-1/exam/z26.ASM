        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    Invert3rd

        lea     si, [array]
        mov     cx, [array_len]
.print_array:
        lodsw
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h
        loop    .print_array

        mov     ah, 01h
        int     21h
        ret

Invert3rd:
        push    bp
        mov     bp, sp
        push    si
        push    cx
        push    ax

        mov     si, [bp + 6]
        mov     cx, [bp + 4]
.invert_loop:
        mov     ax, [si]
        xor     ax, 00000100b
        mov     [si], ax
        add     si, 2
        loop    .invert_loop

        pop     ax
        pop     cx
        pop     si
        pop     bp
        ret     4

PrintNumber:
        push    cx
        push    bx
        push    dx
        xor     cx, cx
        mov     bx, 10
.convert_loop:
        xor     dx, dx
        div     bx
        add     dl, '0'
        push    dx
        inc     cx
        test    ax, ax
        jnz     .convert_loop
.print_loop:
        pop     dx
        mov     ah, 02h
        int     21h
        loop    .print_loop
        pop     dx
        pop     bx
        pop     cx
        ret


array   dw      10, 9, 89, 256, 0
array_len dw    ($ - array)/2