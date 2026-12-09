; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b8af6 gap_routine_004b8af6
004b8af6	8b65e8	MOV ESP,dword ptr [EBP + -0x18]
004b8af9	8365d400	AND dword ptr [EBP + -0x2c],0x0
004b8afd	6aff	PUSH -0x1
004b8aff	8d45f0	LEA EAX,[EBP + -0x10]
004b8b02	50	PUSH EAX
004b8b03	e8e2aeffff	CALL 0x004b39ea
004b8b08	59	POP ECX
004b8b09	59	POP ECX
004b8b0a	33c0	XOR EAX,EAX
004b8b0c	ebcf	JMP 0x004b8add
