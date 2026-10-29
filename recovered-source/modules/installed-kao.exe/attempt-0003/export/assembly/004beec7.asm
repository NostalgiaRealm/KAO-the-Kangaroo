; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004beec7 FUN_004beec7
004beec7	833dfc95640000	CMP dword ptr [0x006495fc],0x0
004beece	7512	JNZ 0x004beee2
004beed0	6afd	PUSH -0x3
004beed2	e81cfcffff	CALL 0x004beaf3
004beed7	59	POP ECX
004beed8	c705fc95640001000000	MOV dword ptr [0x006495fc],0x1
004beee2	c3	RET
