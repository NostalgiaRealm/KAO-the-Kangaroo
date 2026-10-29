; module=installed-rdx6f.dll sha256=7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
; 100071dc __ftol
100071dc	55	PUSH EBP
100071dd	8bec	MOV EBP,ESP
100071df	83c4f4	ADD ESP,-0xc
100071e2	9bd97dfe	FSTCW word ptr [EBP + -0x2]
100071e6	9b	WAIT
100071e7	668b45fe	MOV AX,word ptr [EBP + -0x2]
100071eb	80cc0c	OR AH,0xc
100071ee	668945fc	MOV word ptr [EBP + -0x4],AX
100071f2	d96dfc	FLDCW word ptr [EBP + -0x4]
100071f5	df7df4	FISTP qword ptr [EBP + -0xc]
100071f8	d96dfe	FLDCW word ptr [EBP + -0x2]
100071fb	8b45f4	MOV EAX,dword ptr [EBP + -0xc]
100071fe	8b55f8	MOV EDX,dword ptr [EBP + -0x8]
10007201	c9	LEAVE
10007202	c3	RET
