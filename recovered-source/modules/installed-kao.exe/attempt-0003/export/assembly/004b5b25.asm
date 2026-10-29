; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5b25 __cfltcvt
004b5b25	55	PUSH EBP
004b5b26	8bec	MOV EBP,ESP
004b5b28	837d1065	CMP dword ptr [EBP + 0x10],0x65
004b5b2c	7432	JZ 0x004b5b60
004b5b2e	837d1045	CMP dword ptr [EBP + 0x10],0x45
004b5b32	742c	JZ 0x004b5b60
004b5b34	837d1066	CMP dword ptr [EBP + 0x10],0x66
004b5b38	7513	JNZ 0x004b5b4d
004b5b3a	ff7514	PUSH dword ptr [EBP + 0x14]
004b5b3d	ff750c	PUSH dword ptr [EBP + 0xc]
004b5b40	ff7508	PUSH dword ptr [EBP + 0x8]
004b5b43	e81afeffff	CALL 0x004b5962
004b5b48	83c40c	ADD ESP,0xc
004b5b4b	5d	POP EBP
004b5b4c	c3	RET
004b5b4d	ff7518	PUSH dword ptr [EBP + 0x18]
004b5b50	ff7514	PUSH dword ptr [EBP + 0x14]
004b5b53	ff750c	PUSH dword ptr [EBP + 0xc]
004b5b56	ff7508	PUSH dword ptr [EBP + 0x8]
004b5b59	e8e2feffff	CALL 0x004b5a40
004b5b5e	eb11	JMP 0x004b5b71
004b5b60	ff7518	PUSH dword ptr [EBP + 0x18]
004b5b63	ff7514	PUSH dword ptr [EBP + 0x14]
004b5b66	ff750c	PUSH dword ptr [EBP + 0xc]
004b5b69	ff7508	PUSH dword ptr [EBP + 0x8]
004b5b6c	e8edfcffff	CALL 0x004b585e
004b5b71	83c410	ADD ESP,0x10
004b5b74	5d	POP EBP
004b5b75	c3	RET
