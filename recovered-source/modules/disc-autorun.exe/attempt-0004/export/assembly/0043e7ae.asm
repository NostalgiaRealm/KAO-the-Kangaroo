; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0043e7ae gap_routine_0043e7ae
0043e7ae	8bc0	MOV EAX,EAX
0043e7b0	83e27f	AND EDX,0x7f
0043e7b3	8a9234b84700	MOV DL,byte ptr [EDX + 0x47b834]
0043e7b9	8b4028	MOV EAX,dword ptr [EAX + 0x28]
0043e7bc	88502f	MOV byte ptr [EAX + 0x2f],DL
0043e7bf	c3	RET
