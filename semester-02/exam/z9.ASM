        org 100h
EntryPoint:
        push    [X]
        call    Get1s

        push    [counter]
        call    PrintNumber

        mov     ah, 01h
        int     21h

        ret

Get1s:
        push    bp
        mov     bp, sp
        pusha
        mov     bx, [bp+4]
        mov     cx, 16
        xor     ax, ax

.shift_loop:
        shr     bx, 1
        jnc     .skip
        inc     ax
.skip:
        loop    .shift_loop
        mov     [counter], ax
        popa
        pop     bp

        ret     2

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


X       dw      12
counter dw      0