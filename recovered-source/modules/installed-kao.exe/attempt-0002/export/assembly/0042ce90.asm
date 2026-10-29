; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042ce90 FUN_0042ce90
0042ce90	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042ce94	d9442408	FLD float ptr [ESP + 0x8]
0042ce98	d84808	FMUL float ptr [EAX + 0x8]
0042ce9b	d95808	FSTP float ptr [EAX + 0x8]
0042ce9e	d9442408	FLD float ptr [ESP + 0x8]
0042cea2	d84818	FMUL float ptr [EAX + 0x18]
0042cea5	d95818	FSTP float ptr [EAX + 0x18]
0042cea8	d9442408	FLD float ptr [ESP + 0x8]
0042ceac	d84828	FMUL float ptr [EAX + 0x28]
0042ceaf	d95828	FSTP float ptr [EAX + 0x28]
0042ceb2	d9442408	FLD float ptr [ESP + 0x8]
0042ceb6	d84838	FMUL float ptr [EAX + 0x38]
0042ceb9	d95838	FSTP float ptr [EAX + 0x38]
0042cebc	c3	RET
