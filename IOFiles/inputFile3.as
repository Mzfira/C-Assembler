mcro M1
    mov r1, r2
    add r3, r5
mcroend

.extern XYZ
.entry MAIN
.entry GGG

KINITIALVALUE: sub r4, r3

MAIN: mov r3, LENGTH

LOOP: jmp L1

prn #-5
bne LOOP

M1

L1: inc K
    bne LOOP

END: stop

STR: .string "abcdef"
LENGTH: .data 6, -9, 15
K: .data 4, -55, 4, 4, 4, 6

mcro M2
    mov reg1, val
    add reg2, reg1
mcroend

M2

ABC: mov XYZVAL, val
XYZVAL: .data 100
reg1: .data 6, 5, -255, 66
reg2: .data 6, 5, -255, 66
val: .string "asfas dfjk"

GGG: .data 10
FINAL: stop
