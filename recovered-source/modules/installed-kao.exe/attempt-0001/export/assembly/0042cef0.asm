; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042cef0 FUN_0042cef0
0042cef0	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
0042cef4	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042cef8	d901	FLD float ptr [ECX]
0042cefa	d84030	FADD float ptr [EAX + 0x30]
0042cefd	d95830	FSTP float ptr [EAX + 0x30]
0042cf00	d94104	FLD float ptr [ECX + 0x4]
0042cf03	d84034	FADD float ptr [EAX + 0x34]
0042cf06	d95834	FSTP float ptr [EAX + 0x34]
0042cf09	d94108	FLD float ptr [ECX + 0x8]
0042cf0c	d84038	FADD float ptr [EAX + 0x38]
0042cf0f	d95838	FSTP float ptr [EAX + 0x38]
0042cf12	c3	RET
