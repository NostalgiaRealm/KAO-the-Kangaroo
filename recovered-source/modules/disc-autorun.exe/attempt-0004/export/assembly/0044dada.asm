; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0044dada gap_routine_0044dada
0044dada	8bc0	MOV EAX,EAX
0044dadc	56	PUSH ESI
0044dadd	8bf0	MOV ESI,EAX
0044dadf	8b86fc010000	MOV EAX,dword ptr [ESI + 0x1fc]
0044dae5	8b08	MOV ECX,dword ptr [EAX]
0044dae7	ff5108	CALL dword ptr [ECX + 0x8]
0044daea	5e	POP ESI
0044daeb	c3	RET
