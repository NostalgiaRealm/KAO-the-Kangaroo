; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004beac8 FUN_004beac8
004beac8	8b542408	MOV EDX,dword ptr [ESP + 0x8]
004beacc	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004bead0	85d2	TEST EDX,EDX
004bead2	56	PUSH ESI
004bead3	8d4aff	LEA ECX,[EDX + -0x1]
004bead6	740d	JZ 0x004beae5
004bead8	803800	CMP byte ptr [EAX],0x0
004beadb	7408	JZ 0x004beae5
004beadd	40	INC EAX
004beade	8bf1	MOV ESI,ECX
004beae0	49	DEC ECX
004beae1	85f6	TEST ESI,ESI
004beae3	75f3	JNZ 0x004bead8
004beae5	803800	CMP byte ptr [EAX],0x0
004beae8	5e	POP ESI
004beae9	7505	JNZ 0x004beaf0
004beaeb	2b442404	SUB EAX,dword ptr [ESP + 0x4]
004beaef	c3	RET
004beaf0	8bc2	MOV EAX,EDX
004beaf2	c3	RET
