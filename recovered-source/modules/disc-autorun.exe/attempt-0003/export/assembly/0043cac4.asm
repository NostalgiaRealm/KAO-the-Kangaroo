; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0043cac4 reviewed_launcher_0043cac4
0043cac4	8b5038	MOV EDX,dword ptr [EAX + 0x38]
0043cac7	85d2	TEST EDX,EDX
0043cac9	7407	JZ 0x0043cad2
0043cacb	8bc2	MOV EAX,EDX
0043cacd	8b10	MOV EDX,dword ptr [EAX]
0043cacf	ff521c	CALL dword ptr [EDX + 0x1c]
0043cad2	c3	RET
