.entry LIST 
.extern W 
MAIN:            add      r3, LIST 
LOOP:  prn #48 
  lea W, r6 
                 inc       r6 
                        mov     r3, K
  sub r1, r4
  bne END
  cmp     K, #-6
  bne  END
  dec W
; comment linesss
;that is TRUE
.entry MAIN
  jmp  LOOP
  add L3, L3
mcro a_mc
  add r3, r2
  dec W
mcroend
END:  stop

STR:            .string "abcd"
a_mc
LIST:            .data 6, -9 
                       .data    -100 
K:            .data 31 
.extern L3 