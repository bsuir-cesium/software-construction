        org 100h
EntryPoint:
        push    array
        push    [array_len]
        call    GetNums

        mov     ah, 01h
        int     21h
        ret

GetNums:
        push    bp
        mov     bp, sp
        pusha
        mov     si, [bp+6]
        mov     cx, [bp + 4]
.search_loop:
        lodsw
        push    ax
        and     ax, 3
        cmp     ax, 3
        pop     ax
        jne     .next
        push    ax
        call    PrintNumber

        mov     ah, 02h
        mov     dl, ' '
        int     21h
.next:
        loop    .search_loop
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



array   dw      10, 2, -7, 27, 259
array_len    dw ($ - array)/2