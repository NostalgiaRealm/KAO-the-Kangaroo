; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0048df70 FUN_0048df70
0048df70	8b442408	MOV EAX,dword ptr [ESP + 0x8]
0048df74	53	PUSH EBX
0048df75	56	PUSH ESI
0048df76	8b74240c	MOV ESI,dword ptr [ESP + 0xc]
0048df7a	57	PUSH EDI
0048df7b	33ff	XOR EDI,EDI
0048df7d	897e48	MOV dword ptr [ESI + 0x48],EDI
0048df80	8b08	MOV ECX,dword ptr [EAX]
0048df82	890e	MOV dword ptr [ESI],ECX
0048df84	8b5004	MOV EDX,dword ptr [EAX + 0x4]
0048df87	895604	MOV dword ptr [ESI + 0x4],EDX
0048df8a	8b4808	MOV ECX,dword ptr [EAX + 0x8]
0048df8d	8d5024	LEA EDX,[EAX + 0x24]
0048df90	894e08	MOV dword ptr [ESI + 0x8],ECX
0048df93	8d4e0c	LEA ECX,[ESI + 0xc]
0048df96	8b1a	MOV EBX,dword ptr [EDX]
0048df98	8919	MOV dword ptr [ECX],EBX
0048df9a	8b5a04	MOV EBX,dword ptr [EDX + 0x4]
0048df9d	895904	MOV dword ptr [ECX + 0x4],EBX
0048dfa0	8b5208	MOV EDX,dword ptr [EDX + 0x8]
0048dfa3	897e18	MOV dword ptr [ESI + 0x18],EDI
0048dfa6	895108	MOV dword ptr [ECX + 0x8],EDX
0048dfa9	8b5654	MOV EDX,dword ptr [ESI + 0x54]
0048dfac	83c9ff	OR ECX,0xffffffff
0048dfaf	897e1c	MOV dword ptr [ESI + 0x1c],EDI
0048dfb2	3bd1	CMP EDX,ECX
0048dfb4	897e20	MOV dword ptr [ESI + 0x20],EDI
0048dfb7	c7464c28000000	MOV dword ptr [ESI + 0x4c],0x28
0048dfbe	894e44	MOV dword ptr [ESI + 0x44],ECX
0048dfc1	897e40	MOV dword ptr [ESI + 0x40],EDI
0048dfc4	7527	JNZ 0x0048dfed
0048dfc6	bb01000000	MOV EBX,0x1
0048dfcb	895e58	MOV dword ptr [ESI + 0x58],EBX
0048dfce	8b0d00cc5800	MOV ECX,dword ptr [0x0058cc00]
0048dfd4	8b504c	MOV EDX,dword ptr [EAX + 0x4c]
0048dfd7	51	PUSH ECX
0048dfd8	52	PUSH EDX
0048dfd9	e89f49f7ff	CALL 0x0040297d
0048dfde	894654	MOV dword ptr [ESI + 0x54],EAX
0048dfe1	897834	MOV dword ptr [EAX + 0x34],EDI
0048dfe4	8b4654	MOV EAX,dword ptr [ESI + 0x54]
0048dfe7	83c408	ADD ESP,0x8
0048dfea	88583e	MOV byte ptr [EAX + 0x3e],BL
0048dfed	5f	POP EDI
0048dfee	5e	POP ESI
0048dfef	5b	POP EBX
0048dff0	c3	RET
