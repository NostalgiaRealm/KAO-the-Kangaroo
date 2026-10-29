; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00498af0 reviewed_ilt_target_00498af0
00498af0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00498af4	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
00498af8	8b542404	MOV EDX,dword ptr [ESP + 0x4]
00498afc	d900	FLD float ptr [EAX]
00498afe	d801	FADD float ptr [ECX]
00498b00	d91a	FSTP float ptr [EDX]
00498b02	d94004	FLD float ptr [EAX + 0x4]
00498b05	d84104	FADD float ptr [ECX + 0x4]
00498b08	d95a04	FSTP float ptr [EDX + 0x4]
00498b0b	d94008	FLD float ptr [EAX + 0x8]
00498b0e	d84108	FADD float ptr [ECX + 0x8]
00498b11	d95a08	FSTP float ptr [EDX + 0x8]
00498b14	d9400c	FLD float ptr [EAX + 0xc]
00498b17	d8410c	FADD float ptr [ECX + 0xc]
00498b1a	d95a0c	FSTP float ptr [EDX + 0xc]
00498b1d	c3	RET
