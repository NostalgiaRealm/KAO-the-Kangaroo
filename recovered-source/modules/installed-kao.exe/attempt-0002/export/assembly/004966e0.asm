; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004966e0 reviewed_ilt_target_004966e0
004966e0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
004966e4	8a486d	MOV CL,byte ptr [EAX + 0x6d]
004966e7	80e1fe	AND CL,0xfe
004966ea	80c902	OR CL,0x2
004966ed	88486d	MOV byte ptr [EAX + 0x6d],CL
004966f0	c3	RET
