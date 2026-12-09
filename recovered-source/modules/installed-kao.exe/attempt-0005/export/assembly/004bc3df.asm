; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc3df gap_routine_004bc3df
004bc3df	8b44240a	MOV EAX,dword ptr [ESP + 0xa]
004bc3e3	c1e804	SHR EAX,0x4
004bc3e6	6625ff07	AND AX,0x7ff
004bc3ea	2dfe030000	SUB EAX,0x3fe
004bc3ef	0fbfc0	MOVSX EAX,AX
004bc3f2	c3	RET
