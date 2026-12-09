; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0048ecf0 FUN_0048ecf0
0048ecf0	83ec0c	SUB ESP,0xc
0048ecf3	53	PUSH EBX
0048ecf4	56	PUSH ESI
0048ecf5	8b742418	MOV ESI,dword ptr [ESP + 0x18]
0048ecf9	57	PUSH EDI
0048ecfa	33ff	XOR EDI,EDI
0048ecfc	d94610	FLD float ptr [ESI + 0x10]
0048ecff	dc1dc0774c00	FCOMP double ptr [0x004c77c0]
0048ed05	897e4c	MOV dword ptr [ESI + 0x4c],EDI
0048ed08	dfe0	FNSTSW AX
0048ed0a	f6c440	TEST AH,0x40
0048ed0d	7515	JNZ 0x0048ed24
0048ed0f	e8b22af7ff	CALL 0x004017c6
0048ed14	dc0d28794c00	FMUL double ptr [0x004c7928]
0048ed1a	c74610000080bf	MOV dword ptr [ESI + 0x10],0xbf800000
0048ed21	d95e0c	FSTP float ptr [ESI + 0xc]
0048ed24	8b442420	MOV EAX,dword ptr [ESP + 0x20]
0048ed28	897c2410	MOV dword ptr [ESP + 0x10],EDI
0048ed2c	8b5034	MOV EDX,dword ptr [EAX + 0x34]
0048ed2f	8b4840	MOV ECX,dword ptr [EAX + 0x40]
0048ed32	8954240c	MOV dword ptr [ESP + 0xc],EDX
0048ed36	8b503c	MOV EDX,dword ptr [EAX + 0x3c]
0048ed39	df6c240c	FILD qword ptr [ESP + 0xc]
0048ed3d	8954240c	MOV dword ptr [ESP + 0xc],EDX
0048ed41	897c2410	MOV dword ptr [ESP + 0x10],EDI
0048ed45	8b5038	MOV EDX,dword ptr [EAX + 0x38]
0048ed48	dc0d10754c00	FMUL double ptr [0x004c7510]
0048ed4e	2bd1	SUB EDX,ECX
0048ed50	da74240c	FIDIV dword ptr [ESP + 0xc]
0048ed54	8954240c	MOV dword ptr [ESP + 0xc],EDX
0048ed58	897c2410	MOV dword ptr [ESP + 0x10],EDI
0048ed5c	8bd6	MOV EDX,ESI
0048ed5e	d9fe	FSIN
0048ed60	da4c240c	FIMUL dword ptr [ESP + 0xc]
0048ed64	894c240c	MOV dword ptr [ESP + 0xc],ECX
0048ed68	897c2410	MOV dword ptr [ESP + 0x10],EDI
0048ed6c	8bc8	MOV ECX,EAX
0048ed6e	da44240c	FIADD dword ptr [ESP + 0xc]
0048ed72	8b19	MOV EBX,dword ptr [ECX]
0048ed74	891a	MOV dword ptr [EDX],EBX
0048ed76	8b5904	MOV EBX,dword ptr [ECX + 0x4]
0048ed79	d9460c	FLD float ptr [ESI + 0xc]
0048ed7c	dc0d087a4c00	FMUL double ptr [0x004c7a08]
0048ed82	895a04	MOV dword ptr [EDX + 0x4],EBX
0048ed85	8b4908	MOV ECX,dword ptr [ECX + 0x8]
0048ed88	c7463c00008c42	MOV dword ptr [ESI + 0x3c],0x428c0000
0048ed8f	c74644ffffff00	MOV dword ptr [ESI + 0x44],0xffffff
0048ed96	d9c0	FLD ST0
0048ed98	d9fe	FSIN
0048ed9a	894a08	MOV dword ptr [EDX + 0x8],ECX
0048ed9d	8b4e54	MOV ECX,dword ptr [ESI + 0x54]
0048eda0	83f9ff	CMP ECX,-0x1
0048eda3	d9c2	FLD ST2
0048eda5	dec9	FMULP
0048eda7	d95c240c	FSTP float ptr [ESP + 0xc]
0048edab	db4648	FILD dword ptr [ESI + 0x48]
0048edae	dc0dc0764c00	FMUL double ptr [0x004c76c0]
0048edb4	d95c2410	FSTP float ptr [ESP + 0x10]
0048edb8	d9ff	FCOS
0048edba	d9c9	FXCH
0048edbc	dec9	FMULP
0048edbe	d944240c	FLD float ptr [ESP + 0xc]
0048edc2	d806	FADD float ptr [ESI]
0048edc4	d91e	FSTP float ptr [ESI]
0048edc6	d9442410	FLD float ptr [ESP + 0x10]
0048edca	d84604	FADD float ptr [ESI + 0x4]
0048edcd	d95e04	FSTP float ptr [ESI + 0x4]
0048edd0	d84608	FADD float ptr [ESI + 0x8]
0048edd3	d95e08	FSTP float ptr [ESI + 0x8]
0048edd6	7527	JNZ 0x0048edff
0048edd8	bb01000000	MOV EBX,0x1
0048eddd	895e58	MOV dword ptr [ESI + 0x58],EBX
0048ede0	8b1500cc5800	MOV EDX,dword ptr [0x0058cc00]
0048ede6	8b404c	MOV EAX,dword ptr [EAX + 0x4c]
0048ede9	52	PUSH EDX
0048edea	50	PUSH EAX
0048edeb	e88d3bf7ff	CALL 0x0040297d
0048edf0	894654	MOV dword ptr [ESI + 0x54],EAX
0048edf3	897834	MOV dword ptr [EAX + 0x34],EDI
0048edf6	8b4e54	MOV ECX,dword ptr [ESI + 0x54]
0048edf9	83c408	ADD ESP,0x8
0048edfc	88593e	MOV byte ptr [ECX + 0x3e],BL
0048edff	5f	POP EDI
0048ee00	5e	POP ESI
0048ee01	5b	POP EBX
0048ee02	83c40c	ADD ESP,0xc
0048ee05	c3	RET
