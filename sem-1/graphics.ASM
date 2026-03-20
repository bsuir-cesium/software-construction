org 100h

EntryPoint:
        mov ah, $0f
        int 10h
        mov [bOldMode], al
        mov [bOldPage], bh

        mov ax, $0013
        int 10h


        push $A000
        pop es
        xor di, di
        mov ax, $0202
        mov cx, 320 * 200
       ; rep stosw

        mov bx, 320
.DrawLoop:
        mov ax, di
        xor dx, dx
        div bx

        push ax dx
        sub ax, 100
        sub dx, 160
        imul ax, ax
        imul dx, dx
        add ax, dx
        cmp ax, 2500
        pop dx ax
        jb @F

        xor ax, dx
        and al, $0A
        jmp .Done

@@:
        xor ax, dx
        and al, $20

.Done:

        stosb
        loop .DrawLoop


        mov ax,$0C08
        int 21h
        test al, al
        jnz @F
        mov ah, $08
        int 21h


@@:
        movzx ax, [bOldMode]
        int 10h
        mov ah, $05
        mov al, [bOldPage]
        int 10h

        ret

bOldMode        db     ?
bOldPage        db     ?