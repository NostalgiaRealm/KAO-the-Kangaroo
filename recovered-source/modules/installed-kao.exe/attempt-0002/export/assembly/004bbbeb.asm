; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bbbeb FUN_004bbbeb
004bbbeb	55	PUSH EBP
004bbbec	8bec	MOV EBP,ESP
004bbbee	833de8334e0000	CMP dword ptr [0x004e33e8],0x0
004bbbf5	7529	JNZ 0x004bbc20
004bbbf7	ff7514	PUSH dword ptr [EBP + 0x14]
004bbbfa	dd450c	FLD double ptr [EBP + 0xc]
004bbbfd	51	PUSH ECX
004bbbfe	51	PUSH ECX
004bbbff	dd1c24	FSTP double ptr [ESP]
004bbc02	51	PUSH ECX
004bbc03	51	PUSH ECX
004bbc04	d9ee	FLDZ
004bbc06	dd1c24	FSTP double ptr [ESP]
004bbc09	dd450c	FLD double ptr [EBP + 0xc]
004bbc0c	51	PUSH ECX
004bbc0d	51	PUSH ECX
004bbc0e	dd1c24	FSTP double ptr [ESP]
004bbc11	ff7508	PUSH dword ptr [EBP + 0x8]
004bbc14	6a01	PUSH 0x1
004bbc16	e889060000	CALL 0x004bc2a4
004bbc1b	83c424	ADD ESP,0x24
004bbc1e	5d	POP EBP
004bbc1f	c3	RET
004bbc20	68ffff0000	PUSH 0xffff
004bbc25	c705bc7b640021000000	MOV dword ptr [0x00647bbc],0x21
004bbc2f	ff7514	PUSH dword ptr [EBP + 0x14]
004bbc32	e844090000	CALL 0x004bc57b
004bbc37	dd450c	FLD double ptr [EBP + 0xc]
004bbc3a	59	POP ECX
004bbc3b	59	POP ECX
004bbc3c	5d	POP EBP
004bbc3d	c3	RET
