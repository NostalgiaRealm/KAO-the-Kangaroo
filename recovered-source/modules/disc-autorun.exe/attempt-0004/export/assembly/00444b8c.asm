; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 00444b8c gap_routine_00444b8c
00444b8c	8b8028020000	MOV EAX,dword ptr [EAX + 0x228]
00444b92	8b08	MOV ECX,dword ptr [EAX]
00444b94	ff5108	CALL dword ptr [ECX + 0x8]
00444b97	c3	RET
