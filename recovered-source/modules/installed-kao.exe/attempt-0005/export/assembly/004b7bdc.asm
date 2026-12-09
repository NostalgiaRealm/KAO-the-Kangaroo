; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b7bdc FUN_004b7bdc
004b7bdc	8b542404	MOV EDX,dword ptr [ESP + 0x4]
004b7be0	ff4a04	DEC dword ptr [EDX + 0x4]
004b7be3	7809	JS 0x004b7bee
004b7be5	8b0a	MOV ECX,dword ptr [EDX]
004b7be7	0fb601	MOVZX EAX,byte ptr [ECX]
004b7bea	41	INC ECX
004b7beb	890a	MOV dword ptr [EDX],ECX
004b7bed	c3	RET
004b7bee	52	PUSH EDX
004b7bef	e80d240000	CALL 0x004ba001
004b7bf4	59	POP ECX
004b7bf5	c3	RET
