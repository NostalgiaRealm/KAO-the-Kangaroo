; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 00417ad0 FUN_00417ad0
00417ad0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
00417ad4	8b4c2410	MOV ECX,dword ptr [ESP + 0x10]
00417ad8	d900	FLD float ptr [EAX]
00417ada	d901	FLD float ptr [ECX]
00417adc	dc4c2408	FMUL double ptr [ESP + 0x8]
00417ae0	dee9	FSUBP
00417ae2	d918	FSTP float ptr [EAX]
00417ae4	d94004	FLD float ptr [EAX + 0x4]
00417ae7	d94104	FLD float ptr [ECX + 0x4]
00417aea	dc4c2408	FMUL double ptr [ESP + 0x8]
00417aee	dee9	FSUBP
00417af0	d95804	FSTP float ptr [EAX + 0x4]
00417af3	d94008	FLD float ptr [EAX + 0x8]
00417af6	d94108	FLD float ptr [ECX + 0x8]
00417af9	dc4c2408	FMUL double ptr [ESP + 0x8]
00417afd	dee9	FSUBP
00417aff	d95808	FSTP float ptr [EAX + 0x8]
00417b02	c3	RET
