; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b89bf direct_filter_callee_004b89bf
004b89bf	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004b89c3	8b00	MOV EAX,dword ptr [EAX]
004b89c5	813863736de0	CMP dword ptr [EAX],0xe06d7363
004b89cb	7403	JZ 0x004b89d0
004b89cd	33c0	XOR EAX,EAX
004b89cf	c3	RET
004b89d0	e9efe6ffff	JMP 0x004b70c4
