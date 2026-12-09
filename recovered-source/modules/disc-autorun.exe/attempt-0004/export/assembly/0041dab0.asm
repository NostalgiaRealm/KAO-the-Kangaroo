; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0041dab0 reviewed_launcher_0041dab0
0041dab0	8b4020	MOV EAX,dword ptr [EAX + 0x20]
0041dab3	8b4014	MOV EAX,dword ptr [EAX + 0x14]
0041dab6	85c0	TEST EAX,EAX
0041dab8	7507	JNZ 0x0041dac1
0041daba	6a0c	PUSH 0xc
0041dabc	e82b90feff	CALL 0x00406aec
0041dac1	c3	RET
