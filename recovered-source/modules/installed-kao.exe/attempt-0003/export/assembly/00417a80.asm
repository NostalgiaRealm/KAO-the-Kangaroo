; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00417a80 FUN_00417a80
00417a80	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00417a84	8b4c2414	MOV ECX,dword ptr [ESP + 0x14]
00417a88	8b542404	MOV EDX,dword ptr [ESP + 0x4]
00417a8c	d900	FLD float ptr [EAX]
00417a8e	d901	FLD float ptr [ECX]
00417a90	dc4c240c	FMUL double ptr [ESP + 0xc]
00417a94	dee9	FSUBP
00417a96	d91a	FSTP float ptr [EDX]
00417a98	d94004	FLD float ptr [EAX + 0x4]
00417a9b	d94104	FLD float ptr [ECX + 0x4]
00417a9e	dc4c240c	FMUL double ptr [ESP + 0xc]
00417aa2	dee9	FSUBP
00417aa4	d95a04	FSTP float ptr [EDX + 0x4]
00417aa7	d94008	FLD float ptr [EAX + 0x8]
00417aaa	d94108	FLD float ptr [ECX + 0x8]
00417aad	dc4c240c	FMUL double ptr [ESP + 0xc]
00417ab1	dee9	FSUBP
00417ab3	d95a08	FSTP float ptr [EDX + 0x8]
00417ab6	c3	RET
