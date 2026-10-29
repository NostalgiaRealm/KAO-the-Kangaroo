; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004074c0 reviewed_ilt_target_004074c0
004074c0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004074c4	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
004074c8	d94008	FLD float ptr [EAX + 0x8]
004074cb	d84908	FMUL float ptr [ECX + 0x8]
004074ce	d94004	FLD float ptr [EAX + 0x4]
004074d1	d84904	FMUL float ptr [ECX + 0x4]
004074d4	dec1	FADDP
004074d6	d900	FLD float ptr [EAX]
004074d8	d809	FMUL float ptr [ECX]
004074da	dec1	FADDP
004074dc	c3	RET
