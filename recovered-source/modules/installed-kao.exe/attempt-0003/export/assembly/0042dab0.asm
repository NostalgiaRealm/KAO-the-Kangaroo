; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042dab0 reviewed_ilt_target_0042dab0
0042dab0	d9442408	FLD float ptr [ESP + 0x8]
0042dab4	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042dab8	33c9	XOR ECX,ECX
0042daba	dcc0	FADD ST0,ST0
0042dabc	ba0000803f	MOV EDX,0x3f800000
0042dac1	c700000080bf	MOV dword ptr [EAX],0xbf800000
0042dac7	894804	MOV dword ptr [EAX + 0x4],ECX
0042daca	894808	MOV dword ptr [EAX + 0x8],ECX
0042dacd	89480c	MOV dword ptr [EAX + 0xc],ECX
0042dad0	894810	MOV dword ptr [EAX + 0x10],ECX
0042dad3	d95830	FSTP float ptr [EAX + 0x30]
0042dad6	895014	MOV dword ptr [EAX + 0x14],EDX
0042dad9	894818	MOV dword ptr [EAX + 0x18],ECX
0042dadc	89481c	MOV dword ptr [EAX + 0x1c],ECX
0042dadf	894820	MOV dword ptr [EAX + 0x20],ECX
0042dae2	894824	MOV dword ptr [EAX + 0x24],ECX
0042dae5	895028	MOV dword ptr [EAX + 0x28],EDX
0042dae8	89482c	MOV dword ptr [EAX + 0x2c],ECX
0042daeb	894834	MOV dword ptr [EAX + 0x34],ECX
0042daee	894838	MOV dword ptr [EAX + 0x38],ECX
0042daf1	89503c	MOV dword ptr [EAX + 0x3c],EDX
0042daf4	c3	RET
