; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0043dba8 reviewed_launcher_0043dba8
0043dba8	55	PUSH EBP
0043dba9	8bec	MOV EBP,ESP
0043dbab	53	PUSH EBX
0043dbac	ff750c	PUSH dword ptr [EBP + 0xc]
0043dbaf	ff7508	PUSH dword ptr [EBP + 0x8]
0043dbb2	8b4028	MOV EAX,dword ptr [EAX + 0x28]
0043dbb5	66bbfdff	MOV BX,0xfffd
0043dbb9	e86254fcff	CALL 0x00403020
0043dbbe	5b	POP EBX
0043dbbf	5d	POP EBP
0043dbc0	c20800	RET 0x8
