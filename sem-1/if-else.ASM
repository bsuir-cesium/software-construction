        org 100h

        mov     ah,     $09
        mov     dx,     strHello
        int     21h

        mov     ax,     $0C08
        int     21h

        test    al,     al
        jnz     @F
        mov     ah,     $08
        int     21h

@@:
        ret

strHello        db      "Hello, World!$"
