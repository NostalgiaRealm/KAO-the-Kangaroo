; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004abea0 FUN_004abea0
004abea0	8b4c2408	MOV ECX,dword ptr [ESP + 0x8]
004abea4	8b54240c	MOV EDX,dword ptr [ESP + 0xc]
004abea8	d901	FLD float ptr [ECX]
004abeaa	d81a	FCOMP float ptr [EDX]
004abeac	dfe0	FNSTSW AX
004abeae	f6c441	TEST AH,0x41
004abeb1	7504	JNZ 0x004abeb7
004abeb3	d901	FLD float ptr [ECX]
004abeb5	eb02	JMP 0x004abeb9
004abeb7	d902	FLD float ptr [EDX]
004abeb9	56	PUSH ESI
004abeba	8b742408	MOV ESI,dword ptr [ESP + 0x8]
004abebe	d91e	FSTP float ptr [ESI]
004abec0	d94104	FLD float ptr [ECX + 0x4]
004abec3	d85a04	FCOMP float ptr [EDX + 0x4]
004abec6	dfe0	FNSTSW AX
004abec8	f6c441	TEST AH,0x41
004abecb	7505	JNZ 0x004abed2
004abecd	d94104	FLD float ptr [ECX + 0x4]
004abed0	eb03	JMP 0x004abed5
004abed2	d94204	FLD float ptr [EDX + 0x4]
004abed5	d95e04	FSTP float ptr [ESI + 0x4]
004abed8	d94108	FLD float ptr [ECX + 0x8]
004abedb	d85a08	FCOMP float ptr [EDX + 0x8]
004abede	dfe0	FNSTSW AX
004abee0	f6c441	TEST AH,0x41
004abee3	7508	JNZ 0x004abeed
004abee5	8b4108	MOV EAX,dword ptr [ECX + 0x8]
004abee8	894608	MOV dword ptr [ESI + 0x8],EAX
004abeeb	5e	POP ESI
004abeec	c3	RET
004abeed	8b4a08	MOV ECX,dword ptr [EDX + 0x8]
004abef0	894e08	MOV dword ptr [ESI + 0x8],ECX
004abef3	5e	POP ESI
004abef4	c3	RET
