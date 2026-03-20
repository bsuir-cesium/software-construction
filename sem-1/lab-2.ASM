        org     100h
Start:
        mov     ah, $09
        mov     dx, StartStr
        int     21h

        mov     ah, $09
        mov     dx, NewLine
        int     21h

        mov     ah, $0a
        mov     dx, BufInput
        int     21h


        mov     ah, $09
        mov     dx, NewLine
        int     21h


        mov     dl, [BufInput + 1]
        cmp     dl, 6
        jl      WriteNo

        mov     dl, [BufInput + 3]
        cmp     dl, [BufInput + 6]
        jne     WriteNo

        mov     dl, [BufInput + 7]
        cmp     dl, 48
        jle     WriteNo
        cmp     dl, 57
        jge     WriteNo

        mov     bx, 0
        mov     bl, [BufInput + 1]
        mov     dl, [BufInput + 1 + bx]
        cmp     dl, 65
        jle     WriteNo
        cmp     dl, 90
        jge     WriteNo

        mov     ah, $09
        mov     dx, Yes
        int     21h

        mov     ah, $08
        int     21h

        ret

WriteNo:

        mov     ah, $09
        mov     dx, No
        int     21h

        mov     ah, $08
        int     21h

        ret

BufInput        db       9, 0, 9 dup('$')
StartStr        db       'Enter string:$'
NewLine         db       10,13, '$'
No              db       'No$'
Yes             db       'Yes$'