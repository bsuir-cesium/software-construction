        org 100h

EntryPoint:
        mov     si, mainstr
        mov     di, substr
        mov     cx, 3
        cld

MainLoop:
        push    si
        push    di
        push    cx
        repe    cmpsb
        pop     cx
        pop     di
        pop     si
        
        je      Found
        
        inc     si
        cmp     byte [si], '$'
        jne     MainLoop
        
NotFound:
        mov     dx, NotFinded
        jmp     ExitPoint

Found:
        mov     dx, Finded

ExitPoint:
        mov     ah, 09h
        int     21h

        mov     ah, 08h
        int     21h
        ret

mainstr    db 'Hello$'
substr     db 'ell$'
Finded     db 'Found$'
NotFinded  db 'Not found$'