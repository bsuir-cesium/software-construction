org 0x100
start:
    mov al, 0x13
    int 0x10           ; Set VGA mode 13h
    mov ax, 0xA000
    mov es, ax         ; Video memory segment
    call set_palette   ; Initial palette setup

main_loop:
    ; Check keyboard
    mov ah, 0x01
    int 0x16
    jz .no_key
    
    ; Read key and clear buffer
    mov ah, 0x00
    int 0x16
    cmp al, 0x1B       ; ESC check
    je exit
    
    ; Update shift value (0-7)
    inc byte [pal_shift]
    cmp [pal_shift], 6
    jne .keep_shift
    mov [pal_shift], 0
.keep_shift:
    call set_palette   ; Update colors

.no_key:
    ; Animation logic
    inc byte [frame]
    test byte [frame], 0x03
    jnz .skip_phase
    inc byte [phase]
.skip_phase:

    ; Rendering (same spiral)
    xor di, di
    mov dx, 200
.y_loop:
    mov cx, 320
.x_loop:
    mov ax, cx
    sub ax, 160
    mov bx, 100
    sub bx, dx
    imul ax, bx
    shr ax, 2
    add ax, word[phase]
    and al, 0xFF
    stosb
    loop .x_loop
    dec dx
    jnz .y_loop

    ; Vsync
    mov dx, 0x3DA
.wait_vsync:
    in al, dx
    test al, 8
    jz .wait_vsync

    jmp main_loop

exit:
    mov ax, 0x03
    int 0x10
    ret

; Palette with dynamic blue shift
set_palette:
    mov dx, 0x3C8
    xor al, al
    out dx, al       ; Start at color 0
    inc dx           ; DX = 0x3C9
    
    mov cx, 256      ; All colors
.pal_loop:
    ; Red component (fixed)
    mov al, cl
    shr al, 1
    add al, cl      ; AL = cl*1.5 (????????)

    push cx          ; Save loop counter
    mov cl, [pal_shift]
    shr al, cl       ; Apply shift (0-7)
    pop cx

    out dx,al

    shr al, 1
    out dx, al
    ; ????? = ?????? ????????????? - ??????/2
    mov al,63
    sub al,cl
    shr al,2
    out dx,al
    
    loop .pal_loop
    ret

phase db 0
frame db 0
pal_shift db 0      ; Range 0-7