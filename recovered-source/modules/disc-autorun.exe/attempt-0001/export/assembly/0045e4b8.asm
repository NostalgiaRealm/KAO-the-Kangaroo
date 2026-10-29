; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045e4b8 FUN_0045e4b8
0045e4b8	55	PUSH EBP
0045e4b9	8bec	MOV EBP,ESP
0045e4bb	83c4d0	ADD ESP,-0x30
0045e4be	53	PUSH EBX
0045e4bf	56	PUSH ESI
0045e4c0	57	PUSH EDI
0045e4c1	8945fc	MOV dword ptr [EBP + -0x4],EAX
0045e4c4	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e4c7	8b98b6010000	MOV EBX,dword ptr [EAX + 0x1b6]
0045e4cd	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e4d0	8b7310	MOV ESI,dword ptr [EBX + 0x10]
0045e4d3	8b8036010000	MOV EAX,dword ptr [EAX + 0x136]
0045e4d9	8975dc	MOV dword ptr [EBP + -0x24],ESI
0045e4dc	8b7314	MOV ESI,dword ptr [EBX + 0x14]
0045e4df	8975d8	MOV dword ptr [EBP + -0x28],ESI
0045e4e2	8b7318	MOV ESI,dword ptr [EBX + 0x18]
0045e4e5	8975d4	MOV dword ptr [EBP + -0x2c],ESI
0045e4e8	8b5b1c	MOV EBX,dword ptr [EBX + 0x1c]
0045e4eb	895dd0	MOV dword ptr [EBP + -0x30],EBX
0045e4ee	8b1a	MOV EBX,dword ptr [EDX]
0045e4f0	8b1c8b	MOV EBX,dword ptr [EBX + ECX*0x4]
0045e4f3	895dec	MOV dword ptr [EBP + -0x14],EBX
0045e4f6	8b5a04	MOV EBX,dword ptr [EDX + 0x4]
0045e4f9	8b1c8b	MOV EBX,dword ptr [EBX + ECX*0x4]
0045e4fc	895de8	MOV dword ptr [EBP + -0x18],EBX
0045e4ff	8b5208	MOV EDX,dword ptr [EDX + 0x8]
0045e502	8b0c8a	MOV ECX,dword ptr [EDX + ECX*0x4]
0045e505	894de4	MOV dword ptr [EBP + -0x1c],ECX
0045e508	8b4dfc	MOV ECX,dword ptr [EBP + -0x4]
0045e50b	8b5508	MOV EDX,dword ptr [EBP + 0x8]
0045e50e	8b496c	MOV ECX,dword ptr [ECX + 0x6c]
0045e511	8b12	MOV EDX,dword ptr [EDX]
0045e513	d1e9	SHR ECX,0x1
0045e515	894de0	MOV dword ptr [EBP + -0x20],ECX
0045e518	837de000	CMP dword ptr [EBP + -0x20],0x0
0045e51c	0f86a1000000	JBE 0x0045e5c3
0045e522	8b4de8	MOV ECX,dword ptr [EBP + -0x18]
0045e525	0fb609	MOVZX ECX,byte ptr [ECX]
0045e528	ff45e8	INC dword ptr [EBP + -0x18]
0045e52b	8b5de4	MOV EBX,dword ptr [EBP + -0x1c]
0045e52e	0fb61b	MOVZX EBX,byte ptr [EBX]
0045e531	895df0	MOV dword ptr [EBP + -0x10],EBX
0045e534	ff45e4	INC dword ptr [EBP + -0x1c]
0045e537	8b5ddc	MOV EBX,dword ptr [EBP + -0x24]
0045e53a	8b75f0	MOV ESI,dword ptr [EBP + -0x10]
0045e53d	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045e540	895df8	MOV dword ptr [EBP + -0x8],EBX
0045e543	8b5dd0	MOV EBX,dword ptr [EBP + -0x30]
0045e546	8b7df0	MOV EDI,dword ptr [EBP + -0x10]
0045e549	8b348b	MOV ESI,dword ptr [EBX + ECX*0x4]
0045e54c	8b5dd4	MOV EBX,dword ptr [EBP + -0x2c]
0045e54f	0334bb	ADD ESI,dword ptr [EBX + EDI*0x4]
0045e552	8b5dd8	MOV EBX,dword ptr [EBP + -0x28]
0045e555	c1fe10	SAR ESI,0x10
0045e558	8b0c8b	MOV ECX,dword ptr [EBX + ECX*0x4]
0045e55b	894df4	MOV dword ptr [EBP + -0xc],ECX
0045e55e	8b4dec	MOV ECX,dword ptr [EBP + -0x14]
0045e561	0fb609	MOVZX ECX,byte ptr [ECX]
0045e564	ff45ec	INC dword ptr [EBP + -0x14]
0045e567	8b7df8	MOV EDI,dword ptr [EBP + -0x8]
0045e56a	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e56d	8a1c3b	MOV BL,byte ptr [EBX + EDI*0x1]
0045e570	885a02	MOV byte ptr [EDX + 0x2],BL
0045e573	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e576	8d0c08	LEA ECX,[EAX + ECX*0x1]
0045e579	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e57c	885a01	MOV byte ptr [EDX + 0x1],BL
0045e57f	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e582	8a0c19	MOV CL,byte ptr [ECX + EBX*0x1]
0045e585	880a	MOV byte ptr [EDX],CL
0045e587	83c203	ADD EDX,0x3
0045e58a	8b4dec	MOV ECX,dword ptr [EBP + -0x14]
0045e58d	0fb609	MOVZX ECX,byte ptr [ECX]
0045e590	ff45ec	INC dword ptr [EBP + -0x14]
0045e593	8b7df8	MOV EDI,dword ptr [EBP + -0x8]
0045e596	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e599	8a1c3b	MOV BL,byte ptr [EBX + EDI*0x1]
0045e59c	885a02	MOV byte ptr [EDX + 0x2],BL
0045e59f	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e5a2	8d0c08	LEA ECX,[EAX + ECX*0x1]
0045e5a5	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e5a8	885a01	MOV byte ptr [EDX + 0x1],BL
0045e5ab	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e5ae	8a0c19	MOV CL,byte ptr [ECX + EBX*0x1]
0045e5b1	880a	MOV byte ptr [EDX],CL
0045e5b3	83c203	ADD EDX,0x3
0045e5b6	ff4de0	DEC dword ptr [EBP + -0x20]
0045e5b9	837de000	CMP dword ptr [EBP + -0x20],0x0
0045e5bd	0f875fffffff	JA 0x0045e522
0045e5c3	8b4dfc	MOV ECX,dword ptr [EBP + -0x4]
0045e5c6	f6416c01	TEST byte ptr [ECX + 0x6c],0x1
0045e5ca	745b	JZ 0x0045e627
0045e5cc	8b4de8	MOV ECX,dword ptr [EBP + -0x18]
0045e5cf	8b5de4	MOV EBX,dword ptr [EBP + -0x1c]
0045e5d2	0fb609	MOVZX ECX,byte ptr [ECX]
0045e5d5	0fb61b	MOVZX EBX,byte ptr [EBX]
0045e5d8	895df0	MOV dword ptr [EBP + -0x10],EBX
0045e5db	8b5ddc	MOV EBX,dword ptr [EBP + -0x24]
0045e5de	8b75f0	MOV ESI,dword ptr [EBP + -0x10]
0045e5e1	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045e5e4	895df8	MOV dword ptr [EBP + -0x8],EBX
0045e5e7	8b5dd0	MOV EBX,dword ptr [EBP + -0x30]
0045e5ea	8b7df0	MOV EDI,dword ptr [EBP + -0x10]
0045e5ed	8b348b	MOV ESI,dword ptr [EBX + ECX*0x4]
0045e5f0	8b5dd4	MOV EBX,dword ptr [EBP + -0x2c]
0045e5f3	0334bb	ADD ESI,dword ptr [EBX + EDI*0x4]
0045e5f6	8b5dd8	MOV EBX,dword ptr [EBP + -0x28]
0045e5f9	c1fe10	SAR ESI,0x10
0045e5fc	8b0c8b	MOV ECX,dword ptr [EBX + ECX*0x4]
0045e5ff	894df4	MOV dword ptr [EBP + -0xc],ECX
0045e602	8b4dec	MOV ECX,dword ptr [EBP + -0x14]
0045e605	8b7df8	MOV EDI,dword ptr [EBP + -0x8]
0045e608	0fb609	MOVZX ECX,byte ptr [ECX]
0045e60b	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e60e	8a1c3b	MOV BL,byte ptr [EBX + EDI*0x1]
0045e611	885a02	MOV byte ptr [EDX + 0x2],BL
0045e614	8d1c08	LEA EBX,[EAX + ECX*0x1]
0045e617	03c1	ADD EAX,ECX
0045e619	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e61c	885a01	MOV byte ptr [EDX + 0x1],BL
0045e61f	8b4df4	MOV ECX,dword ptr [EBP + -0xc]
0045e622	8a0408	MOV AL,byte ptr [EAX + ECX*0x1]
0045e625	8802	MOV byte ptr [EDX],AL
0045e627	5f	POP EDI
0045e628	5e	POP ESI
0045e629	5b	POP EBX
0045e62a	8be5	MOV ESP,EBP
0045e62c	5d	POP EBP
0045e62d	c20400	RET 0x4
