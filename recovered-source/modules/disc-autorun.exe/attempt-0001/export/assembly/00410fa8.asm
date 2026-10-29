; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 00410fa8 FUN_00410fa8
00410fa8	53	PUSH EBX
00410fa9	8b580c	MOV EBX,dword ptr [EAX + 0xc]
00410fac	8d14d3	LEA EDX,[EBX + EDX*0x8]
00410faf	8b400c	MOV EAX,dword ptr [EAX + 0xc]
00410fb2	8d04c8	LEA EAX,[EAX + ECX*0x8]
00410fb5	8b0a	MOV ECX,dword ptr [EDX]
00410fb7	8b18	MOV EBX,dword ptr [EAX]
00410fb9	891a	MOV dword ptr [EDX],EBX
00410fbb	8908	MOV dword ptr [EAX],ECX
00410fbd	8b4a04	MOV ECX,dword ptr [EDX + 0x4]
00410fc0	8b5804	MOV EBX,dword ptr [EAX + 0x4]
00410fc3	895a04	MOV dword ptr [EDX + 0x4],EBX
00410fc6	894804	MOV dword ptr [EAX + 0x4],ECX
00410fc9	5b	POP EBX
00410fca	c3	RET
