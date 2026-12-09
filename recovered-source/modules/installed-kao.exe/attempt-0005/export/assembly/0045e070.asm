; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0045e070 reviewed_ilt_target_0045e070
0045e070	8b442414	MOV EAX,dword ptr [ESP + 0x14]
0045e074	25ffff0000	AND EAX,0xffff
0045e079	c1e803	SHR EAX,0x3
0045e07c	c1e002	SHL EAX,0x2
0045e07f	d9807c8c6200	FLD float ptr [EAX + 0x628c7c]
0045e085	d9807cac6200	FLD float ptr [EAX + 0x62ac7c]
0045e08b	d9c0	FLD ST0
0045e08d	d84c2408	FMUL float ptr [ESP + 0x8]
0045e091	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0045e095	d9c2	FLD ST2
0045e097	d84c2410	FMUL float ptr [ESP + 0x10]
0045e09b	dec1	FADDP
0045e09d	d828	FSUBR float ptr [EAX]
0045e09f	d918	FSTP float ptr [EAX]
0045e0a1	d944240c	FLD float ptr [ESP + 0xc]
0045e0a5	d84004	FADD float ptr [EAX + 0x4]
0045e0a8	d95804	FSTP float ptr [EAX + 0x4]
0045e0ab	d84c2410	FMUL float ptr [ESP + 0x10]
0045e0af	d9c9	FXCH
0045e0b1	d84c2408	FMUL float ptr [ESP + 0x8]
0045e0b5	dee9	FSUBP
0045e0b7	d86808	FSUBR float ptr [EAX + 0x8]
0045e0ba	d95808	FSTP float ptr [EAX + 0x8]
0045e0bd	c3	RET
