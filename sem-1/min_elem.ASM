        org 100h

Start:
        mov     cx, 7
        mov     bl, 9
        mov     si, 0

get_elem:
        test    si, 1
        jnz     next

        mov     al, [Array + si]
        cmp     al, bl
        jae     next

        mov     bl, al

next:
        inc     si

        loop    get_elem

        mov     ah, $02
        mov     dl, bl
        add     dl, $30
        int     21h

        mov     ah, $08
        int     21h
        ret

Array     db 3, 2, 5, 4, 3, 6, 1