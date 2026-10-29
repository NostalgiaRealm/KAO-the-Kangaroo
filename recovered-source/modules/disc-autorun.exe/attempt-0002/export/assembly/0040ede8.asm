; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0040ede8 FUN_0040ede8
0040ede8	55	PUSH EBP
0040ede9	8bec	MOV EBP,ESP
0040edeb	53	PUSH EBX
0040edec	8b5d08	MOV EBX,dword ptr [EBP + 0x8]
0040edef	8903	MOV dword ptr [EBX],EAX
0040edf1	895304	MOV dword ptr [EBX + 0x4],EDX
0040edf4	894b08	MOV dword ptr [EBX + 0x8],ECX
0040edf7	8b450c	MOV EAX,dword ptr [EBP + 0xc]
0040edfa	89430c	MOV dword ptr [EBX + 0xc],EAX
0040edfd	5b	POP EBX
0040edfe	5d	POP EBP
0040edff	c20800	RET 0x8
