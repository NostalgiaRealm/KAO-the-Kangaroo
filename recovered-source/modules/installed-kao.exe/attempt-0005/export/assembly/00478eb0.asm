; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00478eb0 FUN_00478eb0
00478eb0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00478eb4	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
00478eb8	8b542404	MOV EDX,dword ptr [ESP + 0x4]
00478ebc	d900	FLD float ptr [EAX]
00478ebe	d801	FADD float ptr [ECX]
00478ec0	d91a	FSTP float ptr [EDX]
00478ec2	d94004	FLD float ptr [EAX + 0x4]
00478ec5	d84104	FADD float ptr [ECX + 0x4]
00478ec8	d95a04	FSTP float ptr [EDX + 0x4]
00478ecb	d94008	FLD float ptr [EAX + 0x8]
00478ece	d84108	FADD float ptr [ECX + 0x8]
00478ed1	d95a08	FSTP float ptr [EDX + 0x8]
00478ed4	c3	RET
