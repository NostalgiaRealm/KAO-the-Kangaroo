; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bfda6 ___add_12
004bfda6	56	PUSH ESI
004bfda7	8b742408	MOV ESI,dword ptr [ESP + 0x8]
004bfdab	57	PUSH EDI
004bfdac	8b7c2410	MOV EDI,dword ptr [ESP + 0x10]
004bfdb0	56	PUSH ESI
004bfdb1	ff37	PUSH dword ptr [EDI]
004bfdb3	ff36	PUSH dword ptr [ESI]
004bfdb5	e8cbffffff	CALL 0x004bfd85
004bfdba	83c40c	ADD ESP,0xc
004bfdbd	85c0	TEST EAX,EAX
004bfdbf	7417	JZ 0x004bfdd8
004bfdc1	8d4604	LEA EAX,[ESI + 0x4]
004bfdc4	50	PUSH EAX
004bfdc5	6a01	PUSH 0x1
004bfdc7	ff30	PUSH dword ptr [EAX]
004bfdc9	e8b7ffffff	CALL 0x004bfd85
004bfdce	83c40c	ADD ESP,0xc
004bfdd1	85c0	TEST EAX,EAX
004bfdd3	7403	JZ 0x004bfdd8
004bfdd5	ff4608	INC dword ptr [ESI + 0x8]
004bfdd8	8d4604	LEA EAX,[ESI + 0x4]
004bfddb	50	PUSH EAX
004bfddc	ff7704	PUSH dword ptr [EDI + 0x4]
004bfddf	ff30	PUSH dword ptr [EAX]
004bfde1	e89fffffff	CALL 0x004bfd85
004bfde6	83c40c	ADD ESP,0xc
004bfde9	85c0	TEST EAX,EAX
004bfdeb	7403	JZ 0x004bfdf0
004bfded	ff4608	INC dword ptr [ESI + 0x8]
004bfdf0	8d4608	LEA EAX,[ESI + 0x8]
004bfdf3	50	PUSH EAX
004bfdf4	ff7708	PUSH dword ptr [EDI + 0x8]
004bfdf7	ff30	PUSH dword ptr [EAX]
004bfdf9	e887ffffff	CALL 0x004bfd85
004bfdfe	83c40c	ADD ESP,0xc
004bfe01	5f	POP EDI
004bfe02	5e	POP ESI
004bfe03	c3	RET
