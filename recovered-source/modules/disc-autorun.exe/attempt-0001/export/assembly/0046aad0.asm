; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0046aad0 FUN_0046aad0
0046aad0	53	PUSH EBX
0046aad1	8bd8	MOV EBX,EAX
0046aad3	56	PUSH ESI
0046aad4	8b4320	MOV EAX,dword ptr [EBX + 0x20]
0046aad7	8b7014	MOV ESI,dword ptr [EAX + 0x14]
0046aada	ff560c	CALL dword ptr [ESI + 0xc]
0046aadd	85c0	TEST EAX,EAX
0046aadf	7510	JNZ 0x0046aaf1
0046aae1	8b4320	MOV EAX,dword ptr [EBX + 0x20]
0046aae4	8b10	MOV EDX,dword ptr [EAX]
0046aae6	c7421416000000	MOV dword ptr [EDX + 0x14],0x16
0046aaed	8b10	MOV EDX,dword ptr [EAX]
0046aaef	ff12	CALL dword ptr [EDX]
0046aaf1	8b0e	MOV ECX,dword ptr [ESI]
0046aaf3	894b10	MOV dword ptr [EBX + 0x10],ECX
0046aaf6	8b4604	MOV EAX,dword ptr [ESI + 0x4]
0046aaf9	894314	MOV dword ptr [EBX + 0x14],EAX
0046aafc	5e	POP ESI
0046aafd	5b	POP EBX
0046aafe	c3	RET
