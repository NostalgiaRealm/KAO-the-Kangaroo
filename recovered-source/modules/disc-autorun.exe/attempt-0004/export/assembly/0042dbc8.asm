; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0042dbc8 reviewed_launcher_0042dbc8
0042dbc8	53	PUSH EBX
0042dbc9	8bd8	MOV EBX,EAX
0042dbcb	807b4900	CMP byte ptr [EBX + 0x49],0x0
0042dbcf	7423	JZ 0x0042dbf4
0042dbd1	837a0400	CMP dword ptr [EDX + 0x4],0x0
0042dbd5	740c	JZ 0x0042dbe3
0042dbd7	8b5208	MOV EDX,dword ptr [EDX + 0x8]
0042dbda	8bc3	MOV EAX,EBX
0042dbdc	e8c7e7ffff	CALL 0x0042c3a8
0042dbe1	eb0d	JMP 0x0042dbf0
0042dbe3	8b4324	MOV EAX,dword ptr [EBX + 0x24]
0042dbe6	8b5058	MOV EDX,dword ptr [EAX + 0x58]
0042dbe9	8bc3	MOV EAX,EBX
0042dbeb	e8b8e7ffff	CALL 0x0042c3a8
0042dbf0	c6434901	MOV byte ptr [EBX + 0x49],0x1
0042dbf4	5b	POP EBX
0042dbf5	c3	RET
