; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 004587a0 reviewed_launcher_004587a0
004587a0	8b5058	MOV EDX,dword ptr [EAX + 0x58]
004587a3	8b8020020000	MOV EAX,dword ptr [EAX + 0x220]
004587a9	8b08	MOV ECX,dword ptr [EAX]
004587ab	ff5108	CALL dword ptr [ECX + 0x8]
004587ae	c3	RET
