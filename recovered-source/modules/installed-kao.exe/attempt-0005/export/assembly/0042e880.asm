; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042e880 reviewed_ilt_target_0042e880
0042e880	57	PUSH EDI
0042e881	8b7c2414	MOV EDI,dword ptr [ESP + 0x14]
0042e885	85ff	TEST EDI,EDI
0042e887	7e7b	JLE 0x0042e904
0042e889	8b542408	MOV EDX,dword ptr [ESP + 0x8]
0042e88d	8b442410	MOV EAX,dword ptr [ESP + 0x10]
0042e891	53	PUSH EBX
0042e892	8b5c2410	MOV EBX,dword ptr [ESP + 0x10]
0042e896	56	PUSH ESI
0042e897	8bf2	MOV ESI,EDX
0042e899	8d4b04	LEA ECX,[EBX + 0x4]
0042e89c	2bf3	SUB ESI,EBX
0042e89e	d94004	FLD float ptr [EAX + 0x4]
0042e8a1	d849fc	FMUL float ptr [ECX + -0x4]
0042e8a4	d901	FLD float ptr [ECX]
0042e8a6	d84814	FMUL float ptr [EAX + 0x14]
0042e8a9	83c10c	ADD ECX,0xc
0042e8ac	83c20c	ADD EDX,0xc
0042e8af	4f	DEC EDI
0042e8b0	dec1	FADDP
0042e8b2	d941f8	FLD float ptr [ECX + -0x8]
0042e8b5	d84824	FMUL float ptr [EAX + 0x24]
0042e8b8	dec1	FADDP
0042e8ba	d84034	FADD float ptr [EAX + 0x34]
0042e8bd	d94008	FLD float ptr [EAX + 0x8]
0042e8c0	d849f0	FMUL float ptr [ECX + -0x10]
0042e8c3	d941f8	FLD float ptr [ECX + -0x8]
0042e8c6	d84828	FMUL float ptr [EAX + 0x28]
0042e8c9	dec1	FADDP
0042e8cb	d94018	FLD float ptr [EAX + 0x18]
0042e8ce	d849f4	FMUL float ptr [ECX + -0xc]
0042e8d1	dec1	FADDP
0042e8d3	d84038	FADD float ptr [EAX + 0x38]
0042e8d6	d95c241c	FSTP float ptr [ESP + 0x1c]
0042e8da	d941f8	FLD float ptr [ECX + -0x8]
0042e8dd	d84820	FMUL float ptr [EAX + 0x20]
0042e8e0	d941f4	FLD float ptr [ECX + -0xc]
0042e8e3	d84810	FMUL float ptr [EAX + 0x10]
0042e8e6	8b5c241c	MOV EBX,dword ptr [ESP + 0x1c]
0042e8ea	dec1	FADDP
0042e8ec	d941f0	FLD float ptr [ECX + -0x10]
0042e8ef	d808	FMUL float ptr [EAX]
0042e8f1	dec1	FADDP
0042e8f3	d84030	FADD float ptr [EAX + 0x30]
0042e8f6	895afc	MOV dword ptr [EDX + -0x4],EBX
0042e8f9	d95af4	FSTP float ptr [EDX + -0xc]
0042e8fc	d95c0ef4	FSTP float ptr [ESI + ECX*0x1 + -0xc]
0042e900	759c	JNZ 0x0042e89e
0042e902	5e	POP ESI
0042e903	5b	POP EBX
0042e904	5f	POP EDI
0042e905	c3	RET
