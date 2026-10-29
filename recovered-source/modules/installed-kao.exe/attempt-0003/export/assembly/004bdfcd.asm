; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bdfcd FUN_004bdfcd
004bdfcd	ff05747c6400	INC dword ptr [0x00647c74]
004bdfd3	6800100000	PUSH 0x1000
004bdfd8	e85c69ffff	CALL 0x004b4939
004bdfdd	59	POP ECX
004bdfde	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
004bdfe2	85c0	TEST EAX,EAX
004bdfe4	894108	MOV dword ptr [ECX + 0x8],EAX
004bdfe7	740d	JZ 0x004bdff6
004bdfe9	83490c08	OR dword ptr [ECX + 0xc],0x8
004bdfed	c7411800100000	MOV dword ptr [ECX + 0x18],0x1000
004bdff4	eb11	JMP 0x004be007
004bdff6	83490c04	OR dword ptr [ECX + 0xc],0x4
004bdffa	8d4114	LEA EAX,[ECX + 0x14]
004bdffd	894108	MOV dword ptr [ECX + 0x8],EAX
004be000	c7411802000000	MOV dword ptr [ECX + 0x18],0x2
004be007	8b4108	MOV EAX,dword ptr [ECX + 0x8]
004be00a	83610400	AND dword ptr [ECX + 0x4],0x0
004be00e	8901	MOV dword ptr [ECX],EAX
004be010	c3	RET
