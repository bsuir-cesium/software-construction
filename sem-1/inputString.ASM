        org 100h
Start:
        mov     ah,     $0A
        mov     dx,     bufInput
        int     21h

        mov     ah,     $09
        mov     dx,     newLine
        int     21h

        mov     ah,     $09
        mov     dx,     bufInput + 2
        int     21h

        mov     ah,     $09
        mov     dx,     newLine
        int     21h

        mov     al, byte[bufInput + 2]
        mov     dl, byte[bufInput + 6]
        mov     byte[bufInput + 6], al
        mov     byte[bufInput + 2], dl

        mov     al, byte[bufInput + 9]
        mov     dl, byte[bufInput + 3]
        sub     dl, al
        mov     al, byte[bufInput + 8]
        sub     al, dl
        mov     byte[bufInput + 7], al


        mov     ah,     $09
        mov     dx, bufInput + 2
        int     21h


        mov     ah,     $08
        int     21h

        ret
bufInput        db      10, 0, 10 dup('$')
newLine         db      10, 13, '$'