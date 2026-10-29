; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0041dac4 reviewed_launcher_0041dac4
0041dac4	8b4020	MOV EAX,dword ptr [EAX + 0x20]
0041dac7	8b4010	MOV EAX,dword ptr [EAX + 0x10]
0041daca	85c0	TEST EAX,EAX
0041dacc	7507	JNZ 0x0041dad5
0041dace	6a0b	PUSH 0xb
0041dad0	e81790feff	CALL 0x00406aec
0041dad5	c3	RET
