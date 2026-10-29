; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bd3ca FUN_004bd3ca
004bd3ca	55	PUSH EBP
004bd3cb	8bec	MOV EBP,ESP
004bd3cd	51	PUSH ECX
004bd3ce	9bdd7dfc	FSTSW word ptr [EBP + -0x4]
004bd3d2	ff75fc	PUSH dword ptr [EBP + -0x4]
004bd3d5	e8a7010000	CALL 0x004bd581
004bd3da	59	POP ECX
004bd3db	c9	LEAVE
004bd3dc	c3	RET
