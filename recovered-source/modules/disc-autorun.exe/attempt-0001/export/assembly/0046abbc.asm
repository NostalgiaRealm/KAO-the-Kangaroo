; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0046abbc FUN_0046abbc
0046abbc	53	PUSH EBX
0046abbd	83780c00	CMP dword ptr [EAX + 0xc],0x0
0046abc1	7409	JZ 0x0046abcc
0046abc3	8b44905c	MOV EAX,dword ptr [EAX + EDX*0x4 + 0x5c]
0046abc7	ff0488	INC dword ptr [EAX + ECX*0x4]
0046abca	5b	POP EBX
0046abcb	c3	RET
0046abcc	8b54904c	MOV EDX,dword ptr [EAX + EDX*0x4 + 0x4c]
0046abd0	8b1c8a	MOV EBX,dword ptr [EDX + ECX*0x4]
0046abd3	0fbe940a00040000	MOVSX EDX,byte ptr [EDX + ECX*0x1 + 0x400]
0046abdb	8bca	MOV ECX,EDX
0046abdd	8bd3	MOV EDX,EBX
0046abdf	e81cffffff	CALL 0x0046ab00
0046abe4	5b	POP EBX
0046abe5	c3	RET
