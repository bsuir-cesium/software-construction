        org 100h
EntryPoint:
        push    array
        push    [array_len]
        push    12
        call    FormatArray

        mov     si, array
        mov     cx, [array_len]
.print_arr:
        lodsw
        push    ax
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h

        loop    .print_arr

        mov     ah, 01h
        int     21h
        ret

; FormatArray procedure, Pascal call
; Params:
;               [bp + 8] - array
;               [bp + 6] - array_len
;               [bp + 4] - N
; Returns:
;               None
FormatArray:
        push    bp
        mov     bp, sp
        pusha
        mov     di, [bp + 8]
        mov     cx, [bp + 6]
        mov     ax, [bp + 4]
.write_loop:
        dec     ax
        stosw
        loop    .write_loop
        popa
        pop     bp
        ret     6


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


array    dw      10, -10, 11, 12, 0, 15
array_len dw     ($-array)/2