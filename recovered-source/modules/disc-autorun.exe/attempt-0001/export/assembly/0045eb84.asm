; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045eb84 FUN_0045eb84
0045eb84	55	PUSH EBP
0045eb85	8bec	MOV EBP,ESP
0045eb87	83c4c4	ADD ESP,-0x3c
0045eb8a	53	PUSH EBX
0045eb8b	56	PUSH ESI
0045eb8c	57	PUSH EDI
0045eb8d	894df8	MOV dword ptr [EBP + -0x8],ECX
0045eb90	8955fc	MOV dword ptr [EBP + -0x4],EDX
0045eb93	8b90ba010000	MOV EDX,dword ptr [EAX + 0x1ba]
0045eb99	8b486c	MOV ECX,dword ptr [EAX + 0x6c]
0045eb9c	894de4	MOV dword ptr [EBP + -0x1c],ECX
0045eb9f	8b8836010000	MOV ECX,dword ptr [EAX + 0x136]
0045eba5	8b4208	MOV EAX,dword ptr [EDX + 0x8]
0045eba8	8945e0	MOV dword ptr [EBP + -0x20],EAX
0045ebab	8b420c	MOV EAX,dword ptr [EDX + 0xc]
0045ebae	8945dc	MOV dword ptr [EBP + -0x24],EAX
0045ebb1	8b4210	MOV EAX,dword ptr [EDX + 0x10]
0045ebb4	8945d8	MOV dword ptr [EBP + -0x28],EAX
0045ebb7	8b5214	MOV EDX,dword ptr [EDX + 0x14]
0045ebba	8955d4	MOV dword ptr [EBP + -0x2c],EDX
0045ebbd	e9ed000000	JMP 0x0045ecaf
0045ebc2	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045ebc5	8b5df8	MOV EBX,dword ptr [EBP + -0x8]
0045ebc8	8b75f8	MOV ESI,dword ptr [EBP + -0x8]
0045ebcb	33ff	XOR EDI,EDI
0045ebcd	8b10	MOV EDX,dword ptr [EAX]
0045ebcf	8b45f8	MOV EAX,dword ptr [EBP + -0x8]
0045ebd2	8b1482	MOV EDX,dword ptr [EDX + EAX*0x4]
0045ebd5	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045ebd8	8b4004	MOV EAX,dword ptr [EAX + 0x4]
0045ebdb	8b1c98	MOV EBX,dword ptr [EAX + EBX*0x4]
0045ebde	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045ebe1	8b4008	MOV EAX,dword ptr [EAX + 0x8]
0045ebe4	8b04b0	MOV EAX,dword ptr [EAX + ESI*0x4]
0045ebe7	8945ec	MOV dword ptr [EBP + -0x14],EAX
0045ebea	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045ebed	8b75f8	MOV ESI,dword ptr [EBP + -0x8]
0045ebf0	8b400c	MOV EAX,dword ptr [EAX + 0xc]
0045ebf3	8b34b0	MOV ESI,dword ptr [EAX + ESI*0x4]
0045ebf6	ff45f8	INC dword ptr [EBP + -0x8]
0045ebf9	8b450c	MOV EAX,dword ptr [EBP + 0xc]
0045ebfc	8b00	MOV EAX,dword ptr [EAX]
0045ebfe	83450c04	ADD dword ptr [EBP + 0xc],0x4
0045ec02	897de8	MOV dword ptr [EBP + -0x18],EDI
0045ec05	8975c4	MOV dword ptr [EBP + -0x3c],ESI
0045ec08	8b75ec	MOV ESI,dword ptr [EBP + -0x14]
0045ec0b	8975c8	MOV dword ptr [EBP + -0x38],ESI
0045ec0e	895dcc	MOV dword ptr [EBP + -0x34],EBX
0045ec11	8955d0	MOV dword ptr [EBP + -0x30],EDX
0045ec14	8b55e8	MOV EDX,dword ptr [EBP + -0x18]
0045ec17	3b55e4	CMP EDX,dword ptr [EBP + -0x1c]
0045ec1a	0f838f000000	JNC 0x0045ecaf
0045ec20	8b55d0	MOV EDX,dword ptr [EBP + -0x30]
0045ec23	8b5dcc	MOV EBX,dword ptr [EBP + -0x34]
0045ec26	0fb612	MOVZX EDX,byte ptr [EDX]
0045ec29	0fb61b	MOVZX EBX,byte ptr [EBX]
0045ec2c	895df4	MOV dword ptr [EBP + -0xc],EBX
0045ec2f	8b5dc8	MOV EBX,dword ptr [EBP + -0x38]
0045ec32	0fb61b	MOVZX EBX,byte ptr [EBX]
0045ec35	895df0	MOV dword ptr [EBP + -0x10],EBX
0045ec38	8b5de0	MOV EBX,dword ptr [EBP + -0x20]
0045ec3b	8b75f0	MOV ESI,dword ptr [EBP + -0x10]
0045ec3e	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045ec41	beff000000	MOV ESI,0xff
0045ec46	03da	ADD EBX,EDX
0045ec48	2bf3	SUB ESI,EBX
0045ec4a	8a1c31	MOV BL,byte ptr [ECX + ESI*0x1]
0045ec4d	8818	MOV byte ptr [EAX],BL
0045ec4f	8b5dd4	MOV EBX,dword ptr [EBP + -0x2c]
0045ec52	8b75f4	MOV ESI,dword ptr [EBP + -0xc]
0045ec55	8b7df0	MOV EDI,dword ptr [EBP + -0x10]
0045ec58	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045ec5b	8b75d8	MOV ESI,dword ptr [EBP + -0x28]
0045ec5e	031cbe	ADD EBX,dword ptr [ESI + EDI*0x4]
0045ec61	beff000000	MOV ESI,0xff
0045ec66	c1fb10	SAR EBX,0x10
0045ec69	03da	ADD EBX,EDX
0045ec6b	2bf3	SUB ESI,EBX
0045ec6d	8a1c31	MOV BL,byte ptr [ECX + ESI*0x1]
0045ec70	885801	MOV byte ptr [EAX + 0x1],BL
0045ec73	8b5ddc	MOV EBX,dword ptr [EBP + -0x24]
0045ec76	8b75f4	MOV ESI,dword ptr [EBP + -0xc]
0045ec79	0314b3	ADD EDX,dword ptr [EBX + ESI*0x4]
0045ec7c	bbff000000	MOV EBX,0xff
0045ec81	2bda	SUB EBX,EDX
0045ec83	8a1419	MOV DL,byte ptr [ECX + EBX*0x1]
0045ec86	885002	MOV byte ptr [EAX + 0x2],DL
0045ec89	8b55c4	MOV EDX,dword ptr [EBP + -0x3c]
0045ec8c	8a12	MOV DL,byte ptr [EDX]
0045ec8e	885003	MOV byte ptr [EAX + 0x3],DL
0045ec91	83c004	ADD EAX,0x4
0045ec94	ff45e8	INC dword ptr [EBP + -0x18]
0045ec97	ff45c4	INC dword ptr [EBP + -0x3c]
0045ec9a	ff45c8	INC dword ptr [EBP + -0x38]
0045ec9d	ff45cc	INC dword ptr [EBP + -0x34]
0045eca0	ff45d0	INC dword ptr [EBP + -0x30]
0045eca3	8b55e8	MOV EDX,dword ptr [EBP + -0x18]
0045eca6	3b55e4	CMP EDX,dword ptr [EBP + -0x1c]
0045eca9	0f8271ffffff	JC 0x0045ec20
0045ecaf	ff4d08	DEC dword ptr [EBP + 0x8]
0045ecb2	0f890affffff	JNS 0x0045ebc2
0045ecb8	5f	POP EDI
0045ecb9	5e	POP ESI
0045ecba	5b	POP EBX
0045ecbb	8be5	MOV ESP,EBP
0045ecbd	5d	POP EBP
0045ecbe	c20800	RET 0x8
