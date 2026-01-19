mcro validMacro
    mov r1, r2
mcroend
mcro 123invalid
    mov r1, r2
mcroend
mcro valid_macro
    mov r1, r2
mcroend
mcro mov
    add r1, r2
mcroend
mcro toolongmacronamethatexceedsmaximumlength
    mov r1, r2
mcroend
mcro duplicate
    mov r1, r2
mcroend
mcro duplicate
    add r3, r4
mcroend
LABEL1: mov r1, r2
LABEL2: add r3, #10
        validMacro
VERYLONGLABELNAME123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ: mov r1, r2
123INVALIDLABEL: mov r1, r2
LABEL WITH SPACES: mov r1, r2
LABEL-WITH-DASHES: mov r1, r2
validMacro
nonExistentMacro
stop
