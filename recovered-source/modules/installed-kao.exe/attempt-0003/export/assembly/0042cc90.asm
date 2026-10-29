; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042cc90 reviewed_ilt_target_0042cc90
0042cc90	d9442408	FLD float ptr [ESP + 0x8]
0042cc94	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042cc98	8b542408	MOV EDX,dword ptr [ESP + 0x8]
0042cc9c	33c9	XOR ECX,ECX
0042cc9e	d918	FSTP float ptr [EAX]
0042cca0	894804	MOV dword ptr [EAX + 0x4],ECX
0042cca3	894808	MOV dword ptr [EAX + 0x8],ECX
0042cca6	894810	MOV dword ptr [EAX + 0x10],ECX
0042cca9	895014	MOV dword ptr [EAX + 0x14],EDX
0042ccac	894818	MOV dword ptr [EAX + 0x18],ECX
0042ccaf	894820	MOV dword ptr [EAX + 0x20],ECX
0042ccb2	894824	MOV dword ptr [EAX + 0x24],ECX
0042ccb5	895028	MOV dword ptr [EAX + 0x28],EDX
0042ccb8	894830	MOV dword ptr [EAX + 0x30],ECX
0042ccbb	894834	MOV dword ptr [EAX + 0x34],ECX
0042ccbe	894838	MOV dword ptr [EAX + 0x38],ECX
0042ccc1	c3	RET
