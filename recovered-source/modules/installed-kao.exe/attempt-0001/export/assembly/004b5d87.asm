; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5d87 __startOneArgErrorHandling
004b5d87	55	PUSH EBP
004b5d88	8bec	MOV EBP,ESP
004b5d8a	83c4e0	ADD ESP,-0x20
004b5d8d	8945e0	MOV dword ptr [EBP + -0x20],EAX
004b5d90	dd5df8	FSTP double ptr [EBP + -0x8]
004b5d93	894de4	MOV dword ptr [EBP + -0x1c],ECX
004b5d96	8b4510	MOV EAX,dword ptr [EBP + 0x10]
004b5d99	8b4d14	MOV ECX,dword ptr [EBP + 0x14]
004b5d9c	8945e8	MOV dword ptr [EBP + -0x18],EAX
004b5d9f	894dec	MOV dword ptr [EBP + -0x14],ECX
004b5da2	8d4508	LEA EAX,[EBP + 0x8]
004b5da5	8d4de0	LEA ECX,[EBP + -0x20]
004b5da8	50	PUSH EAX
004b5da9	51	PUSH ECX
004b5daa	52	PUSH EDX
004b5dab	e8917e0000	CALL 0x004bdc41
004b5db0	83c40c	ADD ESP,0xc
004b5db3	dd45f8	FLD double ptr [EBP + -0x8]
004b5db6	66817d087f02	CMP word ptr [EBP + 0x8],0x27f
004b5dbc	7403	JZ 0x004b5dc1
004b5dbe	d96d08	FLDCW word ptr [EBP + 0x8]
004b5dc1	c9	LEAVE
004b5dc2	c3	RET
