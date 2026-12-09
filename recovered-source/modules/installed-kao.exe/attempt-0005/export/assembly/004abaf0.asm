; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004abaf0 reviewed_ilt_target_004abaf0
004abaf0	8b442410	MOV EAX,dword ptr [ESP + 0x10]
004abaf4	8bc8	MOV ECX,EAX
004abaf6	48	DEC EAX
004abaf7	85c9	TEST ECX,ECX
004abaf9	0f86ab000000	JBE 0x004abbaa
004abaff	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
004abb03	8b542408	MOV EDX,dword ptr [ESP + 0x8]
004abb07	56	PUSH ESI
004abb08	8b742408	MOV ESI,dword ptr [ESP + 0x8]
004abb0c	57	PUSH EDI
004abb0d	83c10c	ADD ECX,0xc
004abb10	8d7801	LEA EDI,[EAX + 0x1]
004abb13	d906	FLD float ptr [ESI]
004abb15	d859f8	FCOMP float ptr [ECX + -0x8]
004abb18	dfe0	FNSTSW AX
004abb1a	f6c401	TEST AH,0x1
004abb1d	7404	JZ 0x004abb23
004abb1f	d906	FLD float ptr [ESI]
004abb21	eb03	JMP 0x004abb26
004abb23	d941f8	FLD float ptr [ECX + -0x8]
004abb26	d91e	FSTP float ptr [ESI]
004abb28	d94604	FLD float ptr [ESI + 0x4]
004abb2b	d859fc	FCOMP float ptr [ECX + -0x4]
004abb2e	dfe0	FNSTSW AX
004abb30	f6c401	TEST AH,0x1
004abb33	7405	JZ 0x004abb3a
004abb35	d94604	FLD float ptr [ESI + 0x4]
004abb38	eb03	JMP 0x004abb3d
004abb3a	d941fc	FLD float ptr [ECX + -0x4]
004abb3d	d95e04	FSTP float ptr [ESI + 0x4]
004abb40	d94608	FLD float ptr [ESI + 0x8]
004abb43	d819	FCOMP float ptr [ECX]
004abb45	dfe0	FNSTSW AX
004abb47	f6c401	TEST AH,0x1
004abb4a	7405	JZ 0x004abb51
004abb4c	d94608	FLD float ptr [ESI + 0x8]
004abb4f	eb02	JMP 0x004abb53
004abb51	d901	FLD float ptr [ECX]
004abb53	d95e08	FSTP float ptr [ESI + 0x8]
004abb56	d902	FLD float ptr [EDX]
004abb58	d85904	FCOMP float ptr [ECX + 0x4]
004abb5b	dfe0	FNSTSW AX
004abb5d	f6c441	TEST AH,0x41
004abb60	7504	JNZ 0x004abb66
004abb62	d902	FLD float ptr [EDX]
004abb64	eb03	JMP 0x004abb69
004abb66	d94104	FLD float ptr [ECX + 0x4]
004abb69	d91a	FSTP float ptr [EDX]
004abb6b	d94204	FLD float ptr [EDX + 0x4]
004abb6e	d85908	FCOMP float ptr [ECX + 0x8]
004abb71	dfe0	FNSTSW AX
004abb73	f6c441	TEST AH,0x41
004abb76	7505	JNZ 0x004abb7d
004abb78	d94204	FLD float ptr [EDX + 0x4]
004abb7b	eb03	JMP 0x004abb80
004abb7d	d94108	FLD float ptr [ECX + 0x8]
004abb80	d95a04	FSTP float ptr [EDX + 0x4]
004abb83	d94208	FLD float ptr [EDX + 0x8]
004abb86	d8590c	FCOMP float ptr [ECX + 0xc]
004abb89	dfe0	FNSTSW AX
004abb8b	f6c441	TEST AH,0x41
004abb8e	7505	JNZ 0x004abb95
004abb90	d94208	FLD float ptr [EDX + 0x8]
004abb93	eb03	JMP 0x004abb98
004abb95	d9410c	FLD float ptr [ECX + 0xc]
004abb98	d95a08	FSTP float ptr [EDX + 0x8]
004abb9b	81c100020000	ADD ECX,0x200
004abba1	4f	DEC EDI
004abba2	0f856bffffff	JNZ 0x004abb13
004abba8	5f	POP EDI
004abba9	5e	POP ESI
004abbaa	c3	RET
