; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042db90 reviewed_ilt_target_0042db90
0042db90	d9442408	FLD float ptr [ESP + 0x8]
0042db94	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042db98	ba0000803f	MOV EDX,0x3f800000
0042db9d	dcc0	FADD ST0,ST0
0042db9f	33c9	XOR ECX,ECX
0042dba1	8910	MOV dword ptr [EAX],EDX
0042dba3	894804	MOV dword ptr [EAX + 0x4],ECX
0042dba6	894808	MOV dword ptr [EAX + 0x8],ECX
0042dba9	89480c	MOV dword ptr [EAX + 0xc],ECX
0042dbac	894810	MOV dword ptr [EAX + 0x10],ECX
0042dbaf	d95838	FSTP float ptr [EAX + 0x38]
0042dbb2	895014	MOV dword ptr [EAX + 0x14],EDX
0042dbb5	894818	MOV dword ptr [EAX + 0x18],ECX
0042dbb8	89481c	MOV dword ptr [EAX + 0x1c],ECX
0042dbbb	894820	MOV dword ptr [EAX + 0x20],ECX
0042dbbe	894824	MOV dword ptr [EAX + 0x24],ECX
0042dbc1	c74028000080bf	MOV dword ptr [EAX + 0x28],0xbf800000
0042dbc8	89482c	MOV dword ptr [EAX + 0x2c],ECX
0042dbcb	894830	MOV dword ptr [EAX + 0x30],ECX
0042dbce	894834	MOV dword ptr [EAX + 0x34],ECX
0042dbd1	89503c	MOV dword ptr [EAX + 0x3c],EDX
0042dbd4	c3	RET
