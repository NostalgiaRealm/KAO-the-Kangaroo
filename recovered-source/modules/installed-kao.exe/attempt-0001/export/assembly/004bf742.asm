; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bf742 __copysign
004bf742	55	PUSH EBP
004bf743	8bec	MOV EBP,ESP
004bf745	51	PUSH ECX
004bf746	51	PUSH ECX
004bf747	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bf74a	8945f8	MOV dword ptr [EBP + -0x8],EAX
004bf74d	8b4514	MOV EAX,dword ptr [EBP + 0x14]
004bf750	33450c	XOR EAX,dword ptr [EBP + 0xc]
004bf753	25ffffff7f	AND EAX,0x7fffffff
004bf758	334514	XOR EAX,dword ptr [EBP + 0x14]
004bf75b	8945fc	MOV dword ptr [EBP + -0x4],EAX
004bf75e	dd45f8	FLD double ptr [EBP + -0x8]
004bf761	c9	LEAVE
004bf762	c3	RET
