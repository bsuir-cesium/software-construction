        org 100h
Start:
        push    2025
        call PrintHex

        ret

PrintHex:
        mov     cx, 4
        push    bp
        mov     bp, sp
        mov     bx, [bp + 4]
.PrintLoop:
        rol     bx, 4
        mov     ax, bx
        and     al, 0000'0000_0000'1111b

        cmp     al, $0A
        sbb     al, $69
        das

        mov     ah, $02
        mov     dl, al
        int     21h
        loop    .PrintLoop
        ret     2
