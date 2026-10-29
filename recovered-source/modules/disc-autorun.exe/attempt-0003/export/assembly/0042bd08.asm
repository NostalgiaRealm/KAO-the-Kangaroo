; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0042bd08 reviewed_launcher_0042bd08
0042bd08	33c9	XOR ECX,ECX
0042bd0a	890a	MOV dword ptr [EDX],ECX
0042bd0c	33c9	XOR ECX,ECX
0042bd0e	894a04	MOV dword ptr [EDX + 0x4],ECX
0042bd11	8b4838	MOV ECX,dword ptr [EAX + 0x38]
0042bd14	894a08	MOV dword ptr [EDX + 0x8],ECX
0042bd17	8b403c	MOV EAX,dword ptr [EAX + 0x3c]
0042bd1a	89420c	MOV dword ptr [EDX + 0xc],EAX
0042bd1d	c3	RET
