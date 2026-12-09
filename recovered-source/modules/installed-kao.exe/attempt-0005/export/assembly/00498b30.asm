; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00498b30 reviewed_ilt_target_00498b30
00498b30	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00498b34	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
00498b38	8b542404	MOV EDX,dword ptr [ESP + 0x4]
00498b3c	d900	FLD float ptr [EAX]
00498b3e	d821	FSUB float ptr [ECX]
00498b40	d91a	FSTP float ptr [EDX]
00498b42	d94004	FLD float ptr [EAX + 0x4]
00498b45	d86104	FSUB float ptr [ECX + 0x4]
00498b48	d95a04	FSTP float ptr [EDX + 0x4]
00498b4b	d94008	FLD float ptr [EAX + 0x8]
00498b4e	d86108	FSUB float ptr [ECX + 0x8]
00498b51	d95a08	FSTP float ptr [EDX + 0x8]
00498b54	d9400c	FLD float ptr [EAX + 0xc]
00498b57	d8610c	FSUB float ptr [ECX + 0xc]
00498b5a	d95a0c	FSTP float ptr [EDX + 0xc]
00498b5d	c3	RET
