        org 100h

        mov     cx,     0
        mov     dx,     strHello
WriteLoop:
        mov     ah,     $09
        int     21h
        loop    WriteLoop
       ; dec     bx
       ; jnz     WriteLoop

        mov     ax,     $0C08
        int     21h
        test    al,     al
        jnz     Skip
        mov     ah,     $08
        int     21h

Skip:   ret

strHello        db      "Hello, World!", 13, 10, "$"