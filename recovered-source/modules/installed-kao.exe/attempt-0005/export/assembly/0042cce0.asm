; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042cce0 FUN_0042cce0
0042cce0	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
0042cce4	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042cce8	d901	FLD float ptr [ECX]
0042ccea	d9c0	FLD ST0
0042ccec	d808	FMUL float ptr [EAX]
0042ccee	d918	FSTP float ptr [EAX]
0042ccf0	d9c0	FLD ST0
0042ccf2	d84810	FMUL float ptr [EAX + 0x10]
0042ccf5	d95810	FSTP float ptr [EAX + 0x10]
0042ccf8	d9c0	FLD ST0
0042ccfa	d84820	FMUL float ptr [EAX + 0x20]
0042ccfd	d95820	FSTP float ptr [EAX + 0x20]
0042cd00	d84830	FMUL float ptr [EAX + 0x30]
0042cd03	d95830	FSTP float ptr [EAX + 0x30]
0042cd06	d94104	FLD float ptr [ECX + 0x4]
0042cd09	d9c0	FLD ST0
0042cd0b	d84804	FMUL float ptr [EAX + 0x4]
0042cd0e	d95804	FSTP float ptr [EAX + 0x4]
0042cd11	d9c0	FLD ST0
0042cd13	d84814	FMUL float ptr [EAX + 0x14]
0042cd16	d95814	FSTP float ptr [EAX + 0x14]
0042cd19	d9c0	FLD ST0
0042cd1b	d84824	FMUL float ptr [EAX + 0x24]
0042cd1e	d95824	FSTP float ptr [EAX + 0x24]
0042cd21	d84834	FMUL float ptr [EAX + 0x34]
0042cd24	d95834	FSTP float ptr [EAX + 0x34]
0042cd27	d94108	FLD float ptr [ECX + 0x8]
0042cd2a	d9c0	FLD ST0
0042cd2c	d84808	FMUL float ptr [EAX + 0x8]
0042cd2f	d95808	FSTP float ptr [EAX + 0x8]
0042cd32	d9c0	FLD ST0
0042cd34	d84818	FMUL float ptr [EAX + 0x18]
0042cd37	d95818	FSTP float ptr [EAX + 0x18]
0042cd3a	d9c0	FLD ST0
0042cd3c	d84828	FMUL float ptr [EAX + 0x28]
0042cd3f	d95828	FSTP float ptr [EAX + 0x28]
0042cd42	d84838	FMUL float ptr [EAX + 0x38]
0042cd45	d95838	FSTP float ptr [EAX + 0x38]
0042cd48	c3	RET
