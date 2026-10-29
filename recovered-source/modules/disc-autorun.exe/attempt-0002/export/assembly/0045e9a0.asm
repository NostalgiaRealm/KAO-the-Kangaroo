; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045e9a0 FUN_0045e9a0
0045e9a0	55	PUSH EBP
0045e9a1	8bec	MOV EBP,ESP
0045e9a3	83c4cc	ADD ESP,-0x34
0045e9a6	53	PUSH EBX
0045e9a7	56	PUSH ESI
0045e9a8	57	PUSH EDI
0045e9a9	894df8	MOV dword ptr [EBP + -0x8],ECX
0045e9ac	8955fc	MOV dword ptr [EBP + -0x4],EDX
0045e9af	8b90ba010000	MOV EDX,dword ptr [EAX + 0x1ba]
0045e9b5	8b486c	MOV ECX,dword ptr [EAX + 0x6c]
0045e9b8	894de8	MOV dword ptr [EBP + -0x18],ECX
0045e9bb	8b8836010000	MOV ECX,dword ptr [EAX + 0x136]
0045e9c1	8b4208	MOV EAX,dword ptr [EDX + 0x8]
0045e9c4	8945e4	MOV dword ptr [EBP + -0x1c],EAX
0045e9c7	8b420c	MOV EAX,dword ptr [EDX + 0xc]
0045e9ca	8945e0	MOV dword ptr [EBP + -0x20],EAX
0045e9cd	8b4210	MOV EAX,dword ptr [EDX + 0x10]
0045e9d0	8945dc	MOV dword ptr [EBP + -0x24],EAX
0045e9d3	8b5214	MOV EDX,dword ptr [EDX + 0x14]
0045e9d6	8955d8	MOV dword ptr [EBP + -0x28],EDX
0045e9d9	e9b5000000	JMP 0x0045ea93
0045e9de	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e9e1	8b5df8	MOV EBX,dword ptr [EBP + -0x8]
0045e9e4	8b75f8	MOV ESI,dword ptr [EBP + -0x8]
0045e9e7	33ff	XOR EDI,EDI
0045e9e9	8b10	MOV EDX,dword ptr [EAX]
0045e9eb	8b45f8	MOV EAX,dword ptr [EBP + -0x8]
0045e9ee	8b1482	MOV EDX,dword ptr [EDX + EAX*0x4]
0045e9f1	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e9f4	8b4004	MOV EAX,dword ptr [EAX + 0x4]
0045e9f7	8b1c98	MOV EBX,dword ptr [EAX + EBX*0x4]
0045e9fa	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e9fd	8b4008	MOV EAX,dword ptr [EAX + 0x8]
0045ea00	8b34b0	MOV ESI,dword ptr [EAX + ESI*0x4]
0045ea03	ff45f8	INC dword ptr [EBP + -0x8]
0045ea06	8b450c	MOV EAX,dword ptr [EBP + 0xc]
0045ea09	8b00	MOV EAX,dword ptr [EAX]
0045ea0b	83450c04	ADD dword ptr [EBP + 0xc],0x4
0045ea0f	897dec	MOV dword ptr [EBP + -0x14],EDI
0045ea12	8975cc	MOV dword ptr [EBP + -0x34],ESI
0045ea15	895dd0	MOV dword ptr [EBP + -0x30],EBX
0045ea18	8955d4	MOV dword ptr [EBP + -0x2c],EDX
0045ea1b	8b55ec	MOV EDX,dword ptr [EBP + -0x14]
0045ea1e	3b55e8	CMP EDX,dword ptr [EBP + -0x18]
0045ea21	7370	JNC 0x0045ea93
0045ea23	8b55d4	MOV EDX,dword ptr [EBP + -0x2c]
0045ea26	8b5dd0	MOV EBX,dword ptr [EBP + -0x30]
0045ea29	0fb612	MOVZX EDX,byte ptr [EDX]
0045ea2c	0fb61b	MOVZX EBX,byte ptr [EBX]
0045ea2f	895df4	MOV dword ptr [EBP + -0xc],EBX
0045ea32	8b5dcc	MOV EBX,dword ptr [EBP + -0x34]
0045ea35	0fb61b	MOVZX EBX,byte ptr [EBX]
0045ea38	895df0	MOV dword ptr [EBP + -0x10],EBX
0045ea3b	8b5de4	MOV EBX,dword ptr [EBP + -0x1c]
0045ea3e	8b75f0	MOV ESI,dword ptr [EBP + -0x10]
0045ea41	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045ea44	8d3411	LEA ESI,[ECX + EDX*0x1]
0045ea47	8a1c1e	MOV BL,byte ptr [ESI + EBX*0x1]
0045ea4a	885802	MOV byte ptr [EAX + 0x2],BL
0045ea4d	8b5dd8	MOV EBX,dword ptr [EBP + -0x28]
0045ea50	8b75f4	MOV ESI,dword ptr [EBP + -0xc]
0045ea53	8b7df0	MOV EDI,dword ptr [EBP + -0x10]
0045ea56	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045ea59	8b75dc	MOV ESI,dword ptr [EBP + -0x24]
0045ea5c	031cbe	ADD EBX,dword ptr [ESI + EDI*0x4]
0045ea5f	8d3411	LEA ESI,[ECX + EDX*0x1]
0045ea62	c1fb10	SAR EBX,0x10
0045ea65	8d1411	LEA EDX,[ECX + EDX*0x1]
0045ea68	8a1c1e	MOV BL,byte ptr [ESI + EBX*0x1]
0045ea6b	885801	MOV byte ptr [EAX + 0x1],BL
0045ea6e	8b5de0	MOV EBX,dword ptr [EBP + -0x20]
0045ea71	8b75f4	MOV ESI,dword ptr [EBP + -0xc]
0045ea74	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045ea77	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045ea7a	8810	MOV byte ptr [EAX],DL
0045ea7c	83c003	ADD EAX,0x3
0045ea7f	ff45ec	INC dword ptr [EBP + -0x14]
0045ea82	ff45cc	INC dword ptr [EBP + -0x34]
0045ea85	ff45d0	INC dword ptr [EBP + -0x30]
0045ea88	ff45d4	INC dword ptr [EBP + -0x2c]
0045ea8b	8b55ec	MOV EDX,dword ptr [EBP + -0x14]
0045ea8e	3b55e8	CMP EDX,dword ptr [EBP + -0x18]
0045ea91	7290	JC 0x0045ea23
0045ea93	ff4d08	DEC dword ptr [EBP + 0x8]
0045ea96	0f8942ffffff	JNS 0x0045e9de
0045ea9c	5f	POP EDI
0045ea9d	5e	POP ESI
0045ea9e	5b	POP EBX
0045ea9f	8be5	MOV ESP,EBP
0045eaa1	5d	POP EBP
0045eaa2	c20800	RET 0x8
