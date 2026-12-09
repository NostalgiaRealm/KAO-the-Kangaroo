; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0042d304 FUN_0042d304
0042d304	8b0a	MOV ECX,dword ptr [EDX]
0042d306	894830	MOV dword ptr [EAX + 0x30],ECX
0042d309	8b4a04	MOV ECX,dword ptr [EDX + 0x4]
0042d30c	894834	MOV dword ptr [EAX + 0x34],ECX
0042d30f	8b4a08	MOV ECX,dword ptr [EDX + 0x8]
0042d312	2b0a	SUB ECX,dword ptr [EDX]
0042d314	894838	MOV dword ptr [EAX + 0x38],ECX
0042d317	8b4a0c	MOV ECX,dword ptr [EDX + 0xc]
0042d31a	2b4a04	SUB ECX,dword ptr [EDX + 0x4]
0042d31d	89483c	MOV dword ptr [EAX + 0x3c],ECX
0042d320	e8dbe6ffff	CALL 0x0042ba00
0042d325	c3	RET
