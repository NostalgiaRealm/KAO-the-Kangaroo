; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bbc3e FUN_004bbc3e
004bbc3e	55	PUSH EBP
004bbc3f	8bec	MOV EBP,ESP
004bbc41	51	PUSH ECX
004bbc42	51	PUSH ECX
004bbc43	dd450c	FLD double ptr [EBP + 0xc]
004bbc46	dc4514	FADD double ptr [EBP + 0x14]
004bbc49	833de8334e0000	CMP dword ptr [0x004e33e8],0x0
004bbc50	dd5df8	FSTP double ptr [EBP + -0x8]
004bbc53	752a	JNZ 0x004bbc7f
004bbc55	ff751c	PUSH dword ptr [EBP + 0x1c]
004bbc58	dd45f8	FLD double ptr [EBP + -0x8]
004bbc5b	51	PUSH ECX
004bbc5c	51	PUSH ECX
004bbc5d	dd1c24	FSTP double ptr [ESP]
004bbc60	dd4514	FLD double ptr [EBP + 0x14]
004bbc63	51	PUSH ECX
004bbc64	51	PUSH ECX
004bbc65	dd1c24	FSTP double ptr [ESP]
004bbc68	dd450c	FLD double ptr [EBP + 0xc]
004bbc6b	51	PUSH ECX
004bbc6c	51	PUSH ECX
004bbc6d	dd1c24	FSTP double ptr [ESP]
004bbc70	ff7508	PUSH dword ptr [EBP + 0x8]
004bbc73	6a01	PUSH 0x1
004bbc75	e82a060000	CALL 0x004bc2a4
004bbc7a	83c424	ADD ESP,0x24
004bbc7d	c9	LEAVE
004bbc7e	c3	RET
004bbc7f	68ffff0000	PUSH 0xffff
004bbc84	c705bc7b640021000000	MOV dword ptr [0x00647bbc],0x21
004bbc8e	ff751c	PUSH dword ptr [EBP + 0x1c]
004bbc91	e8e5080000	CALL 0x004bc57b
004bbc96	dd45f8	FLD double ptr [EBP + -0x8]
004bbc99	59	POP ECX
004bbc9a	59	POP ECX
004bbc9b	c9	LEAVE
004bbc9c	c3	RET
