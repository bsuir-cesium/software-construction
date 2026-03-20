    include 'win32w.inc'
    include 'encoding\win1251.inc'

    format PE GUI 4.0
    entry WinMain

section '.code' code readable executable

proc WinMain
    xor ebx, ebx
    invoke MessageBox, ebx, szText, szTitle, MB_ICONINFORMATION
    invoke ExitProcess, ebx
    ret
endp

section '.data' data readable writable

szTitle     du      'POIT 2025', 0
szText      du      'Hello, World!', 0

section '.idata' data import readable writable

library kernel32, 'kernel32.dll', user32, 'user32.dll'

import kernel32, ExitProcess, 'ExitProcess'

import user32, MessageBox, 'MessageBoxW'
