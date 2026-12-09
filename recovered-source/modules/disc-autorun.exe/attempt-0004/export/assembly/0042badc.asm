; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0042badc FUN_0042badc
0042badc	53	PUSH EBX
0042badd	56	PUSH ESI
0042bade	8bd8	MOV EBX,EAX
0042bae0	8b4338	MOV EAX,dword ptr [EBX + 0x38]
0042bae3	50	PUSH EAX
0042bae4	8b433c	MOV EAX,dword ptr [EBX + 0x3c]
0042bae7	50	PUSH EAX
0042bae8	8b4b34	MOV ECX,dword ptr [EBX + 0x34]
0042baeb	8bc3	MOV EAX,EBX
0042baed	8b30	MOV ESI,dword ptr [EAX]
0042baef	ff567c	CALL dword ptr [ESI + 0x7c]
0042baf2	808b8800000001	OR byte ptr [EBX + 0x88],0x1
0042baf9	5e	POP ESI
0042bafa	5b	POP EBX
0042bafb	c3	RET
