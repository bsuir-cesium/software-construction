        org     100h
EntryPoint:
        push    14
        call    ReverseNum

        push    ax
        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

ReverseNum:
        push    bp
        mov     bp, sp
        push    dx
        mov     dx, [bp + 4]
        xor     ax, ax
.shift_loop:
        shl     ax, 1
        shr     dx, 1
        adc     ax, 0
        test    dx, dx
        jnz     .shift_loop
        pop     dx
        pop     bp
        ret     2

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
