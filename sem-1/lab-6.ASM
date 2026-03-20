format MZ
entry Main:start

segment Main
start:
    push    cs
    pop     ds
    push    cs
    pop     es

    push    csBinaryNumC
    call    StringUtils.StrToWord
    push    ax

    push    csBinaryNumD
    call    StringUtils.StrToWord
    push    ax

    push    csBinaryNumE
    call    StringUtils.StrToWord
    push    ax

    pop     dx
    pop     bx
    pop     ax

    mov     [wBinaryC], ax
    mov     [wBinaryD], bx
    mov     [wBinaryE], dx

    push    ax
    push    bx
    push    dx
    call    Extras:MakeRequiredByQuest1
    push    ax
    push    sOutputStr
    call    StringUtils.WordToStr
    mov     ah, 40h
    mov     bx, 0001h
    movzx   cx, [sOutputStr]
    mov     dx, sOutputStr
    inc     dx
    int     21h
    mov     ah, 02h
    mov     dl, 0Dh
    int     21h
    mov     ah, 02h
    mov     dl, 0Ah
    int     21h

    call    Extras:MakeRequiredByQuest2
    push    ax
    push    sOutputStr
    call    StringUtils.WordToStr
    mov     ah, 40h
    mov     bx, 0001h
    movzx   cx, [sOutputStr]
    mov     dx, sOutputStr
    inc     dx
    int     21h
    mov     ah, 02h
    mov     dl, 0Dh
    int     21h
    mov     ah, 02h
    mov     dl, 0Ah
    int     21h

    call    MakeRequiredByQuest3
    push    ax
    push    sOutputStr
    call    StringUtils.WordToStr
    mov     ah, 40h
    mov     bx, 0001h
    movzx   cx, [sOutputStr]
    mov     dx, sOutputStr
    inc     dx
    int     21h
    mov     ah, 02h
    mov     dl, 0Dh
    int     21h
    mov     ah, 02h
    mov     dl, 0Ah
    int     21h

    call    Main:Keyboard.ReadKey

    mov     ax, 4C00h
    int     21h

StringUtils.StrToWord:
    ; Params:
    ; 2 bytes - address of input string
    ; Returns:
    ; AX - converted number
    push    bp
    mov     bp, sp
    push    0000h
    push    bx
    push    cx
    push    dx

    mov     bx, [bp + 4]
    mov     dl, [bx]
    xor     dh, dh
    add     bx, dx
    mov     cx, 1
    xor     dx, dx
@@:
    movzx   ax, [bx]
    sub     ax, 30h
    mul     cx
    add     [bp - 2], ax

    xchg    cx, ax
    mov     cx, 10
    mul     cx
    xchg    cx, ax

    dec     bx
    cmp     bx, [bp + 4]
      jne   @B

    pop     dx
    pop     cx
    pop     bx
    pop     ax
    pop     bp
    ret     2

StringUtils.WordToStr:
    ; Params:
    ; 2 bytes - unsigned byte for conversation
    ; 2 bytes - address of output string
    ; Returns:
    ; None
    ; Note: output string will be Pascal-like string
    push    bp
    mov     bp, sp
    push    ax
    push    bx
    push    cx
    push    dx

    mov     ax, [bp + 6]
    xor     bx, bx
    mov     cx, 10
    xor     dx, dx
@@:
    div     cx
    add     dx, 30h
    push    dx
    xor     dx, dx
    inc     bx
    test    ax, ax
      jne   @B

    xchg    dx, bx
    mov     bx, [bp + 4]
    mov     [bx], dl
    inc     bx
@@:
    pop     ax
    mov     [bx], al
    inc     bx
    dec     dl
    test    dl, dl
      jne   @B

    pop     dx
    pop     cx
    pop     bx
    pop     ax
    pop     bp
    ret     4

Keyboard.ReadKey:
    ; Params:
    ; None
    ; Returns:
    ; AX: FFCC - C - char, F - functional key
    ; Note: FF not equals zero only when CC equals zero!
    xor     dx, dx
    mov     ax, 0C08h
    int     21h
    movzx   dx, al
    test    al, al
    jnz     @F
    mov     ax, 08h
    int     21h
    mov     dh, al
@@:
    xchg    ax, dx
    retf

MakeRequiredByQuest3:
    push    bp
    mov     bp, sp

    mov     ax, [bp + 8]
    mov     bx, [bp + 6]
    mov     dx, [bp + 4]

    add     ax, bx
    sub     dx, 6
    imul    ax, dx
    xchg    bx, cx

    shl     ax, cl

    pop     bp
    ret     6

csBinaryNumC db 1, '1'
csBinaryNumD db 2, '10'
csBinaryNumE db 2, '31'

sOutputStr   rb 255

wBinaryC     rw 1
wBinaryD     rw 1
wBinaryE     rw 1

segment Extras

MakeRequiredByQuest1: ; By register
    add     ax, bx
    sub     dx, 6
    imul    ax, dx
    xchg    bx, cx

    shl     ax, cl

    retf

MakeRequiredByQuest2: ; By globals
    mov     ax, [wBinaryC]
    mov     bx, [wBinaryD]
    mov     dx, [wBinaryE]

    add     ax, bx
    sub     dx, 6
    imul    ax, dx
    xchg    bx, cx

    shl     ax, cl

    retf
