        org 100h
EntryPoint:
        push    string + 1
        call    ChangeRegister

        mov     [string + 11], '$'

        mov     ah, 09h
        mov     dx, string + 1
        int     21h

        mov     ah, 01h
        int     21h
        ret

ChangeRegister:
        push    bp
        mov     bp, sp
        pusha
        mov     si, [bp + 4]
        xor     cx, cx
        mov     cl, [si]
        inc     si
.register_loop:
        mov     al, [si]
        cmp     al, 'a'
        jb      .next

        cmp     al, 'z'
        ja      .next
        sub     al, 'a' - 'A'
        mov     [si], al
.next:
        inc     si
        loop    .register_loop

        popa
        pop     bp
        ret     2


string     db 10, 'Test Regst'