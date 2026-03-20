        org     100h
Start:
        mov     cx, 7
        mov     si, 0
        mov     di, 0
        mov     dh, 3
Cycle:
        mov     al, [Array + si]
        mov     ah, 0
        div     dh
        cmp     ah, 0
        jne     Next

        mov     dl, [Array + si]
        mov     dh, 0
        add     di, dx
        mov     ah, $02
        add     dl, $30
        int     21h

        mov     ah, $09
        mov     dx, NewLine
        int     21h
        mov     dh, 3

Next:
        inc si
        loop Cycle

        mov bx, 10
        mov cx, 0
        mov     ax, di


ConvertLoop:
        xor     dx, dx
        div     bx
        push    dx
        inc     cx
        test    ax, ax
        jnz     ConvertLoop

PrintLoop:
        pop     dx
        add     dl, '0'
        mov     ah, 02h
        int     21h
        loop    PrintLoop

        mov     ah, $08
        int     21h
        ret


Array   db 9, 2, 5, 4, 3, 6, 3
NewLine         db       10,13, '$'