; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042d990 reviewed_ilt_target_0042d990
0042d990	8b442408	MOV EAX,dword ptr [ESP + 0x8]
0042d994	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
0042d998	d900	FLD float ptr [EAX]
0042d99a	d9c0	FLD ST0
0042d99c	d8c9	FMUL ST1
0042d99e	dcc0	FADD ST0,ST0
0042d9a0	d82d7c704c00	FSUBR float ptr [0x004c707c]
0042d9a6	d919	FSTP float ptr [ECX]
0042d9a8	ddd8	FSTP ST0
0042d9aa	d94004	FLD float ptr [EAX + 0x4]
0042d9ad	d808	FMUL float ptr [EAX]
0042d9af	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042d9b5	d95910	FSTP float ptr [ECX + 0x10]
0042d9b8	d94008	FLD float ptr [EAX + 0x8]
0042d9bb	d808	FMUL float ptr [EAX]
0042d9bd	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042d9c3	d95920	FSTP float ptr [ECX + 0x20]
0042d9c6	d900	FLD float ptr [EAX]
0042d9c8	d8480c	FMUL float ptr [EAX + 0xc]
0042d9cb	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042d9d1	d95930	FSTP float ptr [ECX + 0x30]
0042d9d4	d94004	FLD float ptr [EAX + 0x4]
0042d9d7	d808	FMUL float ptr [EAX]
0042d9d9	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042d9df	d95904	FSTP float ptr [ECX + 0x4]
0042d9e2	d94004	FLD float ptr [EAX + 0x4]
0042d9e5	d9c0	FLD ST0
0042d9e7	d8c9	FMUL ST1
0042d9e9	dcc0	FADD ST0,ST0
0042d9eb	d82d7c704c00	FSUBR float ptr [0x004c707c]
0042d9f1	d95914	FSTP float ptr [ECX + 0x14]
0042d9f4	ddd8	FSTP ST0
0042d9f6	d94004	FLD float ptr [EAX + 0x4]
0042d9f9	d84808	FMUL float ptr [EAX + 0x8]
0042d9fc	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042da02	d95924	FSTP float ptr [ECX + 0x24]
0042da05	d94004	FLD float ptr [EAX + 0x4]
0042da08	d8480c	FMUL float ptr [EAX + 0xc]
0042da0b	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042da11	d95934	FSTP float ptr [ECX + 0x34]
0042da14	d94008	FLD float ptr [EAX + 0x8]
0042da17	d808	FMUL float ptr [EAX]
0042da19	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042da1f	d95908	FSTP float ptr [ECX + 0x8]
0042da22	d94004	FLD float ptr [EAX + 0x4]
0042da25	d84808	FMUL float ptr [EAX + 0x8]
0042da28	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042da2e	d95918	FSTP float ptr [ECX + 0x18]
0042da31	d94008	FLD float ptr [EAX + 0x8]
0042da34	d9c0	FLD ST0
0042da36	d8c9	FMUL ST1
0042da38	dcc0	FADD ST0,ST0
0042da3a	d82d7c704c00	FSUBR float ptr [0x004c707c]
0042da40	d95928	FSTP float ptr [ECX + 0x28]
0042da43	ddd8	FSTP ST0
0042da45	d94008	FLD float ptr [EAX + 0x8]
0042da48	d8480c	FMUL float ptr [EAX + 0xc]
0042da4b	33c0	XOR EAX,EAX
0042da4d	c7413c0000803f	MOV dword ptr [ECX + 0x3c],0x3f800000
0042da54	89410c	MOV dword ptr [ECX + 0xc],EAX
0042da57	89411c	MOV dword ptr [ECX + 0x1c],EAX
0042da5a	d80dbc764c00	FMUL float ptr [0x004c76bc]
0042da60	89412c	MOV dword ptr [ECX + 0x2c],EAX
0042da63	d95938	FSTP float ptr [ECX + 0x38]
0042da66	c3	RET
