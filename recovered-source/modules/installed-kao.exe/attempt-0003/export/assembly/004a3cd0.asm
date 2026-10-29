; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004a3cd0 FUN_004a3cd0
004a3cd0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004a3cd4	8b0d10a56100	MOV ECX,dword ptr [0x0061a510]
004a3cda	8b542408	MOV EDX,dword ptr [ESP + 0x8]
004a3cde	8908	MOV dword ptr [EAX],ECX
004a3ce0	d90514a56100	FLD float ptr [0x0061a514]
004a3ce6	d91a	FSTP float ptr [EDX]
004a3ce8	c3	RET
