; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042e7f0 FUN_0042e7f0
0042e7f0	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
0042e7f4	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
0042e7f8	d94024	FLD float ptr [EAX + 0x24]
0042e7fb	d84908	FMUL float ptr [ECX + 0x8]
0042e7fe	d94014	FLD float ptr [EAX + 0x14]
0042e801	d84904	FMUL float ptr [ECX + 0x4]
0042e804	dec1	FADDP
0042e806	d94004	FLD float ptr [EAX + 0x4]
0042e809	d809	FMUL float ptr [ECX]
0042e80b	dec1	FADDP
0042e80d	d84034	FADD float ptr [EAX + 0x34]
0042e810	d94028	FLD float ptr [EAX + 0x28]
0042e813	d84908	FMUL float ptr [ECX + 0x8]
0042e816	d94018	FLD float ptr [EAX + 0x18]
0042e819	d84904	FMUL float ptr [ECX + 0x4]
0042e81c	dec1	FADDP
0042e81e	d94008	FLD float ptr [EAX + 0x8]
0042e821	d809	FMUL float ptr [ECX]
0042e823	dec1	FADDP
0042e825	d84038	FADD float ptr [EAX + 0x38]
0042e828	d95c2408	FSTP float ptr [ESP + 0x8]
0042e82c	d94020	FLD float ptr [EAX + 0x20]
0042e82f	d84908	FMUL float ptr [ECX + 0x8]
0042e832	d94010	FLD float ptr [EAX + 0x10]
0042e835	d84904	FMUL float ptr [ECX + 0x4]
0042e838	dec1	FADDP
0042e83a	d901	FLD float ptr [ECX]
0042e83c	d808	FMUL float ptr [EAX]
0042e83e	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
0042e842	dec1	FADDP
0042e844	d84030	FADD float ptr [EAX + 0x30]
0042e847	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042e84b	d918	FSTP float ptr [EAX]
0042e84d	894808	MOV dword ptr [EAX + 0x8],ECX
0042e850	d95804	FSTP float ptr [EAX + 0x4]
0042e853	c3	RET
