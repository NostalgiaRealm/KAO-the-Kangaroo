; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0045ace4 FUN_0045ace4
0045ace4	8b08	MOV ECX,dword ptr [EAX]
0045ace6	c7411435000000	MOV dword ptr [ECX + 0x14],0x35
0045aced	895118	MOV dword ptr [ECX + 0x18],EDX
0045acf0	8b10	MOV EDX,dword ptr [EAX]
0045acf2	ff12	CALL dword ptr [EDX]
0045acf4	c3	RET
