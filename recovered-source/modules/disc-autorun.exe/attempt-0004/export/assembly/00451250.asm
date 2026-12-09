; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 00451250 reviewed_launcher_00451250
00451250	8b5208	MOV EDX,dword ptr [EDX + 0x8]
00451253	8b4838	MOV ECX,dword ptr [EAX + 0x38]
00451256	894a0c	MOV dword ptr [EDX + 0xc],ECX
00451259	8b403c	MOV EAX,dword ptr [EAX + 0x3c]
0045125c	894210	MOV dword ptr [EDX + 0x10],EAX
0045125f	c3	RET
