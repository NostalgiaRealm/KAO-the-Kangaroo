; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042cfb0 FUN_0042cfb0
0042cfb0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
0042cfb4	56	PUSH ESI
0042cfb5	25ffff0000	AND EAX,0xffff
0042cfba	33c9	XOR ECX,ECX
0042cfbc	c1e803	SHR EAX,0x3
0042cfbf	c1e002	SHL EAX,0x2
0042cfc2	ba0000803f	MOV EDX,0x3f800000
0042cfc7	d9807c8c6200	FLD float ptr [EAX + 0x628c7c]
0042cfcd	8b807cac6200	MOV EAX,dword ptr [EAX + 0x62ac7c]
0042cfd3	8944240c	MOV dword ptr [ESP + 0xc],EAX
0042cfd7	8b442408	MOV EAX,dword ptr [ESP + 0x8]
0042cfdb	d944240c	FLD float ptr [ESP + 0xc]
0042cfdf	8b74240c	MOV ESI,dword ptr [ESP + 0xc]
0042cfe3	894804	MOV dword ptr [EAX + 0x4],ECX
0042cfe6	d918	FSTP float ptr [EAX]
0042cfe8	897028	MOV dword ptr [EAX + 0x28],ESI
0042cfeb	89480c	MOV dword ptr [EAX + 0xc],ECX
0042cfee	d9c0	FLD ST0
0042cff0	d9e0	FCHS
0042cff2	d95808	FSTP float ptr [EAX + 0x8]
0042cff5	894810	MOV dword ptr [EAX + 0x10],ECX
0042cff8	895014	MOV dword ptr [EAX + 0x14],EDX
0042cffb	d95820	FSTP float ptr [EAX + 0x20]
0042cffe	894818	MOV dword ptr [EAX + 0x18],ECX
0042d001	89481c	MOV dword ptr [EAX + 0x1c],ECX
0042d004	894824	MOV dword ptr [EAX + 0x24],ECX
0042d007	89482c	MOV dword ptr [EAX + 0x2c],ECX
0042d00a	894830	MOV dword ptr [EAX + 0x30],ECX
0042d00d	894834	MOV dword ptr [EAX + 0x34],ECX
0042d010	894838	MOV dword ptr [EAX + 0x38],ECX
0042d013	89503c	MOV dword ptr [EAX + 0x3c],EDX
0042d016	5e	POP ESI
0042d017	c3	RET
