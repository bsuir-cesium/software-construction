        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    FormatArray

        mov     cx, [array_len]
        mov     si, array

.print_array:
        lodsw
        push    ax
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h
        loop    .print_array

        mov     ah, 01h
        int     21h
        ret

FormatArray:
        push    bp
        mov     bp, sp
        pusha
        mov     si, [bp + 6]
        mov     cx, [bp + 4]
.format_loop:
        mov     ax, [si]
        and     ax, 8
        cmp     ax, 8
        jne     .next
        xor     ax, ax
        mov     [si], ax
.next:
        add     si, 2
        loop    .format_loop
        popa
        pop     bp
        ret     4


PrintNumber:
        push    bp
        mov     bp, sp
        pusha
        mov     ax, [bp + 4]
        cmp     ax, 0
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
        popa
        pop     bp
        ret     2


array   dw 10, -2, 23, 0, 15
array_len  dw ($ - array) / 2