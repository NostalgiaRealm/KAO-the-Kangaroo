; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00498a30 FUN_00498a30
00498a30	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00498a34	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
00498a38	8b542404	MOV EDX,dword ptr [ESP + 0x4]
00498a3c	d9400c	FLD float ptr [EAX + 0xc]
00498a3f	d809	FMUL float ptr [ECX]
00498a41	d94108	FLD float ptr [ECX + 0x8]
00498a44	d84804	FMUL float ptr [EAX + 0x4]
00498a47	dec1	FADDP
00498a49	d9410c	FLD float ptr [ECX + 0xc]
00498a4c	d808	FMUL float ptr [EAX]
00498a4e	dec1	FADDP
00498a50	d94104	FLD float ptr [ECX + 0x4]
00498a53	d84808	FMUL float ptr [EAX + 0x8]
00498a56	dee9	FSUBP
00498a58	d91a	FSTP float ptr [EDX]
00498a5a	d9410c	FLD float ptr [ECX + 0xc]
00498a5d	d84804	FMUL float ptr [EAX + 0x4]
00498a60	d9400c	FLD float ptr [EAX + 0xc]
00498a63	d84904	FMUL float ptr [ECX + 0x4]
00498a66	dec1	FADDP
00498a68	d94008	FLD float ptr [EAX + 0x8]
00498a6b	d809	FMUL float ptr [ECX]
00498a6d	dec1	FADDP
00498a6f	d94108	FLD float ptr [ECX + 0x8]
00498a72	d808	FMUL float ptr [EAX]
00498a74	dee9	FSUBP
00498a76	d95a04	FSTP float ptr [EDX + 0x4]
00498a79	d9410c	FLD float ptr [ECX + 0xc]
00498a7c	d84808	FMUL float ptr [EAX + 0x8]
00498a7f	d9400c	FLD float ptr [EAX + 0xc]
00498a82	d84908	FMUL float ptr [ECX + 0x8]
00498a85	dec1	FADDP
00498a87	d94104	FLD float ptr [ECX + 0x4]
00498a8a	d808	FMUL float ptr [EAX]
00498a8c	dec1	FADDP
00498a8e	d901	FLD float ptr [ECX]
00498a90	d84804	FMUL float ptr [EAX + 0x4]
00498a93	dee9	FSUBP
00498a95	d95a08	FSTP float ptr [EDX + 0x8]
00498a98	d9410c	FLD float ptr [ECX + 0xc]
00498a9b	d8480c	FMUL float ptr [EAX + 0xc]
00498a9e	d900	FLD float ptr [EAX]
00498aa0	d809	FMUL float ptr [ECX]
00498aa2	dee9	FSUBP
00498aa4	d94104	FLD float ptr [ECX + 0x4]
00498aa7	d84804	FMUL float ptr [EAX + 0x4]
00498aaa	dee9	FSUBP
00498aac	d94008	FLD float ptr [EAX + 0x8]
00498aaf	d84908	FMUL float ptr [ECX + 0x8]
00498ab2	dee9	FSUBP
00498ab4	d95a0c	FSTP float ptr [EDX + 0xc]
00498ab7	c3	RET
