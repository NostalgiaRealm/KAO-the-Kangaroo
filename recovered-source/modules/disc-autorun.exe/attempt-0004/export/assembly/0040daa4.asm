; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0040daa4 FUN_0040daa4
0040daa4	55	PUSH EBP
0040daa5	8bec	MOV EBP,ESP
0040daa7	807a0bfe	CMP byte ptr [EDX + 0xb],0xfe
0040daab	8b4a08	MOV ECX,dword ptr [EDX + 0x8]
0040daae	7718	JA 0x0040dac8
0040dab0	8b5210	MOV EDX,dword ptr [EDX + 0x10]
0040dab3	ff750c	PUSH dword ptr [EBP + 0xc]
0040dab6	ff7508	PUSH dword ptr [EBP + 0x8]
0040dab9	7209	JC 0x0040dac4
0040dabb	0fbfc9	MOVSX ECX,CX
0040dabe	0308	ADD ECX,dword ptr [EAX]
0040dac0	ff11	CALL dword ptr [ECX]
0040dac2	eb17	JMP 0x0040dadb
0040dac4	ffd1	CALL ECX
0040dac6	eb13	JMP 0x0040dadb
0040dac8	81e1ffffff00	AND ECX,0xffffff
0040dace	01c8	ADD EAX,ECX
0040dad0	8b5508	MOV EDX,dword ptr [EBP + 0x8]
0040dad3	8b4d0c	MOV ECX,dword ptr [EBP + 0xc]
0040dad6	8910	MOV dword ptr [EAX],EDX
0040dad8	894804	MOV dword ptr [EAX + 0x4],ECX
0040dadb	5d	POP EBP
0040dadc	c20800	RET 0x8
