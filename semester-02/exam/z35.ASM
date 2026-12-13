        org 100h
EntryPoint:
        push    array
        call    CountIndexes

        push    bx
        call    PrintNumber

        mov     ah, 01h
        int     21h
        ret

CountIndexes:
        push    bp
        mov     bp, sp
        push    si
        push    cx
        push    ax
        mov     si, [bp + 4]
        mov     cx, 1
        xor     bx, bx
.counter_loop:
        mov     al, [si]
        mov     ah, 0
        cmp     ax, cx
        jae     .next
        inc     bx

.next:
        inc     si
        inc     cx
        cmp     cx, 10
        jbe      .counter_loop
        pop     ax
        pop     cx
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

array   db 1, 2, 3, 5, 1, 0, 11, 11, 14