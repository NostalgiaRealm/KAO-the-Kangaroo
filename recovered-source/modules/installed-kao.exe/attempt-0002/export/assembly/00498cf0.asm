; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00498cf0 reviewed_ilt_target_00498cf0
00498cf0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00498cf4	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
00498cf8	d944240c	FLD float ptr [ESP + 0xc]
00498cfc	d808	FMUL float ptr [EAX]
00498cfe	d919	FSTP float ptr [ECX]
00498d00	d944240c	FLD float ptr [ESP + 0xc]
00498d04	d84804	FMUL float ptr [EAX + 0x4]
00498d07	d95904	FSTP float ptr [ECX + 0x4]
00498d0a	d944240c	FLD float ptr [ESP + 0xc]
00498d0e	d84808	FMUL float ptr [EAX + 0x8]
00498d11	d95908	FSTP float ptr [ECX + 0x8]
00498d14	d944240c	FLD float ptr [ESP + 0xc]
00498d18	d8480c	FMUL float ptr [EAX + 0xc]
00498d1b	d9590c	FSTP float ptr [ECX + 0xc]
00498d1e	c3	RET
