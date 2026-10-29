; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042ce10 FUN_0042ce10
0042ce10	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042ce14	d9442408	FLD float ptr [ESP + 0x8]
0042ce18	d808	FMUL float ptr [EAX]
0042ce1a	d918	FSTP float ptr [EAX]
0042ce1c	d9442408	FLD float ptr [ESP + 0x8]
0042ce20	d84810	FMUL float ptr [EAX + 0x10]
0042ce23	d95810	FSTP float ptr [EAX + 0x10]
0042ce26	d9442408	FLD float ptr [ESP + 0x8]
0042ce2a	d84820	FMUL float ptr [EAX + 0x20]
0042ce2d	d95820	FSTP float ptr [EAX + 0x20]
0042ce30	d9442408	FLD float ptr [ESP + 0x8]
0042ce34	d84830	FMUL float ptr [EAX + 0x30]
0042ce37	d95830	FSTP float ptr [EAX + 0x30]
0042ce3a	c3	RET
