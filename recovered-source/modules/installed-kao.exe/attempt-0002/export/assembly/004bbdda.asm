; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bbdda FUN_004bbdda
004bbdda	55	PUSH EBP
004bbddb	8bec	MOV EBP,ESP
004bbddd	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbde0	33c0	XOR EAX,EAX
004bbde2	53	PUSH EBX
004bbde3	56	PUSH ESI
004bbde4	894104	MOV dword ptr [ECX + 0x4],EAX
004bbde7	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbdea	57	PUSH EDI
004bbdeb	6a01	PUSH 0x1
004bbded	894108	MOV dword ptr [ECX + 0x8],EAX
004bbdf0	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbdf3	5b	POP EBX
004bbdf4	89410c	MOV dword ptr [ECX + 0xc],EAX
004bbdf7	8a4d10	MOV CL,byte ptr [EBP + 0x10]
004bbdfa	f6c110	TEST CL,0x10
004bbdfd	740d	JZ 0x004bbe0c
004bbdff	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe02	c745108f0000c0	MOV dword ptr [EBP + 0x10],0xc000008f
004bbe09	095804	OR dword ptr [EAX + 0x4],EBX
004bbe0c	f6c102	TEST CL,0x2
004bbe0f	740e	JZ 0x004bbe1f
004bbe11	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe14	c74510930000c0	MOV dword ptr [EBP + 0x10],0xc0000093
004bbe1b	83480402	OR dword ptr [EAX + 0x4],0x2
004bbe1f	84cb	TEST BL,CL
004bbe21	740e	JZ 0x004bbe31
004bbe23	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe26	c74510910000c0	MOV dword ptr [EBP + 0x10],0xc0000091
004bbe2d	83480404	OR dword ptr [EAX + 0x4],0x4
004bbe31	f6c104	TEST CL,0x4
004bbe34	740e	JZ 0x004bbe44
004bbe36	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe39	c745108e0000c0	MOV dword ptr [EBP + 0x10],0xc000008e
004bbe40	83480408	OR dword ptr [EAX + 0x4],0x8
004bbe44	f6c108	TEST CL,0x8
004bbe47	740e	JZ 0x004bbe57
004bbe49	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe4c	c74510900000c0	MOV dword ptr [EBP + 0x10],0xc0000090
004bbe53	83480410	OR dword ptr [EAX + 0x4],0x10
004bbe57	8b750c	MOV ESI,dword ptr [EBP + 0xc]
004bbe5a	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe5d	6a02	PUSH 0x2
004bbe5f	8b0e	MOV ECX,dword ptr [ESI]
004bbe61	8b5008	MOV EDX,dword ptr [EAX + 0x8]
004bbe64	f7d1	NOT ECX
004bbe66	23cb	AND ECX,EBX
004bbe68	83e2ef	AND EDX,0xffffffef
004bbe6b	c1e104	SHL ECX,0x4
004bbe6e	0bca	OR ECX,EDX
004bbe70	5f	POP EDI
004bbe71	894808	MOV dword ptr [EAX + 0x8],ECX
004bbe74	8b0e	MOV ECX,dword ptr [ESI]
004bbe76	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe79	f7d1	NOT ECX
004bbe7b	8b5008	MOV EDX,dword ptr [EAX + 0x8]
004bbe7e	83e104	AND ECX,0x4
004bbe81	d1e1	SHL ECX,0x1
004bbe83	83e2f7	AND EDX,0xfffffff7
004bbe86	0bca	OR ECX,EDX
004bbe88	894808	MOV dword ptr [EAX + 0x8],ECX
004bbe8b	8b0e	MOV ECX,dword ptr [ESI]
004bbe8d	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbe90	f7d1	NOT ECX
004bbe92	8b5008	MOV EDX,dword ptr [EAX + 0x8]
004bbe95	d1e9	SHR ECX,0x1
004bbe97	83e104	AND ECX,0x4
004bbe9a	83e2fb	AND EDX,0xfffffffb
004bbe9d	0bca	OR ECX,EDX
004bbe9f	894808	MOV dword ptr [EAX + 0x8],ECX
004bbea2	8b0e	MOV ECX,dword ptr [ESI]
004bbea4	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbea7	f7d1	NOT ECX
004bbea9	8b5008	MOV EDX,dword ptr [EAX + 0x8]
004bbeac	c1e903	SHR ECX,0x3
004bbeaf	23cf	AND ECX,EDI
004bbeb1	83e2fd	AND EDX,0xfffffffd
004bbeb4	0bca	OR ECX,EDX
004bbeb6	894808	MOV dword ptr [EAX + 0x8],ECX
004bbeb9	8b0e	MOV ECX,dword ptr [ESI]
004bbebb	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbebe	f7d1	NOT ECX
004bbec0	8b5008	MOV EDX,dword ptr [EAX + 0x8]
004bbec3	c1e905	SHR ECX,0x5
004bbec6	23cb	AND ECX,EBX
004bbec8	83e2fe	AND EDX,0xfffffffe
004bbecb	0bca	OR ECX,EDX
004bbecd	894808	MOV dword ptr [EAX + 0x8],ECX
004bbed0	e889060000	CALL 0x004bc55e
004bbed5	84c3	TEST BL,AL
004bbed7	7407	JZ 0x004bbee0
004bbed9	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbedc	83490c10	OR dword ptr [ECX + 0xc],0x10
004bbee0	a804	TEST AL,0x4
004bbee2	7407	JZ 0x004bbeeb
004bbee4	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbee7	83490c08	OR dword ptr [ECX + 0xc],0x8
004bbeeb	a808	TEST AL,0x8
004bbeed	7407	JZ 0x004bbef6
004bbeef	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbef2	83490c04	OR dword ptr [ECX + 0xc],0x4
004bbef6	a810	TEST AL,0x10
004bbef8	7406	JZ 0x004bbf00
004bbefa	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bbefd	09790c	OR dword ptr [ECX + 0xc],EDI
004bbf00	a820	TEST AL,0x20
004bbf02	7406	JZ 0x004bbf0a
004bbf04	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf07	09580c	OR dword ptr [EAX + 0xc],EBX
004bbf0a	8b06	MOV EAX,dword ptr [ESI]
004bbf0c	b9000c0000	MOV ECX,0xc00
004bbf11	23c1	AND EAX,ECX
004bbf13	7434	JZ 0x004bbf49
004bbf15	3d00040000	CMP EAX,0x400
004bbf1a	741f	JZ 0x004bbf3b
004bbf1c	3d00080000	CMP EAX,0x800
004bbf21	740c	JZ 0x004bbf2f
004bbf23	3bc1	CMP EAX,ECX
004bbf25	7528	JNZ 0x004bbf4f
004bbf27	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf2a	830803	OR dword ptr [EAX],0x3
004bbf2d	eb20	JMP 0x004bbf4f
004bbf2f	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf32	8b08	MOV ECX,dword ptr [EAX]
004bbf34	83e1fe	AND ECX,0xfffffffe
004bbf37	0bcf	OR ECX,EDI
004bbf39	eb0a	JMP 0x004bbf45
004bbf3b	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf3e	8b08	MOV ECX,dword ptr [EAX]
004bbf40	83e1fd	AND ECX,0xfffffffd
004bbf43	0bcb	OR ECX,EBX
004bbf45	8908	MOV dword ptr [EAX],ECX
004bbf47	eb06	JMP 0x004bbf4f
004bbf49	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf4c	8320fc	AND dword ptr [EAX],0xfffffffc
004bbf4f	8b06	MOV EAX,dword ptr [ESI]
004bbf51	b900030000	MOV ECX,0x300
004bbf56	23c1	AND EAX,ECX
004bbf58	7420	JZ 0x004bbf7a
004bbf5a	3d00020000	CMP EAX,0x200
004bbf5f	740c	JZ 0x004bbf6d
004bbf61	3bc1	CMP EAX,ECX
004bbf63	7522	JNZ 0x004bbf87
004bbf65	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf68	8320e3	AND dword ptr [EAX],0xffffffe3
004bbf6b	eb1a	JMP 0x004bbf87
004bbf6d	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf70	8b08	MOV ECX,dword ptr [EAX]
004bbf72	83e1e7	AND ECX,0xffffffe7
004bbf75	83c904	OR ECX,0x4
004bbf78	eb0b	JMP 0x004bbf85
004bbf7a	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf7d	8b08	MOV ECX,dword ptr [EAX]
004bbf7f	83e1eb	AND ECX,0xffffffeb
004bbf82	83c908	OR ECX,0x8
004bbf85	8908	MOV dword ptr [EAX],ECX
004bbf87	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbf8a	8b4d14	MOV ECX,dword ptr [EBP + 0x14]
004bbf8d	81e1ff0f0000	AND ECX,0xfff
004bbf93	8b10	MOV EDX,dword ptr [EAX]
004bbf95	c1e105	SHL ECX,0x5
004bbf98	81e21f00feff	AND EDX,0xfffe001f
004bbf9e	0bca	OR ECX,EDX
004bbfa0	8908	MOV dword ptr [EAX],ECX
004bbfa2	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfa5	095820	OR dword ptr [EAX + 0x20],EBX
004bbfa8	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfab	8b4820	MOV ECX,dword ptr [EAX + 0x20]
004bbfae	83e1e3	AND ECX,0xffffffe3
004bbfb1	0bcf	OR ECX,EDI
004bbfb3	894820	MOV dword ptr [EAX + 0x20],ECX
004bbfb6	8b4518	MOV EAX,dword ptr [EBP + 0x18]
004bbfb9	dd00	FLD double ptr [EAX]
004bbfbb	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfbe	dd5810	FSTP double ptr [EAX + 0x10]
004bbfc1	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfc4	095850	OR dword ptr [EAX + 0x50],EBX
004bbfc7	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfca	8b4850	MOV ECX,dword ptr [EAX + 0x50]
004bbfcd	83e1e3	AND ECX,0xffffffe3
004bbfd0	0bcf	OR ECX,EDI
004bbfd2	8b7d1c	MOV EDI,dword ptr [EBP + 0x1c]
004bbfd5	894850	MOV dword ptr [EAX + 0x50],ECX
004bbfd8	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbfdb	dd07	FLD double ptr [EDI]
004bbfdd	dd5840	FSTP double ptr [EAX + 0x40]
004bbfe0	e887050000	CALL 0x004bc56c
004bbfe5	8d4508	LEA EAX,[EBP + 0x8]
004bbfe8	50	PUSH EAX
004bbfe9	53	PUSH EBX
004bbfea	6a00	PUSH 0x0
004bbfec	ff7510	PUSH dword ptr [EBP + 0x10]
004bbfef	ff1588b06400	CALL dword ptr [0x0064b088]
004bbff5	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bbff8	f6400810	TEST byte ptr [EAX + 0x8],0x10
004bbffc	7403	JZ 0x004bc001
004bbffe	8326fe	AND dword ptr [ESI],0xfffffffe
004bc001	f6400808	TEST byte ptr [EAX + 0x8],0x8
004bc005	7403	JZ 0x004bc00a
004bc007	8326fb	AND dword ptr [ESI],0xfffffffb
004bc00a	f6400804	TEST byte ptr [EAX + 0x8],0x4
004bc00e	7403	JZ 0x004bc013
004bc010	8326f7	AND dword ptr [ESI],0xfffffff7
004bc013	f6400802	TEST byte ptr [EAX + 0x8],0x2
004bc017	7403	JZ 0x004bc01c
004bc019	8326ef	AND dword ptr [ESI],0xffffffef
004bc01c	845808	TEST byte ptr [EAX + 0x8],BL
004bc01f	7403	JZ 0x004bc024
004bc021	8326df	AND dword ptr [ESI],0xffffffdf
004bc024	8b08	MOV ECX,dword ptr [EAX]
004bc026	bafff3ffff	MOV EDX,0xfffff3ff
004bc02b	83e103	AND ECX,0x3
004bc02e	83e900	SUB ECX,0x0
004bc031	7425	JZ 0x004bc058
004bc033	49	DEC ECX
004bc034	7416	JZ 0x004bc04c
004bc036	49	DEC ECX
004bc037	7409	JZ 0x004bc042
004bc039	49	DEC ECX
004bc03a	751e	JNZ 0x004bc05a
004bc03c	804e010c	OR byte ptr [ESI + 0x1],0xc
004bc040	eb18	JMP 0x004bc05a
004bc042	8b0e	MOV ECX,dword ptr [ESI]
004bc044	80e5fb	AND CH,0xfb
004bc047	80cd08	OR CH,0x8
004bc04a	eb08	JMP 0x004bc054
004bc04c	8b0e	MOV ECX,dword ptr [ESI]
004bc04e	80e5f7	AND CH,0xf7
004bc051	80cd04	OR CH,0x4
004bc054	890e	MOV dword ptr [ESI],ECX
004bc056	eb02	JMP 0x004bc05a
004bc058	2116	AND dword ptr [ESI],EDX
004bc05a	8b08	MOV ECX,dword ptr [EAX]
004bc05c	c1e902	SHR ECX,0x2
004bc05f	83e107	AND ECX,0x7
004bc062	83e900	SUB ECX,0x0
004bc065	7413	JZ 0x004bc07a
004bc067	49	DEC ECX
004bc068	7407	JZ 0x004bc071
004bc06a	49	DEC ECX
004bc06b	7516	JNZ 0x004bc083
004bc06d	2116	AND dword ptr [ESI],EDX
004bc06f	eb12	JMP 0x004bc083
004bc071	8b0e	MOV ECX,dword ptr [ESI]
004bc073	23ca	AND ECX,EDX
004bc075	80cd02	OR CH,0x2
004bc078	eb07	JMP 0x004bc081
004bc07a	8b0e	MOV ECX,dword ptr [ESI]
004bc07c	23ca	AND ECX,EDX
004bc07e	80cd03	OR CH,0x3
004bc081	890e	MOV dword ptr [ESI],ECX
004bc083	dd4040	FLD double ptr [EAX + 0x40]
004bc086	dd1f	FSTP double ptr [EDI]
004bc088	5f	POP EDI
004bc089	5e	POP ESI
004bc08a	5b	POP EBX
004bc08b	5d	POP EBP
004bc08c	c3	RET
