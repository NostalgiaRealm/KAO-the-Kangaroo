; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 00414b8c reviewed_launcher_00414b8c
00414b8c	8b4010	MOV EAX,dword ptr [EAX + 0x10]
00414b8f	8b10	MOV EDX,dword ptr [EAX]
00414b91	ff5244	CALL dword ptr [EDX + 0x44]
00414b94	c3	RET
