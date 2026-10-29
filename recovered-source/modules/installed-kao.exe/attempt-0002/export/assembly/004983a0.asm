; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004983a0 reviewed_ilt_target_004983a0
004983a0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004983a4	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
004983a8	d9442408	FLD float ptr [ESP + 0x8]
004983ac	8b542410	MOV EDX,dword ptr [ESP + 0x10]
004983b0	894804	MOV dword ptr [EAX + 0x4],ECX
004983b3	8b4c2414	MOV ECX,dword ptr [ESP + 0x14]
004983b7	895008	MOV dword ptr [EAX + 0x8],EDX
004983ba	d918	FSTP float ptr [EAX]
004983bc	89480c	MOV dword ptr [EAX + 0xc],ECX
004983bf	c3	RET
