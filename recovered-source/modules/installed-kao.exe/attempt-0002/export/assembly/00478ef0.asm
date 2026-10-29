; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00478ef0 FUN_00478ef0
00478ef0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
00478ef4	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
00478ef8	d944240c	FLD float ptr [ESP + 0xc]
00478efc	d808	FMUL float ptr [EAX]
00478efe	d919	FSTP float ptr [ECX]
00478f00	d944240c	FLD float ptr [ESP + 0xc]
00478f04	d84804	FMUL float ptr [EAX + 0x4]
00478f07	d95904	FSTP float ptr [ECX + 0x4]
00478f0a	d944240c	FLD float ptr [ESP + 0xc]
00478f0e	d84808	FMUL float ptr [EAX + 0x8]
00478f11	d95908	FSTP float ptr [ECX + 0x8]
00478f14	c3	RET
