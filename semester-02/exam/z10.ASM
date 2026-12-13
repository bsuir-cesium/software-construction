        org 100h
EntryPoint:
        push    str1
        push    str2
        call    IsStringsEqual

        mov     ah, 01h
        int     21h
        ret

IsStringsEqual:
        push    bp
        mov     bp, sp
        pusha
        mov     si, [bp + 4]
        mov     di, [bp + 6]
.compare_loop:
        mov     al, [si]
        mov     bl, [di]

        cmp     al, bl
        jne     .not_equal

        test    al, al
        jz     .equal

        inc     si
        inc     di
        jmp     .compare_loop
.not_equal:
        mov     ah, 09h
        mov     dx, not_equal_print
        int     21h
        jmp     .end
.equal:
        mov     ah, 09h
        mov     dx, equal_print
        int     21h
.end:
        popa
        pop     bp
        ret     4


not_equal_print db  'Not equal$'
equal_print     db  'Equal$'
str1    db      'Aloha', 0
str2    db      'Aloha', 0