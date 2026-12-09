; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045eaa8 FUN_0045eaa8
0045eaa8	55	PUSH EBP
0045eaa9	8bec	MOV EBP,ESP
0045eaab	83c4f0	ADD ESP,-0x10
0045eaae	53	PUSH EBX
0045eaaf	56	PUSH ESI
0045eab0	57	PUSH EDI
0045eab1	8b5820	MOV EBX,dword ptr [EAX + 0x20]
0045eab4	895dfc	MOV dword ptr [EBP + -0x4],EBX
0045eab7	8b406c	MOV EAX,dword ptr [EAX + 0x6c]
0045eaba	8945f8	MOV dword ptr [EBP + -0x8],EAX
0045eabd	eb4a	JMP 0x0045eb09
0045eabf	33c0	XOR EAX,EAX
0045eac1	8945f4	MOV dword ptr [EBP + -0xc],EAX
0045eac4	8bc2	MOV EAX,EDX
0045eac6	8945f0	MOV dword ptr [EBP + -0x10],EAX
0045eac9	8b45f4	MOV EAX,dword ptr [EBP + -0xc]
0045eacc	3b45fc	CMP EAX,dword ptr [EBP + -0x4]
0045eacf	7d33	JGE 0x0045eb04
0045ead1	8b45f0	MOV EAX,dword ptr [EBP + -0x10]
0045ead4	8b5d0c	MOV EBX,dword ptr [EBP + 0xc]
0045ead7	8b7df8	MOV EDI,dword ptr [EBP + -0x8]
0045eada	8b33	MOV ESI,dword ptr [EBX]
0045eadc	8b00	MOV EAX,dword ptr [EAX]
0045eade	0375f4	ADD ESI,dword ptr [EBP + -0xc]
0045eae1	85ff	TEST EDI,EDI
0045eae3	8b0488	MOV EAX,dword ptr [EAX + ECX*0x4]
0045eae6	760d	JBE 0x0045eaf5
0045eae8	8a18	MOV BL,byte ptr [EAX]
0045eaea	881e	MOV byte ptr [ESI],BL
0045eaec	40	INC EAX
0045eaed	0375fc	ADD ESI,dword ptr [EBP + -0x4]
0045eaf0	4f	DEC EDI
0045eaf1	85ff	TEST EDI,EDI
0045eaf3	77f3	JA 0x0045eae8
0045eaf5	ff45f4	INC dword ptr [EBP + -0xc]
0045eaf8	8345f004	ADD dword ptr [EBP + -0x10],0x4
0045eafc	8b45f4	MOV EAX,dword ptr [EBP + -0xc]
0045eaff	3b45fc	CMP EAX,dword ptr [EBP + -0x4]
0045eb02	7ccd	JL 0x0045ead1
0045eb04	41	INC ECX
0045eb05	83450c04	ADD dword ptr [EBP + 0xc],0x4
0045eb09	ff4d08	DEC dword ptr [EBP + 0x8]
0045eb0c	79b1	JNS 0x0045eabf
0045eb0e	5f	POP EDI
0045eb0f	5e	POP ESI
0045eb10	5b	POP EBX
0045eb11	8be5	MOV ESP,EBP
0045eb13	5d	POP EBP
0045eb14	c20800	RET 0x8
