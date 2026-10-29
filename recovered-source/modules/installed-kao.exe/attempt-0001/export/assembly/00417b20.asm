; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00417b20 FUN_00417b20
00417b20	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
00417b24	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00417b28	d94108	FLD float ptr [ECX + 0x8]
00417b2b	d84808	FMUL float ptr [EAX + 0x8]
00417b2e	d94104	FLD float ptr [ECX + 0x4]
00417b31	d84804	FMUL float ptr [EAX + 0x4]
00417b34	dec1	FADDP
00417b36	d901	FLD float ptr [ECX]
00417b38	d808	FMUL float ptr [EAX]
00417b3a	dec1	FADDP
00417b3c	d8400c	FADD float ptr [EAX + 0xc]
00417b3f	c3	RET
