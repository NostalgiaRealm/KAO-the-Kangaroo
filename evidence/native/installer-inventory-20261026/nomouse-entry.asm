; NOMOUSE.COM bounded x86 16-bit static disassembly
; Original SHA-256 ee3783fa06b70c97b5706f1b7d90216eb0d4c48f5a92a6ebff325d43aa0b233d
; Generated from the extracted, installed-hash-identical bytes; never executed.
; Third region is a linear startup excerpt, not a complete reachable-code proof.
; File offsets are authoritative. CS labels differ after the explicit far transfer.

; initial COM entry: file 0000, CS offset 0100
0100  50                    push     ax                                 ; file 0000
0101  8cc8                  mov      ax, cs                             ; file 0001
0103  051200                add      ax, 0x12                           ; file 0003
0106  a31e01                mov      word ptr [0x11e], ax               ; file 0006
0109  58                    pop      ax                                 ; file 0009
010a  eb00                  jmp      0x10c                              ; file 000a
010c  ff2e1c01              ljmp     [0x11c]                            ; file 000c

; relocated segment entry: file 0020, CS offset 0000
0000  e9fb00                jmp      0xfe                               ; file 0020

; relocated startup region: file 011e, CS offset 00fe
00fe  fa                    cli                                         ; file 011e
00ff  2e89269000            mov      word ptr cs:[0x90], sp             ; file 011f
0104  2e8c169200            mov      word ptr cs:[0x92], ss             ; file 0124
0109  2ea39400              mov      word ptr cs:[0x94], ax             ; file 0129
010d  8cc8                  mov      ax, cs                             ; file 012d
010f  8ed0                  mov      ss, ax                             ; file 012f
0111  bcff3e                mov      sp, 0x3eff                         ; file 0131
0114  fb                    sti                                         ; file 0134
0115  2e8c1e0f01            mov      word ptr cs:[0x10f], ds            ; file 0135
011a  0e                    push     cs                                 ; file 013a
011b  1f                    pop      ds                                 ; file 013b
011c  8c061a01              mov      word ptr [0x11a], es               ; file 013c
0120  891e1c01              mov      word ptr [0x11c], bx               ; file 0140
0124  890e2001              mov      word ptr [0x120], cx               ; file 0144
0128  89162401              mov      word ptr [0x124], dx               ; file 0148
012c  89362801              mov      word ptr [0x128], si               ; file 014c
0130  893e2c01              mov      word ptr [0x12c], di               ; file 0150
0134  892e3001              mov      word ptr [0x130], bp               ; file 0154
0138  9c                    pushf                                       ; file 0158
0139  0e                    push     cs                                 ; file 0159
013a  33db                  xor      bx, bx                             ; file 015a
013c  8edb                  mov      ds, bx                             ; file 015c
013e  0e                    push     cs                                 ; file 015e
013f  07                    pop      es                                 ; file 015f
0140  bf9600                mov      di, 0x96                           ; file 0160
0143  33f6                  xor      si, si                             ; file 0163
0145  fc                    cld                                         ; file 0165
0146  b91200                mov      cx, 0x12                           ; file 0166
0149  f3a5                  rep movsw word ptr es:[di], word ptr [si]    ; file 0169
014b  be8000                mov      si, 0x80                           ; file 016b
014e  b90400                mov      cx, 4                              ; file 016e
0151  f3a5                  rep movsw word ptr es:[di], word ptr [si]    ; file 0171
0153  b85715                mov      ax, 0x1557                         ; file 0173
0156  50                    push     ax                                 ; file 0176
0157  e8622e                call     0x2fbc                             ; file 0177
015a  2e803e812f00          cmp      byte ptr cs:[0x2f81], 0            ; file 017a
0160  fa                    cli                                         ; file 0180
0161  c7060c001829          mov      word ptr [0xc], 0x2918             ; file 0181
0167  c7060000372d          mov      word ptr [0], 0x2d37               ; file 0187
016d  c70610003a2d          mov      word ptr [0x10], 0x2d3a            ; file 018d
0173  c7061800082d          mov      word ptr [0x18], 0x2d08            ; file 0193
0179  c70620003f2d          mov      word ptr [0x20], 0x2d3f            ; file 0199
017f  8c0e0e00              mov      word ptr [0xe], cs                 ; file 019f
0183  8c0e0200              mov      word ptr [2], cs                   ; file 01a3
0187  8c0e1200              mov      word ptr [0x12], cs                ; file 01a7
018b  8c0e1a00              mov      word ptr [0x1a], cs                ; file 01ab
018f  8c0e2200              mov      word ptr [0x22], cs                ; file 01af
0193  fb                    sti                                         ; file 01b3
0194  8cc8                  mov      ax, cs                             ; file 01b4
0196  8ed8                  mov      ds, ax                             ; file 01b6
0198  a33a01                mov      word ptr [0x13a], ax               ; file 01b8
019b  e8342d                call     0x2ed2                             ; file 01bb
019e  bf1a2e                mov      di, 0x2e1a                         ; file 01be
01a1  e8532d                call     0x2ef7                             ; file 01c1
01a4  e8e72e                call     0x308e                             ; file 01c4
01a7  e8392f                call     0x30e3                             ; file 01c7
01aa  e89f10                call     0x124c                             ; file 01ca
01ad  0e                    push     cs                                 ; file 01cd
01ae  1f                    pop      ds                                 ; file 01ce
01af  7306                  jae      0x1b7                              ; file 01cf
01b1  baf836                mov      dx, 0x36f8                         ; file 01d1
01b4  e9dd2b                jmp      0x2d94                             ; file 01d4
01b7  e83712                call     0x13f1                             ; file 01d7
01ba  e81211                call     0x12cf                             ; file 01da
01bd  b8123d                mov      ax, 0x3d12                         ; file 01dd
01c0  803e5f0000            cmp      byte ptr [0x5f], 0                 ; file 01e0
01c5  7503                  jne      0x1ca                              ; file 01e5
01c7  b8003d                mov      ax, 0x3d00                         ; file 01e7
01ca  33db                  xor      bx, bx                             ; file 01ea
01cc  be4601                mov      si, 0x146                          ; file 01ec
01cf  ba0300                mov      dx, 3                              ; file 01ef
01d2  f6f3                  div      bl                                 ; file 01f2
01d4  0e                    push     cs                                 ; file 01f4
01d5  50                    push     ax                                 ; file 01f5
01d6  54                    push     sp                                 ; file 01f6
01d7  5d                    pop      bp                                 ; file 01f7
01d8  8be5                  mov      sp, bp                             ; file 01f8
01da  cb                    retf                                        ; file 01fa
