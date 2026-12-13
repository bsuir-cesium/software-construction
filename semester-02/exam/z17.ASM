        org 100h
EntryPoint:
        push    word[symbol]
        push    string
        call    GetIndex

        push    bx
        call    PrintNumber

        mov     ah, 01h
        int     21h

        ret

GetIndex:
        push    bp
        mov     bp, sp
        push    si
        push    cx

        mov     dx, [bp + 6]
        mov     si, [bp + 4]
        xor     bx, bx
        mov     cx, 1

.search_loop:
        lodsb
        test    al, al
        jz      .end

        cmp     al, dl
        je      .finded

        inc     cx
        jmp     .search_loop

.finded:
        mov     bx, cx
.end:
        pop     cx
        pop     si
        pop     bp
        ret     4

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

symbol  db      '-'
string     db      'Privet, Medved!', 0