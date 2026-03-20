        org 100h
EntryPoint:
        push    string
        call    GetLen
        mov     ax, cx
        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

GetLen:
        push    bp
        mov     bp, sp
        push    si
        push    ax
        mov     si, [bp + 4]
        xor     cx, cx
.len_loop:
        lodsb
        test    ax, ax
        jz      .exit
        inc     cx
        jmp     .len_loop
.exit:
        pop     ax
        pop     si
        pop     bp
        ret     2

PrintNumber:
        push    cx
        push    bx
        push    dx
        xor     cx, cx
        mov     bx, 10
.push_loop:
        xor     dx, dx
        div     bx
        add     dl, '0'
        push    dx
        inc     cx
        test    ax, ax
        jnz     .push_loop
.print_loop:
        pop     dx
        mov     ah, 02h
        int     21h
        loop    .print_loop
        pop     dx
        pop     bx
        pop     cx
        ret


string  db      'How long am I?', 0