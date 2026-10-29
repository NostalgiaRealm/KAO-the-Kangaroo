; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b3b00 FUN_004b3b00
004b3b00	837de000	CMP dword ptr [EBP + -0x20],0x0
004b3b04	7511	JNZ 0x004b3b17
004b3b06	ff7518	PUSH dword ptr [EBP + 0x18]
004b3b09	ff75e4	PUSH dword ptr [EBP + -0x1c]
004b3b0c	ff750c	PUSH dword ptr [EBP + 0xc]
004b3b0f	ff7508	PUSH dword ptr [EBP + 0x8]
004b3b12	e88ffaffff	CALL 0x004b35a6
004b3b17	c3	RET
