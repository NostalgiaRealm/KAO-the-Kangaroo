; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042ce50 FUN_0042ce50
0042ce50	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042ce54	d9442408	FLD float ptr [ESP + 0x8]
0042ce58	d84804	FMUL float ptr [EAX + 0x4]
0042ce5b	d95804	FSTP float ptr [EAX + 0x4]
0042ce5e	d9442408	FLD float ptr [ESP + 0x8]
0042ce62	d84814	FMUL float ptr [EAX + 0x14]
0042ce65	d95814	FSTP float ptr [EAX + 0x14]
0042ce68	d9442408	FLD float ptr [ESP + 0x8]
0042ce6c	d84824	FMUL float ptr [EAX + 0x24]
0042ce6f	d95824	FSTP float ptr [EAX + 0x24]
0042ce72	d9442408	FLD float ptr [ESP + 0x8]
0042ce76	d84834	FMUL float ptr [EAX + 0x34]
0042ce79	d95834	FSTP float ptr [EAX + 0x34]
0042ce7c	c3	RET
