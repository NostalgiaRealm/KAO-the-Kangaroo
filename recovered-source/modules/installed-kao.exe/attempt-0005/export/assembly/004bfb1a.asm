; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bfb1a gap_routine_004bfb1a
004bfb1a	8b44240a	MOV EAX,dword ptr [ESP + 0xa]
004bfb1e	33c9	XOR ECX,ECX
004bfb20	6625f07f	AND AX,0x7ff0
004bfb24	663df07f	CMP AX,0x7ff0
004bfb28	0f95c1	SETNZ CL
004bfb2b	8bc1	MOV EAX,ECX
004bfb2d	c3	RET
