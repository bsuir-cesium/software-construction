        org     100h
StartProgram:
        mov     ah, 09h
        mov     dx, InputText
        int     21h

        call PrintNewLine

        mov     ah, 01h
        int     21h
        mov     bl, al

        call PrintNewLine

        mov     di, String
        mov     cx, $-String-1
        mov     al, bl
        cld

FindAndReplace:
        repne   scasb
        jne     Done

        mov     byte [di-1], '0'
        loop    FindAndReplace

Done:
        mov     ah, 09h
        mov     dx, String
        int     21h

        call    PrintNewLine

EndProgram:
        mov     ah, 09h
        mov     dx, EndText
        int     21h

        mov     ah,     $08
        int     21h
        ret

PrintNewLine:
        mov     ah, 09h
        mov     dx, NewLine
        int     21h

        ret


InputText db      'Enter symbol:$'
NewLine   db      10, 13, '$'
String    db      'Hello, world!$'
EndText   db      'Press Enter to exit...$'