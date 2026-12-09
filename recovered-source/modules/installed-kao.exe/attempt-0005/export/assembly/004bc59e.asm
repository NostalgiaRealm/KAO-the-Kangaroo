; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc59e FUN_004bc59e
004bc59e	55	PUSH EBP
004bc59f	8bec	MOV EBP,ESP
004bc5a1	51	PUSH ECX
004bc5a2	51	PUSH ECX
004bc5a3	8a4d08	MOV CL,byte ptr [EBP + 0x8]
004bc5a6	f6c101	TEST CL,0x1
004bc5a9	740a	JZ 0x004bc5b5
004bc5ab	db2db02f4e00	FLD extended double ptr [0x004e2fb0]
004bc5b1	db5d08	FISTP dword ptr [EBP + 0x8]
004bc5b4	9b	WAIT
004bc5b5	f6c108	TEST CL,0x8
004bc5b8	7410	JZ 0x004bc5ca
004bc5ba	9bdfe0	FSTSW AX
004bc5bd	db2db02f4e00	FLD extended double ptr [0x004e2fb0]
004bc5c3	dd5df8	FSTP double ptr [EBP + -0x8]
004bc5c6	9b	WAIT
004bc5c7	9bdfe0	FSTSW AX
004bc5ca	f6c110	TEST CL,0x10
004bc5cd	740a	JZ 0x004bc5d9
004bc5cf	db2dbc2f4e00	FLD extended double ptr [0x004e2fbc]
004bc5d5	dd5df8	FSTP double ptr [EBP + -0x8]
004bc5d8	9b	WAIT
004bc5d9	f6c104	TEST CL,0x4
004bc5dc	7409	JZ 0x004bc5e7
004bc5de	d9ee	FLDZ
004bc5e0	d9e8	FLD1
004bc5e2	def1	FDIVRP
004bc5e4	ddd8	FSTP ST0
004bc5e6	9b	WAIT
004bc5e7	f6c120	TEST CL,0x20
004bc5ea	7406	JZ 0x004bc5f2
004bc5ec	d9eb	FLDPI
004bc5ee	dd5df8	FSTP double ptr [EBP + -0x8]
004bc5f1	9b	WAIT
004bc5f2	c9	LEAVE
004bc5f3	c3	RET
