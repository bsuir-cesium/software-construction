        org 100h
EntryPoint:
        push    arr1
        push    arr2
        call    SwapArrays

        mov     si, arr1
        mov     cx, 4
.print_arr1:
        lodsw
        push    ax
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h

        loop    .print_arr1
        mov     ah, 02h
        mov     dl, '/'
        int     21h
        mov     si, arr2
        mov     cx, 4
.print_arr2:
        lodsw
        push    ax
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h

        loop    .print_arr2



        mov     ah, 01h
        int     21h
        ret

SwapArrays:
        push    bp
        mov     bp, sp
        pusha
        mov     si, [bp + 4]
        mov     di, [bp + 6]
        mov     cx, 4
.swap_loop:
        mov     ax, [si]
        mov     bx, [di]
        mov     [si], bx
        mov     [di], ax
        add     si, 2
        add     di, 2
        loop    .swap_loop
        popa
        pop     bp
        ret     4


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


arr1    dw      10, -10, 11, 12
arr2    dw      1, 2, 3, 4