; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0049ece0 reviewed_ilt_target_0049ece0
0049ece0	d9442404	FLD float ptr [ESP + 0x4]
0049ece4	d84c2404	FMUL float ptr [ESP + 0x4]
0049ece8	d9442408	FLD float ptr [ESP + 0x8]
0049ecec	d84c2408	FMUL float ptr [ESP + 0x8]
0049ecf0	dec1	FADDP
0049ecf2	d944240c	FLD float ptr [ESP + 0xc]
0049ecf6	d84c240c	FMUL float ptr [ESP + 0xc]
0049ecfa	dec1	FADDP
0049ecfc	d9fa	FSQRT
0049ecfe	c3	RET
