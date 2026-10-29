; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004abaa0 FUN_004abaa0
004abaa0	56	PUSH ESI
004abaa1	8b742408	MOV ESI,dword ptr [ESP + 0x8]
004abaa5	8b4638	MOV EAX,dword ptr [ESI + 0x38]
004abaa8	85c0	TEST EAX,EAX
004abaaa	7d0e	JGE 0x004ababa
004abaac	56	PUSH ESI
004abaad	68e8fc4d00	PUSH 0x4dfce8
004abab2	e82d67f5ff	CALL 0x004021e4
004abab7	83c408	ADD ESP,0x8
004ababa	8b4644	MOV EAX,dword ptr [ESI + 0x44]
004ababd	85c0	TEST EAX,EAX
004ababf	740e	JZ 0x004abacf
004abac1	8b463c	MOV EAX,dword ptr [ESI + 0x3c]
004abac4	6a00	PUSH 0x0
004abac6	50	PUSH EAX
004abac7	e82f5ff5ff	CALL 0x004019fb
004abacc	83c408	ADD ESP,0x8
004abacf	5e	POP ESI
004abad0	c3	RET
