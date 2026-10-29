; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004baca8 FUN_004baca8
004baca8	55	PUSH EBP
004baca9	8bec	MOV EBP,ESP
004bacab	83ec0c	SUB ESP,0xc
004bacae	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bacb1	8b4510	MOV EAX,dword ptr [EBP + 0x10]
004bacb4	53	PUSH EBX
004bacb5	56	PUSH ESI
004bacb6	57	PUSH EDI
004bacb7	8b7d0c	MOV EDI,dword ptr [EBP + 0xc]
004bacba	8bd7	MOV EDX,EDI
004bacbc	8d7017	LEA ESI,[EAX + 0x17]
004bacbf	2b510c	SUB EDX,dword ptr [ECX + 0xc]
004bacc2	8b4110	MOV EAX,dword ptr [ECX + 0x10]
004bacc5	83e6f0	AND ESI,0xfffffff0
004bacc8	c1ea0f	SHR EDX,0xf
004baccb	8bca	MOV ECX,EDX
004baccd	69c904020000	IMUL ECX,ECX,0x204
004bacd3	8d8c0144010000	LEA ECX,[ECX + EAX*0x1 + 0x144]
004bacda	894df4	MOV dword ptr [EBP + -0xc],ECX
004bacdd	8b4ffc	MOV ECX,dword ptr [EDI + -0x4]
004bace0	49	DEC ECX
004bace1	3bf1	CMP ESI,ECX
004bace3	894d10	MOV dword ptr [EBP + 0x10],ECX
004bace6	8b5c39fc	MOV EBX,dword ptr [ECX + EDI*0x1 + -0x4]
004bacea	8d7c39fc	LEA EDI,[ECX + EDI*0x1 + -0x4]
004bacee	895dfc	MOV dword ptr [EBP + -0x4],EBX
004bacf1	0f8e5f010000	JLE 0x004bae56
004bacf7	f6c301	TEST BL,0x1
004bacfa	0f854f010000	JNZ 0x004bae4f
004bad00	03d9	ADD EBX,ECX
004bad02	3bf3	CMP ESI,EBX
004bad04	0f8f45010000	JG 0x004bae4f
004bad0a	8b4dfc	MOV ECX,dword ptr [EBP + -0x4]
004bad0d	c1f904	SAR ECX,0x4
004bad10	49	DEC ECX
004bad11	83f93f	CMP ECX,0x3f
004bad14	894df8	MOV dword ptr [EBP + -0x8],ECX
004bad17	7606	JBE 0x004bad1f
004bad19	6a3f	PUSH 0x3f
004bad1b	59	POP ECX
004bad1c	894df8	MOV dword ptr [EBP + -0x8],ECX
004bad1f	8b5f04	MOV EBX,dword ptr [EDI + 0x4]
004bad22	3b5f08	CMP EBX,dword ptr [EDI + 0x8]
004bad25	7548	JNZ 0x004bad6f
004bad27	83f920	CMP ECX,0x20
004bad2a	731f	JNC 0x004bad4b
004bad2c	bb00000080	MOV EBX,0x80000000
004bad31	d3eb	SHR EBX,CL
004bad33	8b4df8	MOV ECX,dword ptr [EBP + -0x8]
004bad36	8d4c0104	LEA ECX,[ECX + EAX*0x1 + 0x4]
004bad3a	f7d3	NOT EBX
004bad3c	215c9044	AND dword ptr [EAX + EDX*0x4 + 0x44],EBX
004bad40	fe09	DEC byte ptr [ECX]
004bad42	752b	JNZ 0x004bad6f
004bad44	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bad47	2119	AND dword ptr [ECX],EBX
004bad49	eb24	JMP 0x004bad6f
004bad4b	83c1e0	ADD ECX,-0x20
004bad4e	bb00000080	MOV EBX,0x80000000
004bad53	d3eb	SHR EBX,CL
004bad55	8b4df8	MOV ECX,dword ptr [EBP + -0x8]
004bad58	8d4c0104	LEA ECX,[ECX + EAX*0x1 + 0x4]
004bad5c	f7d3	NOT EBX
004bad5e	219c90c4000000	AND dword ptr [EAX + EDX*0x4 + 0xc4],EBX
004bad65	fe09	DEC byte ptr [ECX]
004bad67	7506	JNZ 0x004bad6f
004bad69	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bad6c	215904	AND dword ptr [ECX + 0x4],EBX
004bad6f	8b4f08	MOV ECX,dword ptr [EDI + 0x8]
004bad72	8b5f04	MOV EBX,dword ptr [EDI + 0x4]
004bad75	895904	MOV dword ptr [ECX + 0x4],EBX
004bad78	8b4f04	MOV ECX,dword ptr [EDI + 0x4]
004bad7b	8b7f08	MOV EDI,dword ptr [EDI + 0x8]
004bad7e	897908	MOV dword ptr [ECX + 0x8],EDI
004bad81	8b4d10	MOV ECX,dword ptr [EBP + 0x10]
004bad84	2bce	SUB ECX,ESI
004bad86	014dfc	ADD dword ptr [EBP + -0x4],ECX
004bad89	837dfc00	CMP dword ptr [EBP + -0x4],0x0
004bad8d	0f8eaa000000	JLE 0x004bae3d
004bad93	8b7dfc	MOV EDI,dword ptr [EBP + -0x4]
004bad96	8b4d0c	MOV ECX,dword ptr [EBP + 0xc]
004bad99	c1ff04	SAR EDI,0x4
004bad9c	4f	DEC EDI
004bad9d	8d4c31fc	LEA ECX,[ECX + ESI*0x1 + -0x4]
004bada1	83ff3f	CMP EDI,0x3f
004bada4	7603	JBE 0x004bada9
004bada6	6a3f	PUSH 0x3f
004bada8	5f	POP EDI
004bada9	8b5df4	MOV EBX,dword ptr [EBP + -0xc]
004badac	8d1cfb	LEA EBX,[EBX + EDI*0x8]
004badaf	895d10	MOV dword ptr [EBP + 0x10],EBX
004badb2	8b5b04	MOV EBX,dword ptr [EBX + 0x4]
004badb5	895904	MOV dword ptr [ECX + 0x4],EBX
004badb8	8b5d10	MOV EBX,dword ptr [EBP + 0x10]
004badbb	895908	MOV dword ptr [ECX + 0x8],EBX
004badbe	894b04	MOV dword ptr [EBX + 0x4],ECX
004badc1	8b5904	MOV EBX,dword ptr [ECX + 0x4]
004badc4	894b08	MOV dword ptr [EBX + 0x8],ECX
004badc7	8b5904	MOV EBX,dword ptr [ECX + 0x4]
004badca	3b5908	CMP EBX,dword ptr [ECX + 0x8]
004badcd	755c	JNZ 0x004bae2b
004badcf	8a4c0704	MOV CL,byte ptr [EDI + EAX*0x1 + 0x4]
004badd3	83ff20	CMP EDI,0x20
004badd6	884d13	MOV byte ptr [EBP + 0x13],CL
004badd9	fec1	INC CL
004baddb	884c0704	MOV byte ptr [EDI + EAX*0x1 + 0x4],CL
004baddf	7321	JNC 0x004bae02
004bade1	807d1300	CMP byte ptr [EBP + 0x13],0x0
004bade5	750e	JNZ 0x004badf5
004bade7	bb00000080	MOV EBX,0x80000000
004badec	8bcf	MOV ECX,EDI
004badee	d3eb	SHR EBX,CL
004badf0	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004badf3	0919	OR dword ptr [ECX],EBX
004badf5	8d449044	LEA EAX,[EAX + EDX*0x4 + 0x44]
004badf9	ba00000080	MOV EDX,0x80000000
004badfe	8bcf	MOV ECX,EDI
004bae00	eb25	JMP 0x004bae27
004bae02	807d1300	CMP byte ptr [EBP + 0x13],0x0
004bae06	7510	JNZ 0x004bae18
004bae08	8d4fe0	LEA ECX,[EDI + -0x20]
004bae0b	bb00000080	MOV EBX,0x80000000
004bae10	d3eb	SHR EBX,CL
004bae12	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004bae15	095904	OR dword ptr [ECX + 0x4],EBX
004bae18	8d8490c4000000	LEA EAX,[EAX + EDX*0x4 + 0xc4]
004bae1f	8d4fe0	LEA ECX,[EDI + -0x20]
004bae22	ba00000080	MOV EDX,0x80000000
004bae27	d3ea	SHR EDX,CL
004bae29	0910	OR dword ptr [EAX],EDX
004bae2b	8b550c	MOV EDX,dword ptr [EBP + 0xc]
004bae2e	8b4dfc	MOV ECX,dword ptr [EBP + -0x4]
004bae31	8d4432fc	LEA EAX,[EDX + ESI*0x1 + -0x4]
004bae35	8908	MOV dword ptr [EAX],ECX
004bae37	894c01fc	MOV dword ptr [ECX + EAX*0x1 + -0x4],ECX
004bae3b	eb03	JMP 0x004bae40
004bae3d	8b550c	MOV EDX,dword ptr [EBP + 0xc]
004bae40	8d4601	LEA EAX,[ESI + 0x1]
004bae43	8942fc	MOV dword ptr [EDX + -0x4],EAX
004bae46	894432f8	MOV dword ptr [EDX + ESI*0x1 + -0x8],EAX
004bae4a	e947010000	JMP 0x004baf96
004bae4f	33c0	XOR EAX,EAX
004bae51	e943010000	JMP 0x004baf99
004bae56	0f8d3a010000	JGE 0x004baf96
004bae5c	8b5d0c	MOV EBX,dword ptr [EBP + 0xc]
004bae5f	297510	SUB dword ptr [EBP + 0x10],ESI
004bae62	8d4e01	LEA ECX,[ESI + 0x1]
004bae65	894bfc	MOV dword ptr [EBX + -0x4],ECX
004bae68	8d5c33fc	LEA EBX,[EBX + ESI*0x1 + -0x4]
004bae6c	8b7510	MOV ESI,dword ptr [EBP + 0x10]
004bae6f	895d0c	MOV dword ptr [EBP + 0xc],EBX
004bae72	c1fe04	SAR ESI,0x4
004bae75	4e	DEC ESI
004bae76	894bfc	MOV dword ptr [EBX + -0x4],ECX
004bae79	83fe3f	CMP ESI,0x3f
004bae7c	7603	JBE 0x004bae81
004bae7e	6a3f	PUSH 0x3f
004bae80	5e	POP ESI
004bae81	f645fc01	TEST byte ptr [EBP + -0x4],0x1
004bae85	0f8585000000	JNZ 0x004baf10
004bae8b	8b75fc	MOV ESI,dword ptr [EBP + -0x4]
004bae8e	c1fe04	SAR ESI,0x4
004bae91	4e	DEC ESI
004bae92	83fe3f	CMP ESI,0x3f
004bae95	7603	JBE 0x004bae9a
004bae97	6a3f	PUSH 0x3f
004bae99	5e	POP ESI
004bae9a	8b4f04	MOV ECX,dword ptr [EDI + 0x4]
004bae9d	3b4f08	CMP ECX,dword ptr [EDI + 0x8]
004baea0	7547	JNZ 0x004baee9
004baea2	83fe20	CMP ESI,0x20
004baea5	731e	JNC 0x004baec5
004baea7	bb00000080	MOV EBX,0x80000000
004baeac	8bce	MOV ECX,ESI
004baeae	d3eb	SHR EBX,CL
004baeb0	8d740604	LEA ESI,[ESI + EAX*0x1 + 0x4]
004baeb4	f7d3	NOT EBX
004baeb6	215c9044	AND dword ptr [EAX + EDX*0x4 + 0x44],EBX
004baeba	fe0e	DEC byte ptr [ESI]
004baebc	7528	JNZ 0x004baee6
004baebe	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004baec1	2119	AND dword ptr [ECX],EBX
004baec3	eb21	JMP 0x004baee6
004baec5	8d4ee0	LEA ECX,[ESI + -0x20]
004baec8	bb00000080	MOV EBX,0x80000000
004baecd	d3eb	SHR EBX,CL
004baecf	8d4c0604	LEA ECX,[ESI + EAX*0x1 + 0x4]
004baed3	f7d3	NOT EBX
004baed5	219c90c4000000	AND dword ptr [EAX + EDX*0x4 + 0xc4],EBX
004baedc	fe09	DEC byte ptr [ECX]
004baede	7506	JNZ 0x004baee6
004baee0	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004baee3	215904	AND dword ptr [ECX + 0x4],EBX
004baee6	8b5d0c	MOV EBX,dword ptr [EBP + 0xc]
004baee9	8b4f08	MOV ECX,dword ptr [EDI + 0x8]
004baeec	8b7704	MOV ESI,dword ptr [EDI + 0x4]
004baeef	897104	MOV dword ptr [ECX + 0x4],ESI
004baef2	8b4f04	MOV ECX,dword ptr [EDI + 0x4]
004baef5	8b7708	MOV ESI,dword ptr [EDI + 0x8]
004baef8	897108	MOV dword ptr [ECX + 0x8],ESI
004baefb	8b7510	MOV ESI,dword ptr [EBP + 0x10]
004baefe	0375fc	ADD ESI,dword ptr [EBP + -0x4]
004baf01	897510	MOV dword ptr [EBP + 0x10],ESI
004baf04	c1fe04	SAR ESI,0x4
004baf07	4e	DEC ESI
004baf08	83fe3f	CMP ESI,0x3f
004baf0b	7603	JBE 0x004baf10
004baf0d	6a3f	PUSH 0x3f
004baf0f	5e	POP ESI
004baf10	8b4df4	MOV ECX,dword ptr [EBP + -0xc]
004baf13	8b7cf104	MOV EDI,dword ptr [ECX + ESI*0x8 + 0x4]
004baf17	8d0cf1	LEA ECX,[ECX + ESI*0x8]
004baf1a	897b04	MOV dword ptr [EBX + 0x4],EDI
004baf1d	894b08	MOV dword ptr [EBX + 0x8],ECX
004baf20	895904	MOV dword ptr [ECX + 0x4],EBX
004baf23	8b4b04	MOV ECX,dword ptr [EBX + 0x4]
004baf26	895908	MOV dword ptr [ECX + 0x8],EBX
004baf29	8b4b04	MOV ECX,dword ptr [EBX + 0x4]
004baf2c	3b4b08	CMP ECX,dword ptr [EBX + 0x8]
004baf2f	755c	JNZ 0x004baf8d
004baf31	8a4c0604	MOV CL,byte ptr [ESI + EAX*0x1 + 0x4]
004baf35	83fe20	CMP ESI,0x20
004baf38	884d0f	MOV byte ptr [EBP + 0xf],CL
004baf3b	fec1	INC CL
004baf3d	884c0604	MOV byte ptr [ESI + EAX*0x1 + 0x4],CL
004baf41	7321	JNC 0x004baf64
004baf43	807d0f00	CMP byte ptr [EBP + 0xf],0x0
004baf47	750e	JNZ 0x004baf57
004baf49	bf00000080	MOV EDI,0x80000000
004baf4e	8bce	MOV ECX,ESI
004baf50	d3ef	SHR EDI,CL
004baf52	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004baf55	0939	OR dword ptr [ECX],EDI
004baf57	8d449044	LEA EAX,[EAX + EDX*0x4 + 0x44]
004baf5b	ba00000080	MOV EDX,0x80000000
004baf60	8bce	MOV ECX,ESI
004baf62	eb25	JMP 0x004baf89
004baf64	807d0f00	CMP byte ptr [EBP + 0xf],0x0
004baf68	7510	JNZ 0x004baf7a
004baf6a	8d4ee0	LEA ECX,[ESI + -0x20]
004baf6d	bf00000080	MOV EDI,0x80000000
004baf72	d3ef	SHR EDI,CL
004baf74	8b4d08	MOV ECX,dword ptr [EBP + 0x8]
004baf77	097904	OR dword ptr [ECX + 0x4],EDI
004baf7a	8d8490c4000000	LEA EAX,[EAX + EDX*0x4 + 0xc4]
004baf81	8d4ee0	LEA ECX,[ESI + -0x20]
004baf84	ba00000080	MOV EDX,0x80000000
004baf89	d3ea	SHR EDX,CL
004baf8b	0910	OR dword ptr [EAX],EDX
004baf8d	8b4510	MOV EAX,dword ptr [EBP + 0x10]
004baf90	8903	MOV dword ptr [EBX],EAX
004baf92	894418fc	MOV dword ptr [EAX + EBX*0x1 + -0x4],EAX
004baf96	6a01	PUSH 0x1
004baf98	58	POP EAX
004baf99	5f	POP EDI
004baf9a	5e	POP ESI
004baf9b	5b	POP EBX
004baf9c	c9	LEAVE
004baf9d	c3	RET
