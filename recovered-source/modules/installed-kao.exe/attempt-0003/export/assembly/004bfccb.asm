; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bfccb FUN_004bfccb
004bfccb	0fb6442404	MOVZX EAX,byte ptr [ESP + 0x4]
004bfcd0	8a4c240c	MOV CL,byte ptr [ESP + 0xc]
004bfcd4	8488e17f6400	TEST byte ptr [EAX + 0x647fe1],CL
004bfcda	751c	JNZ 0x004bfcf8
004bfcdc	837c240800	CMP dword ptr [ESP + 0x8],0x0
004bfce1	740e	JZ 0x004bfcf1
004bfce3	0fb70445fa084e00	MOVZX EAX,word ptr [EAX*0x2 + 0x4e08fa]
004bfceb	23442408	AND EAX,dword ptr [ESP + 0x8]
004bfcef	eb02	JMP 0x004bfcf3
004bfcf1	33c0	XOR EAX,EAX
004bfcf3	85c0	TEST EAX,EAX
004bfcf5	7501	JNZ 0x004bfcf8
004bfcf7	c3	RET
004bfcf8	6a01	PUSH 0x1
004bfcfa	58	POP EAX
004bfcfb	c3	RET
