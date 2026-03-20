        org     100h
EntryPoint:
        call    Random.Initialize
.RandomLoop:
        call    Random.Get

        push    ax
        call    PrintHex

        mov     ax, 0C08h
        int     21h

        test    al, al
        jnz     @F
        mov     ah, 08h
        int     21h
        jmp     .RandomLoop

        ret

@@:
        cmp     al, 27
        jne     .RandomLoop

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


Random.Initialize:
        mov     ah, 2ch
        int     21h
        mov     [Random.wPrevValue], dx
        ret

Random.Get:
        mov     ax, [Random.wPrevValue]
        rol     ax, 7
        adc     ax, 23
        mov     [Random.wPrevValue], ax
        ret

Random.wPrevValue       dw      ?