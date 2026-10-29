; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b6bbc FUN_004b6bbc
004b6bbc	52	PUSH EDX
004b6bbd	83ec30	SUB ESP,0x30
004b6bc0	db7c2418	FSTP extended double ptr [ESP + 0x18]
004b6bc4	db3c24	FSTP extended double ptr [ESP]
004b6bc7	33d2	XOR EDX,EDX
004b6bc9	8b442406	MOV EAX,dword ptr [ESP + 0x6]
004b6bcd	a90000ff7f	TEST EAX,0x7fff0000
004b6bd2	740a	JZ 0x004b6bde
004b6bd4	e8ddfdffff	CALL 0x004b69b6
004b6bd9	83c430	ADD ESP,0x30
004b6bdc	5a	POP EDX
004b6bdd	c3	RET
004b6bde	db2c24	FLD extended double ptr [ESP]
004b6be1	db6c2418	FLD extended double ptr [ESP + 0x18]
004b6be5	8b0424	MOV EAX,dword ptr [ESP]
004b6be8	0b442404	OR EAX,dword ptr [ESP + 0x4]
004b6bec	7479	JZ 0x004b6c67
004b6bee	d9c9	FXCH
004b6bf0	db7c240c	FSTP extended double ptr [ESP + 0xc]
004b6bf4	db2c24	FLD extended double ptr [ESP]
004b6bf7	d9c9	FXCH
004b6bf9	83ca02	OR EDX,0x2
004b6bfc	d97c2424	FNSTCW word ptr [ESP + 0x24]
004b6c00	8b442424	MOV EAX,dword ptr [ESP + 0x24]
004b6c04	0d3f030000	OR EAX,0x33f
004b6c09	89442428	MOV dword ptr [ESP + 0x28],EAX
004b6c0d	d96c2428	FLDCW word ptr [ESP + 0x28]
004b6c11	8b442420	MOV EAX,dword ptr [ESP + 0x20]
004b6c15	25ff7f0000	AND EAX,0x7fff
004b6c1a	3dbe7f0000	CMP EAX,0x7fbe
004b6c1f	7718	JA 0x004b6c39
004b6c21	83ca01	OR EDX,0x1
004b6c24	dc0dc4074e00	FMUL double ptr [0x004e07c4]
004b6c2a	db7c2418	FSTP extended double ptr [ESP + 0x18]
004b6c2e	dc0dc4074e00	FMUL double ptr [0x004e07c4]
004b6c34	db3c24	FSTP extended double ptr [ESP]
004b6c37	eb20	JMP 0x004b6c59
004b6c39	d97c2424	FNSTCW word ptr [ESP + 0x24]
004b6c3d	8b442424	MOV EAX,dword ptr [ESP + 0x24]
004b6c41	0d00030000	OR EAX,0x300
004b6c46	89442428	MOV dword ptr [ESP + 0x28],EAX
004b6c4a	d96c2428	FLDCW word ptr [ESP + 0x28]
004b6c4e	ddd8	FSTP ST0
004b6c50	dc0dc4074e00	FMUL double ptr [0x004e07c4]
004b6c56	db3c24	FSTP extended double ptr [ESP]
004b6c59	d96c2424	FLDCW word ptr [ESP + 0x24]
004b6c5d	e854fdffff	CALL 0x004b69b6
004b6c62	83c430	ADD ESP,0x30
004b6c65	5a	POP EDX
004b6c66	c3	RET
004b6c67	d9f8	FPREM
004b6c69	83c430	ADD ESP,0x30
004b6c6c	5a	POP EDX
004b6c6d	c3	RET
