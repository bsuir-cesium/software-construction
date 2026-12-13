        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    GetOddSum

        push    ax
        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

GetOddSum:
        push    bp
        mov     bp, sp
        push    si
        push    cx
        push    dx

        mov     si, [bp + 6]
        mov     cx, [bp + 4]
        xor     dx, dx
        xor     ax, ax
.sum_loop:
        test    cx, cx
        jz      .end

        test    dl, 1
        jnz     .next

        add     ax, [si]

.next:
        inc     dx
        dec     cx
        add     si, 2
        jmp     .sum_loop
.end:

        pop     dx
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




array   dw      -1, 12, 0, 13, 14, -90, -52
array_len       dw  ($ - array) / 2