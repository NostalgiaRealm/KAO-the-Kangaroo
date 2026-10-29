; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bdf5f FUN_004bdf5f
004bdf5f	53	PUSH EBX
004bdf60	8b5c2408	MOV EBX,dword ptr [ESP + 0x8]
004bdf64	83fbff	CMP EBX,-0x1
004bdf67	56	PUSH ESI
004bdf68	7441	JZ 0x004bdfab
004bdf6a	8b742410	MOV ESI,dword ptr [ESP + 0x10]
004bdf6e	8b460c	MOV EAX,dword ptr [ESI + 0xc]
004bdf71	a801	TEST AL,0x1
004bdf73	7508	JNZ 0x004bdf7d
004bdf75	a880	TEST AL,0x80
004bdf77	7432	JZ 0x004bdfab
004bdf79	a802	TEST AL,0x2
004bdf7b	752e	JNZ 0x004bdfab
004bdf7d	837e0800	CMP dword ptr [ESI + 0x8],0x0
004bdf81	7507	JNZ 0x004bdf8a
004bdf83	56	PUSH ESI
004bdf84	e844000000	CALL 0x004bdfcd
004bdf89	59	POP ECX
004bdf8a	8b06	MOV EAX,dword ptr [ESI]
004bdf8c	3b4608	CMP EAX,dword ptr [ESI + 0x8]
004bdf8f	7509	JNZ 0x004bdf9a
004bdf91	837e0400	CMP dword ptr [ESI + 0x4],0x0
004bdf95	7514	JNZ 0x004bdfab
004bdf97	40	INC EAX
004bdf98	8906	MOV dword ptr [ESI],EAX
004bdf9a	f6460c40	TEST byte ptr [ESI + 0xc],0x40
004bdf9e	7411	JZ 0x004bdfb1
004bdfa0	ff0e	DEC dword ptr [ESI]
004bdfa2	8b06	MOV EAX,dword ptr [ESI]
004bdfa4	3818	CMP byte ptr [EAX],BL
004bdfa6	740f	JZ 0x004bdfb7
004bdfa8	40	INC EAX
004bdfa9	8906	MOV dword ptr [ESI],EAX
004bdfab	83c8ff	OR EAX,0xffffffff
004bdfae	5e	POP ESI
004bdfaf	5b	POP EBX
004bdfb0	c3	RET
004bdfb1	ff0e	DEC dword ptr [ESI]
004bdfb3	8b06	MOV EAX,dword ptr [ESI]
004bdfb5	8818	MOV byte ptr [EAX],BL
004bdfb7	8b460c	MOV EAX,dword ptr [ESI + 0xc]
004bdfba	ff4604	INC dword ptr [ESI + 0x4]
004bdfbd	24ef	AND AL,0xef
004bdfbf	0c01	OR AL,0x1
004bdfc1	89460c	MOV dword ptr [ESI + 0xc],EAX
004bdfc4	8bc3	MOV EAX,EBX
004bdfc6	25ff000000	AND EAX,0xff
004bdfcb	ebe1	JMP 0x004bdfae
