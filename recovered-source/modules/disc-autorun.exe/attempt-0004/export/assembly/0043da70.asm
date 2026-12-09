; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0043da70 gap_routine_0043da70
0043da70	3a5030	CMP DL,byte ptr [EAX + 0x30]
0043da73	740a	JZ 0x0043da7f
0043da75	885030	MOV byte ptr [EAX + 0x30],DL
0043da78	b201	MOV DL,0x1
0043da7a	8b08	MOV ECX,dword ptr [EAX]
0043da7c	ff5138	CALL dword ptr [ECX + 0x38]
0043da7f	c3	RET
