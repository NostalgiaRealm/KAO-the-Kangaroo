; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045e630 FUN_0045e630
0045e630	55	PUSH EBP
0045e631	8bec	MOV EBP,ESP
0045e633	83c4c4	ADD ESP,-0x3c
0045e636	53	PUSH EBX
0045e637	56	PUSH ESI
0045e638	57	PUSH EDI
0045e639	894df8	MOV dword ptr [EBP + -0x8],ECX
0045e63c	8945fc	MOV dword ptr [EBP + -0x4],EAX
0045e63f	8b5d08	MOV EBX,dword ptr [EBP + 0x8]
0045e642	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0045e645	8b80b6010000	MOV EAX,dword ptr [EAX + 0x1b6]
0045e64b	8b4dfc	MOV ECX,dword ptr [EBP + -0x4]
0045e64e	8b8936010000	MOV ECX,dword ptr [ECX + 0x136]
0045e654	8b7010	MOV ESI,dword ptr [EAX + 0x10]
0045e657	8975d0	MOV dword ptr [EBP + -0x30],ESI
0045e65a	8b7014	MOV ESI,dword ptr [EAX + 0x14]
0045e65d	8975cc	MOV dword ptr [EBP + -0x34],ESI
0045e660	8b7018	MOV ESI,dword ptr [EAX + 0x18]
0045e663	8975c8	MOV dword ptr [EBP + -0x38],ESI
0045e666	8b401c	MOV EAX,dword ptr [EAX + 0x1c]
0045e669	8945c4	MOV dword ptr [EBP + -0x3c],EAX
0045e66c	8b45f8	MOV EAX,dword ptr [EBP + -0x8]
0045e66f	03c0	ADD EAX,EAX
0045e671	8b32	MOV ESI,dword ptr [EDX]
0045e673	8b3486	MOV ESI,dword ptr [ESI + EAX*0x4]
0045e676	8975e4	MOV dword ptr [EBP + -0x1c],ESI
0045e679	8b32	MOV ESI,dword ptr [EDX]
0045e67b	8b448604	MOV EAX,dword ptr [ESI + EAX*0x4 + 0x4]
0045e67f	8945e0	MOV dword ptr [EBP + -0x20],EAX
0045e682	8b4204	MOV EAX,dword ptr [EDX + 0x4]
0045e685	8b75f8	MOV ESI,dword ptr [EBP + -0x8]
0045e688	8b04b0	MOV EAX,dword ptr [EAX + ESI*0x4]
0045e68b	8945dc	MOV dword ptr [EBP + -0x24],EAX
0045e68e	8b5208	MOV EDX,dword ptr [EDX + 0x8]
0045e691	8b45f8	MOV EAX,dword ptr [EBP + -0x8]
0045e694	8b1482	MOV EDX,dword ptr [EDX + EAX*0x4]
0045e697	8955d8	MOV dword ptr [EBP + -0x28],EDX
0045e69a	8b03	MOV EAX,dword ptr [EBX]
0045e69c	8b5304	MOV EDX,dword ptr [EBX + 0x4]
0045e69f	8955e8	MOV dword ptr [EBP + -0x18],EDX
0045e6a2	8b55fc	MOV EDX,dword ptr [EBP + -0x4]
0045e6a5	8b526c	MOV EDX,dword ptr [EDX + 0x6c]
0045e6a8	d1ea	SHR EDX,0x1
0045e6aa	8955d4	MOV dword ptr [EBP + -0x2c],EDX
0045e6ad	837dd400	CMP dword ptr [EBP + -0x2c],0x0
0045e6b1	0f860d010000	JBE 0x0045e7c4
0045e6b7	8b55dc	MOV EDX,dword ptr [EBP + -0x24]
0045e6ba	0fb612	MOVZX EDX,byte ptr [EDX]
0045e6bd	ff45dc	INC dword ptr [EBP + -0x24]
0045e6c0	8b5dd8	MOV EBX,dword ptr [EBP + -0x28]
0045e6c3	0fb61b	MOVZX EBX,byte ptr [EBX]
0045e6c6	895dec	MOV dword ptr [EBP + -0x14],EBX
0045e6c9	ff45d8	INC dword ptr [EBP + -0x28]
0045e6cc	8b5dd0	MOV EBX,dword ptr [EBP + -0x30]
0045e6cf	8b75ec	MOV ESI,dword ptr [EBP + -0x14]
0045e6d2	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045e6d5	895df4	MOV dword ptr [EBP + -0xc],EBX
0045e6d8	8b5dc4	MOV EBX,dword ptr [EBP + -0x3c]
0045e6db	8b7dec	MOV EDI,dword ptr [EBP + -0x14]
0045e6de	8b3493	MOV ESI,dword ptr [EBX + EDX*0x4]
0045e6e1	8b5dc8	MOV EBX,dword ptr [EBP + -0x38]
0045e6e4	0334bb	ADD ESI,dword ptr [EBX + EDI*0x4]
0045e6e7	8b5dcc	MOV EBX,dword ptr [EBP + -0x34]
0045e6ea	c1fe10	SAR ESI,0x10
0045e6ed	8b1493	MOV EDX,dword ptr [EBX + EDX*0x4]
0045e6f0	8955f0	MOV dword ptr [EBP + -0x10],EDX
0045e6f3	8b55e4	MOV EDX,dword ptr [EBP + -0x1c]
0045e6f6	0fb612	MOVZX EDX,byte ptr [EDX]
0045e6f9	ff45e4	INC dword ptr [EBP + -0x1c]
0045e6fc	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e6ff	8d3c11	LEA EDI,[ECX + EDX*0x1]
0045e702	8a1c1f	MOV BL,byte ptr [EDI + EBX*0x1]
0045e705	885802	MOV byte ptr [EAX + 0x2],BL
0045e708	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e70b	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e70e	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e711	885801	MOV byte ptr [EAX + 0x1],BL
0045e714	8b5df0	MOV EBX,dword ptr [EBP + -0x10]
0045e717	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045e71a	8810	MOV byte ptr [EAX],DL
0045e71c	83c003	ADD EAX,0x3
0045e71f	8b55e4	MOV EDX,dword ptr [EBP + -0x1c]
0045e722	0fb612	MOVZX EDX,byte ptr [EDX]
0045e725	ff45e4	INC dword ptr [EBP + -0x1c]
0045e728	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e72b	8d3c11	LEA EDI,[ECX + EDX*0x1]
0045e72e	8a1c1f	MOV BL,byte ptr [EDI + EBX*0x1]
0045e731	885802	MOV byte ptr [EAX + 0x2],BL
0045e734	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e737	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e73a	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e73d	885801	MOV byte ptr [EAX + 0x1],BL
0045e740	8b5df0	MOV EBX,dword ptr [EBP + -0x10]
0045e743	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045e746	8810	MOV byte ptr [EAX],DL
0045e748	83c003	ADD EAX,0x3
0045e74b	8b55e0	MOV EDX,dword ptr [EBP + -0x20]
0045e74e	0fb612	MOVZX EDX,byte ptr [EDX]
0045e751	ff45e0	INC dword ptr [EBP + -0x20]
0045e754	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e757	8d3c11	LEA EDI,[ECX + EDX*0x1]
0045e75a	8a1c1f	MOV BL,byte ptr [EDI + EBX*0x1]
0045e75d	8b7de8	MOV EDI,dword ptr [EBP + -0x18]
0045e760	885f02	MOV byte ptr [EDI + 0x2],BL
0045e763	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e766	8b7de8	MOV EDI,dword ptr [EBP + -0x18]
0045e769	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e76c	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e76f	885f01	MOV byte ptr [EDI + 0x1],BL
0045e772	8b5df0	MOV EBX,dword ptr [EBP + -0x10]
0045e775	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045e778	8b5de8	MOV EBX,dword ptr [EBP + -0x18]
0045e77b	8813	MOV byte ptr [EBX],DL
0045e77d	8345e803	ADD dword ptr [EBP + -0x18],0x3
0045e781	8b55e0	MOV EDX,dword ptr [EBP + -0x20]
0045e784	0fb612	MOVZX EDX,byte ptr [EDX]
0045e787	ff45e0	INC dword ptr [EBP + -0x20]
0045e78a	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e78d	8d3c11	LEA EDI,[ECX + EDX*0x1]
0045e790	8a1c1f	MOV BL,byte ptr [EDI + EBX*0x1]
0045e793	8b7de8	MOV EDI,dword ptr [EBP + -0x18]
0045e796	885f02	MOV byte ptr [EDI + 0x2],BL
0045e799	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e79c	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e79f	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e7a2	8b75e8	MOV ESI,dword ptr [EBP + -0x18]
0045e7a5	885e01	MOV byte ptr [ESI + 0x1],BL
0045e7a8	8b5df0	MOV EBX,dword ptr [EBP + -0x10]
0045e7ab	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045e7ae	8b5de8	MOV EBX,dword ptr [EBP + -0x18]
0045e7b1	8813	MOV byte ptr [EBX],DL
0045e7b3	8345e803	ADD dword ptr [EBP + -0x18],0x3
0045e7b7	ff4dd4	DEC dword ptr [EBP + -0x2c]
0045e7ba	837dd400	CMP dword ptr [EBP + -0x2c],0x0
0045e7be	0f87f3feffff	JA 0x0045e6b7
0045e7c4	8b55fc	MOV EDX,dword ptr [EBP + -0x4]
0045e7c7	f6426c01	TEST byte ptr [EDX + 0x6c],0x1
0045e7cb	0f848c000000	JZ 0x0045e85d
0045e7d1	8b55dc	MOV EDX,dword ptr [EBP + -0x24]
0045e7d4	8b5dd8	MOV EBX,dword ptr [EBP + -0x28]
0045e7d7	0fb612	MOVZX EDX,byte ptr [EDX]
0045e7da	0fb61b	MOVZX EBX,byte ptr [EBX]
0045e7dd	895dec	MOV dword ptr [EBP + -0x14],EBX
0045e7e0	8b5dd0	MOV EBX,dword ptr [EBP + -0x30]
0045e7e3	8b75ec	MOV ESI,dword ptr [EBP + -0x14]
0045e7e6	8b1cb3	MOV EBX,dword ptr [EBX + ESI*0x4]
0045e7e9	895df4	MOV dword ptr [EBP + -0xc],EBX
0045e7ec	8b5dc4	MOV EBX,dword ptr [EBP + -0x3c]
0045e7ef	8b7dec	MOV EDI,dword ptr [EBP + -0x14]
0045e7f2	8b3493	MOV ESI,dword ptr [EBX + EDX*0x4]
0045e7f5	8b5dc8	MOV EBX,dword ptr [EBP + -0x38]
0045e7f8	0334bb	ADD ESI,dword ptr [EBX + EDI*0x4]
0045e7fb	8b5dcc	MOV EBX,dword ptr [EBP + -0x34]
0045e7fe	c1fe10	SAR ESI,0x10
0045e801	8b1493	MOV EDX,dword ptr [EBX + EDX*0x4]
0045e804	8955f0	MOV dword ptr [EBP + -0x10],EDX
0045e807	8b55e4	MOV EDX,dword ptr [EBP + -0x1c]
0045e80a	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
0045e80d	0fb612	MOVZX EDX,byte ptr [EDX]
0045e810	8d3c11	LEA EDI,[ECX + EDX*0x1]
0045e813	8a1c1f	MOV BL,byte ptr [EDI + EBX*0x1]
0045e816	885802	MOV byte ptr [EAX + 0x2],BL
0045e819	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e81c	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e81f	8a1c33	MOV BL,byte ptr [EBX + ESI*0x1]
0045e822	885801	MOV byte ptr [EAX + 0x1],BL
0045e825	8b5df0	MOV EBX,dword ptr [EBP + -0x10]
0045e828	8a141a	MOV DL,byte ptr [EDX + EBX*0x1]
0045e82b	8810	MOV byte ptr [EAX],DL
0045e82d	33d2	XOR EDX,EDX
0045e82f	8b45e0	MOV EAX,dword ptr [EBP + -0x20]
0045e832	8a10	MOV DL,byte ptr [EAX]
0045e834	8b45f4	MOV EAX,dword ptr [EBP + -0xc]
0045e837	8d1c11	LEA EBX,[ECX + EDX*0x1]
0045e83a	8a0403	MOV AL,byte ptr [EBX + EAX*0x1]
0045e83d	8b5de8	MOV EBX,dword ptr [EBP + -0x18]
0045e840	884302	MOV byte ptr [EBX + 0x2],AL
0045e843	8d0411	LEA EAX,[ECX + EDX*0x1]
0045e846	8b5de8	MOV EBX,dword ptr [EBP + -0x18]
0045e849	8d1411	LEA EDX,[ECX + EDX*0x1]
0045e84c	8a0430	MOV AL,byte ptr [EAX + ESI*0x1]
0045e84f	884301	MOV byte ptr [EBX + 0x1],AL
0045e852	8b45f0	MOV EAX,dword ptr [EBP + -0x10]
0045e855	8a0c02	MOV CL,byte ptr [EDX + EAX*0x1]
0045e858	8b45e8	MOV EAX,dword ptr [EBP + -0x18]
0045e85b	8808	MOV byte ptr [EAX],CL
0045e85d	5f	POP EDI
0045e85e	5e	POP ESI
0045e85f	5b	POP EBX
0045e860	8be5	MOV ESP,EBP
0045e862	5d	POP EBP
0045e863	c20400	RET 0x4
