; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b33d4 gap_routine_004b33d4
004b33d4	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004b33d8	8b0df0084e00	MOV ECX,dword ptr [0x004e08f0]
004b33de	8a0441	MOV AL,byte ptr [ECX + EAX*0x2]
004b33e1	83e010	AND EAX,0x10
004b33e4	c3	RET
