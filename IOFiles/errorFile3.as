.extern EXT1
.extern EXT2
MATERR1: .mat [2][3][4] 1,2,3
MATERR2: .mat [r1][2] 1,2,3,4
MATERR3: .mat [2][2] 1,2
MATERR4: .mat [2][2] 1,2,3,4,5,6,7,8,9
STRERR1: .string "hellox"
STRERR2: .string "unclosed
DATAERR1: .data 5.5, 10.2
DATAERR2: .data 5, abc, 10, def, 15
mov a, r2
mov MATRIX[5][r1], r2
mov MATRIX[#5][r1], r2
: mov r1, r2
:: mov r1, r2
LAB::EL: mov r1, r2
mov
add r1
prn r1, r2, r3
lea #5, r1
MULTIENTRY: .data 5
.entry MULTI_ENTRY
.entry MULTI_ENTRY
.extern CONFLICT
.entry CONFLICT
EMPTYLABEL:
.invalid 5
DATACOMMA: .data 5 10 15
DATAEXTRA: .data 5, 10, 15,
DATAEMPTY: .data
MATBRACKET1: .mat (2)(2) 1,2,3,4
MATBRACKET2: .mat {2}{2} 1,2,3,4
RECOVERY: mov r1, r2
stop
