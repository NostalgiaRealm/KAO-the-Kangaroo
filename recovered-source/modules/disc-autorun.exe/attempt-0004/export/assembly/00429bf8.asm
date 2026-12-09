; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 00429bf8 reviewed_launcher_00429bf8
00429bf8	8b4038	MOV EAX,dword ptr [EAX + 0x38]
00429bfb	8b10	MOV EDX,dword ptr [EAX]
00429bfd	ff5248	CALL dword ptr [EDX + 0x48]
00429c00	c3	RET
