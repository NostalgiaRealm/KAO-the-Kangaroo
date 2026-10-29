; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc3b6 FUN_004bc3b6
004bc3b6	55	PUSH EBP
004bc3b7	8bec	MOV EBP,ESP
004bc3b9	51	PUSH ECX
004bc3ba	51	PUSH ECX
004bc3bb	8b4510	MOV EAX,dword ptr [EBP + 0x10]
004bc3be	8b4d0e	MOV ECX,dword ptr [EBP + 0xe]
004bc3c1	dd4508	FLD double ptr [EBP + 0x8]
004bc3c4	05fe030000	ADD EAX,0x3fe
004bc3c9	6681e10f80	AND CX,0x800f
004bc3ce	dd5df8	FSTP double ptr [EBP + -0x8]
004bc3d1	c1e004	SHL EAX,0x4
004bc3d4	0bc1	OR EAX,ECX
004bc3d6	668945fe	MOV word ptr [EBP + -0x2],AX
004bc3da	dd45f8	FLD double ptr [EBP + -0x8]
004bc3dd	c9	LEAVE
004bc3de	c3	RET
