        org 100h
EntryPoint:
        push    string
        call    CountWords

        push    cx
        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

CountWords:
        push    bp
        mov     bp, sp
        push    si
        push    ax
        push    dx
        mov     si, [bp + 4]
        xor     ax, ax
        xor     cx, cx
        xor     dx, dx
.count_loop:
        lodsb
        test    al, al
        jz      .exit
        cmp     al, ' '
        je      .space
        test    dx, dx
        jnz     .next
        inc     dx
        inc     cx
        jmp     .next
.space:
        mov     dx, 0
.next:
        jmp     .count_loop
.exit:
        pop     dx
        pop     ax
        pop     si
        pop     bp
        ret     2

PrintNumber:
        push    bp
        mov     bp, sp
        pusha
        mov     ax, [bp + 4]
        cmp     ax, 0
        jns     .positive
        neg     ax
        push    ax
        mov     ah, 02h
        mov     dl, '-'
        int     21h
        pop     ax
.positive:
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
        popa
        pop     bp
        ret     2

string  db ' heelo  w cl ', 0