; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045aec8 FUN_0045aec8
0045aec8	55	PUSH EBP
0045aec9	8bec	MOV EBP,ESP
0045aecb	83c4e8	ADD ESP,-0x18
0045aece	53	PUSH EBX
0045aecf	56	PUSH ESI
0045aed0	894df4	MOV dword ptr [EBP + -0xc],ECX
0045aed3	8955f8	MOV dword ptr [EBP + -0x8],EDX
0045aed6	8945fc	MOV dword ptr [EBP + -0x4],EAX
0045aed9	33d2	XOR EDX,EDX
0045aedb	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045aede	8b7004	MOV ESI,dword ptr [EAX + 0x4]
0045aee1	b8f4c99a3b	MOV EAX,0x3b9ac9f4
0045aee6	f775f4	DIV dword ptr [EBP + -0xc]
0045aee9	8bd8	MOV EBX,EAX
0045aeeb	85db	TEST EBX,EBX
0045aeed	7f13	JG 0x0045af02
0045aeef	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045aef2	8b10	MOV EDX,dword ptr [EAX]
0045aef4	c7421445000000	MOV dword ptr [EDX + 0x14],0x45
0045aefb	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045aefe	8b10	MOV EDX,dword ptr [EAX]
0045af00	ff12	CALL dword ptr [EDX]
0045af02	3b5d08	CMP EBX,dword ptr [EBP + 0x8]
0045af05	7d05	JGE 0x0045af0c
0045af07	895dec	MOV dword ptr [EBP + -0x14],EBX
0045af0a	eb06	JMP 0x0045af12
0045af0c	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
0045af0f	894dec	MOV dword ptr [EBP + -0x14],ECX
0045af12	8b45ec	MOV EAX,dword ptr [EBP + -0x14]
0045af15	89464c	MOV dword ptr [ESI + 0x4c],EAX
0045af18	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
0045af1b	c1e102	SHL ECX,0x2
0045af1e	8b55f8	MOV EDX,dword ptr [EBP + -0x8]
0045af21	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045af24	e8cffdffff	CALL 0x0045acf8
0045af29	8945f0	MOV dword ptr [EBP + -0x10],EAX
0045af2c	33d2	XOR EDX,EDX
0045af2e	8955e8	MOV dword ptr [EBP + -0x18],EDX
0045af31	8b4de8	MOV ECX,dword ptr [EBP + -0x18]
0045af34	3b4d08	CMP ECX,dword ptr [EBP + 0x8]
0045af37	7355	JNC 0x0045af8e
0045af39	8b4508	MOV EAX,dword ptr [EBP + 0x8]
0045af3c	2b45e8	SUB EAX,dword ptr [EBP + -0x18]
0045af3f	3b45ec	CMP EAX,dword ptr [EBP + -0x14]
0045af42	7605	JBE 0x0045af49
0045af44	8b55ec	MOV EDX,dword ptr [EBP + -0x14]
0045af47	eb06	JMP 0x0045af4f
0045af49	8b5508	MOV EDX,dword ptr [EBP + 0x8]
0045af4c	2b55e8	SUB EDX,dword ptr [EBP + -0x18]
0045af4f	8955ec	MOV dword ptr [EBP + -0x14],EDX
0045af52	8b4dec	MOV ECX,dword ptr [EBP + -0x14]
0045af55	8b55f8	MOV EDX,dword ptr [EBP + -0x8]
0045af58	0faf4df4	IMUL ECX,dword ptr [EBP + -0xc]
0045af5c	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045af5f	e8c4feffff	CALL 0x0045ae28
0045af64	8bd0	MOV EDX,EAX
0045af66	8b4dec	MOV ECX,dword ptr [EBP + -0x14]
0045af69	8b45f0	MOV EAX,dword ptr [EBP + -0x10]
0045af6c	8b5de8	MOV EBX,dword ptr [EBP + -0x18]
0045af6f	8d0498	LEA EAX,[EAX + EBX*0x4]
0045af72	85c9	TEST ECX,ECX
0045af74	7610	JBE 0x0045af86
0045af76	8910	MOV dword ptr [EAX],EDX
0045af78	ff45e8	INC dword ptr [EBP + -0x18]
0045af7b	83c004	ADD EAX,0x4
0045af7e	0355f4	ADD EDX,dword ptr [EBP + -0xc]
0045af81	49	DEC ECX
0045af82	85c9	TEST ECX,ECX
0045af84	77f0	JA 0x0045af76
0045af86	8b55e8	MOV EDX,dword ptr [EBP + -0x18]
0045af89	3b5508	CMP EDX,dword ptr [EBP + 0x8]
0045af8c	72ab	JC 0x0045af39
0045af8e	8b45f0	MOV EAX,dword ptr [EBP + -0x10]
0045af91	5e	POP ESI
0045af92	5b	POP EBX
0045af93	8be5	MOV ESP,EBP
0045af95	5d	POP EBP
0045af96	c20400	RET 0x4
