; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0042bcc4 FUN_0042bcc4
0042bcc4	8b4830	MOV ECX,dword ptr [EAX + 0x30]
0042bcc7	890a	MOV dword ptr [EDX],ECX
0042bcc9	8b4834	MOV ECX,dword ptr [EAX + 0x34]
0042bccc	894a04	MOV dword ptr [EDX + 0x4],ECX
0042bccf	8b4830	MOV ECX,dword ptr [EAX + 0x30]
0042bcd2	034838	ADD ECX,dword ptr [EAX + 0x38]
0042bcd5	894a08	MOV dword ptr [EDX + 0x8],ECX
0042bcd8	8b4834	MOV ECX,dword ptr [EAX + 0x34]
0042bcdb	03483c	ADD ECX,dword ptr [EAX + 0x3c]
0042bcde	894a0c	MOV dword ptr [EDX + 0xc],ECX
0042bce1	c3	RET
