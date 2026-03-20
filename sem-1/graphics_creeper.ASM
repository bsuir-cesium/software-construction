org 100h

EntryPoint:
        mov     ah, 0Fh
        int     10h
        mov     [bOldMode], al
        mov     [bOldPage], bh

        mov     ax, 0013h
        int     10h

        mov     ah, 0Bh
        mov     bh, 00h
        mov     bl, 0
        int     10h

        mov     word [start_x], 80
        mov     word [start_y], 20

        mov     byte [row], 0
row_loop:
        cmp     byte [row], 8
        jge     row_loop_end

        mov     byte [col], 0
col_loop:
        cmp     byte [col], 8
        jge     col_loop_end

        movzx   bx, byte [row]
        imul    bx, 8
        movzx   ax, byte [col]
        add     bx, ax
        mov     al, [color_table + bx]

        movzx   cx, byte [col]
        imul    cx, 20
        add     cx, [start_x]

        movzx   dx, byte [row]
        imul    dx, 20
        add     dx, [start_y]

        call    DrawSquare

        inc     byte [col]
        jmp     col_loop
col_loop_end:
        inc     byte [row]
        jmp     row_loop
row_loop_end:
        mov     ax, 0C08h
        int     21h
        test    al, al
        jnz     restore_mode
        mov     ah, 08h
        int     21h

restore_mode:
        movzx   ax, [bOldMode]
        int     10h
        mov     ah, 05h
        mov     al, [bOldPage]
        int     10h
        ret

DrawSquare:
        push    es
        push    di
        push    si
        push    bp

        push    0A000h
        pop     es

        mov     bx, 20

        mov     di, dx
        mov     si, di
        shl     di, 8
        shl     si, 6
        add     di, si
        add     di, cx

        mov     bp, bx
.DrawRow:
        mov     cx, bx
        rep     stosb
        add     di, 320
        sub     di, bx
        dec     bp
        jnz     .DrawRow

        pop     bp
        pop     si
        pop     di
        pop     es
        ret

bOldMode        db      ?
bOldPage        db      ?
start_x         dw      60
start_y         dw      40
row             db      0
col             db      0

color_table     db 12,4,4,4,12,12,12,4
                db 4,4,4,4,4,12,4,12
                db 4,0,0,12,4,0,0,12
                db 4,0,0,4,4,0,0,12
                db 12,4,4,0,0,12,4,4
                db 12,4,0,0,0,0,4,12
                db 12,4,0,0,0,0,4,4
                db 4,12,0,4,4,0,4,4