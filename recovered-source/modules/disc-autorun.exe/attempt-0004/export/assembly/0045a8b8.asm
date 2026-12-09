; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045a8b8 gap_routine_0045a8b8
0045a8b8	8b08	MOV ECX,dword ptr [EAX]
0045a8ba	c7411443000000	MOV dword ptr [ECX + 0x14],0x43
0045a8c1	895118	MOV dword ptr [ECX + 0x18],EDX
0045a8c4	8b10	MOV EDX,dword ptr [EAX]
0045a8c6	ff12	CALL dword ptr [EDX]
0045a8c8	c3	RET
