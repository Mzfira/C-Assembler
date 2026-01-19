mcro TESTMACRO
    add r1, r2
    mov r3, r4
mcroend
mcro VALIDMACRO
    ; Comment inside macro

    prn #10
    stop
mcroend
TESTMACRO
VALIDMACRO
mcro 5BADMACRO
    mov r1, r2
mcroend
mcro mov
    add r1, r2
mcroend
mcro TESTMACRO
    sub r1, r2
mcroend
mcro EXTRAMACRO
    add r1, r2
mcroend extra text here
mcro
    mov r1, r2
mcroend
mcro inv@lid
    mov r3, r4
mcroend
mcro a123456789112345678911234567891234
    mov r1, r2
mcroend
INVALIDMACRO
