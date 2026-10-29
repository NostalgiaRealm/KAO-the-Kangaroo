; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b69a1 FUN_004b69a1
004b69a1	50	PUSH EAX
004b69a2	83ec2c	SUB ESP,0x2c
004b69a5	db7c240c	FSTP extended double ptr [ESP + 0xc]
004b69a9	db3c24	FSTP extended double ptr [ESP]
004b69ac	e8fff7ffff	CALL 0x004b61b0
004b69b1	83c42c	ADD ESP,0x2c
004b69b4	58	POP EAX
004b69b5	c3	RET
