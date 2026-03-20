        org 100h
EntryPoint:
       push     array
       push     [array_len]
       call     ReverseArray
       lea      si, [array]
       mov      cx, [array_len]

.print_array:
        lodsw
        call    PrintNumber
        mov     ah, 02h
        mov     dl, ' '
        int     21h
        loop    .print_array

        mov     ah, 01h
        int     21h

        ret

ReverseArray:
        push    bp
        mov     bp, sp
        push    cx
        push    ax
        push    si
        push    di
        mov     cx, [bp + 4]
        mov     si, [bp + 6]
.stack_push:
        lodsw
        push    ax
        loop    .stack_push

        mov     cx, [bp + 4]
        mov     di, [bp + 6]
.stack_pull:
        pop     ax
        stosw
        loop    .stack_pull

        pop     di
        pop     si
        pop     ax
        pop     cx
        pop     bp
        ret     4

PrintNumber:
        pusha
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
        ret




array   dw 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35
array_len  dw (($ - array) / 2)