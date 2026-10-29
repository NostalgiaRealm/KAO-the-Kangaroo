; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc57b FUN_004bc57b
004bc57b	55	PUSH EBP
004bc57c	8bec	MOV EBP,ESP
004bc57e	51	PUSH ECX
004bc57f	9bd97dfc	FSTCW word ptr [EBP + -0x4]
004bc583	8b450c	MOV EAX,dword ptr [EBP + 0xc]
004bc586	8bc8	MOV ECX,EAX
004bc588	234508	AND EAX,dword ptr [EBP + 0x8]
004bc58b	f7d1	NOT ECX
004bc58d	234dfc	AND ECX,dword ptr [EBP + -0x4]
004bc590	0bc8	OR ECX,EAX
004bc592	894d0c	MOV dword ptr [EBP + 0xc],ECX
004bc595	d96d0c	FLDCW word ptr [EBP + 0xc]
004bc598	0fbf45fc	MOVSX EAX,word ptr [EBP + -0x4]
004bc59c	c9	LEAVE
004bc59d	c3	RET
