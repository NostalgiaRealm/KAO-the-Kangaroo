; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00428060 FUN_00428060
00428060	8b442414	MOV EAX,dword ptr [ESP + 0x14]
00428064	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
00428068	8b542404	MOV EDX,dword ptr [ESP + 0x4]
0042806c	d900	FLD float ptr [EAX]
0042806e	dc4c240c	FMUL double ptr [ESP + 0xc]
00428072	d801	FADD float ptr [ECX]
00428074	d91a	FSTP float ptr [EDX]
00428076	d94004	FLD float ptr [EAX + 0x4]
00428079	dc4c240c	FMUL double ptr [ESP + 0xc]
0042807d	d84104	FADD float ptr [ECX + 0x4]
00428080	d95a04	FSTP float ptr [EDX + 0x4]
00428083	d94008	FLD float ptr [EAX + 0x8]
00428086	dc4c240c	FMUL double ptr [ESP + 0xc]
0042808a	d84108	FADD float ptr [ECX + 0x8]
0042808d	d95a08	FSTP float ptr [EDX + 0x8]
00428090	c3	RET
