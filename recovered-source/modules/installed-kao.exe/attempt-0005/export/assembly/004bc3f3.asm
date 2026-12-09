; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc3f3 gap_routine_004bc3f3
004bc3f3	8b44240a	MOV EAX,dword ptr [ESP + 0xa]
004bc3f7	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
004bc3fb	c1e804	SHR EAX,0x4
004bc3fe	6625ff07	AND AX,0x7ff
004bc402	0fbfc0	MOVSX EAX,AX
004bc405	dd442404	FLD double ptr [ESP + 0x4]
004bc409	8d840802fcffff	LEA EAX,[EAX + ECX*0x1 + 0xfffffc02]
004bc410	50	PUSH EAX
004bc411	51	PUSH ECX
004bc412	51	PUSH ECX
004bc413	dd1c24	FSTP double ptr [ESP]
004bc416	e89bffffff	CALL 0x004bc3b6
004bc41b	83c40c	ADD ESP,0xc
004bc41e	c3	RET
