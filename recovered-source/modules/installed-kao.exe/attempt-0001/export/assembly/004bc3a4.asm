; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc3a4 __frnd
004bc3a4	55	PUSH EBP
004bc3a5	8bec	MOV EBP,ESP
004bc3a7	51	PUSH ECX
004bc3a8	51	PUSH ECX
004bc3a9	dd4508	FLD double ptr [EBP + 0x8]
004bc3ac	d9fc	FRNDINT
004bc3ae	dd5df8	FSTP double ptr [EBP + -0x8]
004bc3b1	dd45f8	FLD double ptr [EBP + -0x8]
004bc3b4	c9	LEAVE
004bc3b5	c3	RET
