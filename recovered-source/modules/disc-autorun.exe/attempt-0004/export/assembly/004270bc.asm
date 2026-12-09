; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 004270bc reviewed_launcher_004270bc
004270bc	66837a0600	CMP word ptr [EDX + 0x6],0x0
004270c1	7508	JNZ 0x004270cb
004270c3	8b10	MOV EDX,dword ptr [EAX]
004270c5	ff92bc000000	CALL dword ptr [EDX + 0xbc]
004270cb	c3	RET
