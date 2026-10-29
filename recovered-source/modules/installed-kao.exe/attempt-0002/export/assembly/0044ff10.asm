; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0044ff10 reviewed_ilt_target_0044ff10
0044ff10	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
0044ff14	8b442408	MOV EAX,dword ptr [ESP + 0x8]
0044ff18	8b542404	MOV EDX,dword ptr [ESP + 0x4]
0044ff1c	d94104	FLD float ptr [ECX + 0x4]
0044ff1f	d86004	FSUB float ptr [EAX + 0x4]
0044ff22	d91a	FSTP float ptr [EDX]
0044ff24	d94108	FLD float ptr [ECX + 0x8]
0044ff27	d86008	FSUB float ptr [EAX + 0x8]
0044ff2a	d95a04	FSTP float ptr [EDX + 0x4]
0044ff2d	d9410c	FLD float ptr [ECX + 0xc]
0044ff30	d8600c	FSUB float ptr [EAX + 0xc]
0044ff33	d95a08	FSTP float ptr [EDX + 0x8]
0044ff36	c3	RET
