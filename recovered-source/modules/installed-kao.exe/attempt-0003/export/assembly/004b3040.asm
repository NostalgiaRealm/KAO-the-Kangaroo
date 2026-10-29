; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b3040 __ftol
004b3040	55	PUSH EBP
004b3041	8bec	MOV EBP,ESP
004b3043	83c4f4	ADD ESP,-0xc
004b3046	9bd97dfe	FSTCW word ptr [EBP + -0x2]
004b304a	9b	WAIT
004b304b	668b45fe	MOV AX,word ptr [EBP + -0x2]
004b304f	80cc0c	OR AH,0xc
004b3052	668945fc	MOV word ptr [EBP + -0x4],AX
004b3056	d96dfc	FLDCW word ptr [EBP + -0x4]
004b3059	df7df4	FISTP qword ptr [EBP + -0xc]
004b305c	d96dfe	FLDCW word ptr [EBP + -0x2]
004b305f	8b45f4	MOV EAX,dword ptr [EBP + -0xc]
004b3062	8b55f8	MOV EDX,dword ptr [EBP + -0x8]
004b3065	c9	LEAVE
004b3066	c3	RET
