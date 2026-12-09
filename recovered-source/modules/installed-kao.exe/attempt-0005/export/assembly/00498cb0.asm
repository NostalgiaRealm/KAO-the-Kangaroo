; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00498cb0 reviewed_ilt_target_00498cb0
00498cb0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00498cb4	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
00498cb8	d900	FLD float ptr [EAX]
00498cba	d9e0	FCHS
00498cbc	d919	FSTP float ptr [ECX]
00498cbe	d94004	FLD float ptr [EAX + 0x4]
00498cc1	d9e0	FCHS
00498cc3	d95904	FSTP float ptr [ECX + 0x4]
00498cc6	d94008	FLD float ptr [EAX + 0x8]
00498cc9	d9e0	FCHS
00498ccb	d95908	FSTP float ptr [ECX + 0x8]
00498cce	8b400c	MOV EAX,dword ptr [EAX + 0xc]
00498cd1	89410c	MOV dword ptr [ECX + 0xc],EAX
00498cd4	c3	RET
