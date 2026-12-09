; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0045b020 FUN_0045b020
0045b020	d9442408	FLD float ptr [ESP + 0x8]
0045b024	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0045b028	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
0045b02c	d9580c	FSTP float ptr [EAX + 0xc]
0045b02f	894810	MOV dword ptr [EAX + 0x10],ECX
0045b032	c3	RET
