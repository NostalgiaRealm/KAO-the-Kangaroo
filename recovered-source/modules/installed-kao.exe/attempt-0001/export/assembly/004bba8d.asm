; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bba8d FUN_004bba8d
004bba8d	55	PUSH EBP
004bba8e	8bec	MOV EBP,ESP
004bba90	83ec20	SUB ESP,0x20
004bba93	8365e400	AND dword ptr [EBP + -0x1c],0x0
004bba97	53	PUSH EBX
004bba98	ba880e4e00	MOV EDX,0x4e0e88
004bba9d	56	PUSH ESI
004bba9e	57	PUSH EDI
004bba9f	8955e0	MOV dword ptr [EBP + -0x20],EDX
004bbaa2	3915a82e4e00	CMP dword ptr [0x004e2ea8],EDX
004bbaa8	7503	JNZ 0x004bbaad
004bbaaa	ff45e4	INC dword ptr [EBP + -0x1c]
004bbaad	8b4a10	MOV ECX,dword ptr [EDX + 0x10]
004bbab0	83f9ff	CMP ECX,-0x1
004bbab3	0f84ec000000	JZ 0x004bbba5
004bbab9	8365e800	AND dword ptr [EBP + -0x18],0x0
004bbabd	8365f400	AND dword ptr [EBP + -0xc],0x0
004bbac1	8bd9	MOV EBX,ECX
004bbac3	8d4218	LEA EAX,[EDX + 0x18]
004bbac6	8945ec	MOV dword ptr [EBP + -0x14],EAX
004bbac9	8d7b08	LEA EDI,[EBX + 0x8]
004bbacc	8338ff	CMP dword ptr [EAX],-0x1
004bbacf	7517	JNZ 0x004bbae8
004bbad1	837df400	CMP dword ptr [EBP + -0xc],0x0
004bbad5	7509	JNZ 0x004bbae0
004bbad7	39420c	CMP dword ptr [EDX + 0xc],EAX
004bbada	0f85d7000000	JNZ 0x004bbbb7
004bbae0	ff45f4	INC dword ptr [EBP + -0xc]
004bbae3	e99e000000	JMP 0x004bbb86
004bbae8	8b33	MOV ESI,dword ptr [EBX]
004bbaea	8d8ff0000000	LEA ECX,[EDI + 0xf0]
004bbaf0	3bf1	CMP ESI,ECX
004bbaf2	0f83c4000000	JNC 0x004bbbbc
004bbaf8	8039ff	CMP byte ptr [ECX],0xff
004bbafb	0f85c0000000	JNZ 0x004bbbc1
004bbb01	33c9	XOR ECX,ECX
004bbb03	214df8	AND dword ptr [EBP + -0x8],ECX
004bbb06	214df0	AND dword ptr [EBP + -0x10],ECX
004bbb09	214dfc	AND dword ptr [EBP + -0x4],ECX
004bbb0c	8d340f	LEA ESI,[EDI + ECX*0x1]
004bbb0f	3b33	CMP ESI,dword ptr [EBX]
004bbb11	7506	JNZ 0x004bbb19
004bbb13	ff45f8	INC dword ptr [EBP + -0x8]
004bbb16	8b45ec	MOV EAX,dword ptr [EBP + -0x14]
004bbb19	803e00	CMP byte ptr [ESI],0x0
004bbb1c	7509	JNZ 0x004bbb27
004bbb1e	ff45f0	INC dword ptr [EBP + -0x10]
004bbb21	ff45fc	INC dword ptr [EBP + -0x4]
004bbb24	41	INC ECX
004bbb25	eb4a	JMP 0x004bbb71
004bbb27	8b55fc	MOV EDX,dword ptr [EBP + -0x4]
004bbb2a	3b5004	CMP EDX,dword ptr [EAX + 0x4]
004bbb2d	0f8d92000000	JGE 0x004bbbc5
004bbb33	837df801	CMP dword ptr [EBP + -0x8],0x1
004bbb37	7515	JNZ 0x004bbb4e
004bbb39	8bc2	MOV EAX,EDX
004bbb3b	3b47fc	CMP EAX,dword ptr [EDI + -0x4]
004bbb3e	0f8c85000000	JL 0x004bbbc9
004bbb44	8b45ec	MOV EAX,dword ptr [EBP + -0x14]
004bbb47	c745f802000000	MOV dword ptr [EBP + -0x8],0x2
004bbb4e	8365fc00	AND dword ptr [EBP + -0x4],0x0
004bbb52	8d5101	LEA EDX,[ECX + 0x1]
004bbb55	0fb636	MOVZX ESI,byte ptr [ESI]
004bbb58	03f1	ADD ESI,ECX
004bbb5a	3bd6	CMP EDX,ESI
004bbb5c	7d0e	JGE 0x004bbb6c
004bbb5e	803c1700	CMP byte ptr [EDI + EDX*0x1],0x0
004bbb62	7569	JNZ 0x004bbbcd
004bbb64	0fb6741908	MOVZX ESI,byte ptr [ECX + EBX*0x1 + 0x8]
004bbb69	42	INC EDX
004bbb6a	ebec	JMP 0x004bbb58
004bbb6c	8bca	MOV ECX,EDX
004bbb6e	8b55e0	MOV EDX,dword ptr [EBP + -0x20]
004bbb71	81f9f0000000	CMP ECX,0xf0
004bbb77	7c93	JL 0x004bbb0c
004bbb79	8b4df0	MOV ECX,dword ptr [EBP + -0x10]
004bbb7c	3b08	CMP ECX,dword ptr [EAX]
004bbb7e	7551	JNZ 0x004bbbd1
004bbb80	837df800	CMP dword ptr [EBP + -0x8],0x0
004bbb84	744f	JZ 0x004bbbd5
004bbb86	ff45e8	INC dword ptr [EBP + -0x18]
004bbb89	b900100000	MOV ECX,0x1000
004bbb8e	83c008	ADD EAX,0x8
004bbb91	03d9	ADD EBX,ECX
004bbb93	03f9	ADD EDI,ECX
004bbb95	817de800040000	CMP dword ptr [EBP + -0x18],0x400
004bbb9c	8945ec	MOV dword ptr [EBP + -0x14],EAX
004bbb9f	0f8c27ffffff	JL 0x004bbacc
004bbba5	8b12	MOV EDX,dword ptr [EDX]
004bbba7	81fa880e4e00	CMP EDX,0x4e0e88
004bbbad	8955e0	MOV dword ptr [EBP + -0x20],EDX
004bbbb0	7427	JZ 0x004bbbd9
004bbbb2	e9ebfeffff	JMP 0x004bbaa2
004bbbb7	83c8ff	OR EAX,0xffffffff
004bbbba	eb2a	JMP 0x004bbbe6
004bbbbc	6afe	PUSH -0x2
004bbbbe	58	POP EAX
004bbbbf	eb25	JMP 0x004bbbe6
004bbbc1	6afd	PUSH -0x3
004bbbc3	ebf9	JMP 0x004bbbbe
004bbbc5	6afc	PUSH -0x4
004bbbc7	ebf5	JMP 0x004bbbbe
004bbbc9	6afb	PUSH -0x5
004bbbcb	ebf1	JMP 0x004bbbbe
004bbbcd	6afa	PUSH -0x6
004bbbcf	ebed	JMP 0x004bbbbe
004bbbd1	6af9	PUSH -0x7
004bbbd3	ebe9	JMP 0x004bbbbe
004bbbd5	6af8	PUSH -0x8
004bbbd7	ebe5	JMP 0x004bbbbe
004bbbd9	8b45e4	MOV EAX,dword ptr [EBP + -0x1c]
004bbbdc	f7d8	NEG EAX
004bbbde	1bc0	SBB EAX,EAX
004bbbe0	83e009	AND EAX,0x9
004bbbe3	83c0f7	ADD EAX,-0x9
004bbbe6	5f	POP EDI
004bbbe7	5e	POP ESI
004bbbe8	5b	POP EBX
004bbbe9	c9	LEAVE
004bbbea	c3	RET
