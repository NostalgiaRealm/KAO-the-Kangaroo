; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00494dd0 reviewed_ilt_target_00494dd0
00494dd0	56	PUSH ESI
00494dd1	8b742414	MOV ESI,dword ptr [ESP + 0x14]
00494dd5	85f6	TEST ESI,ESI
00494dd7	7e5e	JLE 0x00494e37
00494dd9	8b4c2410	MOV ECX,dword ptr [ESP + 0x10]
00494ddd	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00494de1	8b542408	MOV EDX,dword ptr [ESP + 0x8]
00494de5	d900	FLD float ptr [EAX]
00494de7	d809	FMUL float ptr [ECX]
00494de9	d94110	FLD float ptr [ECX + 0x10]
00494dec	d84804	FMUL float ptr [EAX + 0x4]
00494def	83c210	ADD EDX,0x10
00494df2	83c010	ADD EAX,0x10
00494df5	4e	DEC ESI
00494df6	dec1	FADDP
00494df8	d940f8	FLD float ptr [EAX + -0x8]
00494dfb	d84920	FMUL float ptr [ECX + 0x20]
00494dfe	dec1	FADDP
00494e00	d95af0	FSTP float ptr [EDX + -0x10]
00494e03	d94124	FLD float ptr [ECX + 0x24]
00494e06	d848f8	FMUL float ptr [EAX + -0x8]
00494e09	d94114	FLD float ptr [ECX + 0x14]
00494e0c	d848f4	FMUL float ptr [EAX + -0xc]
00494e0f	dec1	FADDP
00494e11	d940f0	FLD float ptr [EAX + -0x10]
00494e14	d84904	FMUL float ptr [ECX + 0x4]
00494e17	dec1	FADDP
00494e19	d95af4	FSTP float ptr [EDX + -0xc]
00494e1c	d94128	FLD float ptr [ECX + 0x28]
00494e1f	d848f8	FMUL float ptr [EAX + -0x8]
00494e22	d94118	FLD float ptr [ECX + 0x18]
00494e25	d848f4	FMUL float ptr [EAX + -0xc]
00494e28	dec1	FADDP
00494e2a	d940f0	FLD float ptr [EAX + -0x10]
00494e2d	d84908	FMUL float ptr [ECX + 0x8]
00494e30	dec1	FADDP
00494e32	d95af8	FSTP float ptr [EDX + -0x8]
00494e35	75ae	JNZ 0x00494de5
00494e37	5e	POP ESI
00494e38	c3	RET
