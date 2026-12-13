        org 100h
EntryPoint:
        push    string
        push    word[string_len]
        call    StrCrypt

        mov     si, string
        mov     cl, [string_len]
.str_print:
        lodsb
        mov     ah, 02h
        mov     dl, al
        int     21h
        loop    .str_print
        mov     ah, 01h
        int     21h
        ret

StrCrypt:
        push    bp
        mov     bp, sp
        pusha
        mov     cx, [bp+4]
        mov     si, [bp+6]
        xor     ch, ch
.crypt_loop:
        mov     al, [si]
        cmp     al, ' '
        je      .next
        add     al, 3
        cmp     al, 'z'
        jbe     .add
        dec     al
        sub     al, 'z'
        add     al, 'a'
.add:
        mov     [si], al
.next:
        inc     si
        loop    .crypt_loop
        popa
        pop     bp
        ret     4

string  db      'abc xyz'
string_len      db $-string