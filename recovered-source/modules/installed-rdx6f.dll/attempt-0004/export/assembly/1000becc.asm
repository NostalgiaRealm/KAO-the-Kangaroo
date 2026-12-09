; module=installed-rdx6f.dll sha256=7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
; 1000becc FUN_1000becc
1000becc	ff0520ed0d10	INC dword ptr [0x100ded20]
1000bed2	6800100000	PUSH 0x1000
1000bed7	e8cab3ffff	CALL 0x100072a6
1000bedc	59	POP ECX
1000bedd	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
1000bee1	85c0	TEST EAX,EAX
1000bee3	894108	MOV dword ptr [ECX + 0x8],EAX
1000bee6	740d	JZ 0x1000bef5
1000bee8	83490c08	OR dword ptr [ECX + 0xc],0x8
1000beec	c7411800100000	MOV dword ptr [ECX + 0x18],0x1000
1000bef3	eb11	JMP 0x1000bf06
1000bef5	83490c04	OR dword ptr [ECX + 0xc],0x4
1000bef9	8d4114	LEA EAX,[ECX + 0x14]
1000befc	894108	MOV dword ptr [ECX + 0x8],EAX
1000beff	c7411802000000	MOV dword ptr [ECX + 0x18],0x2
1000bf06	8b4108	MOV EAX,dword ptr [ECX + 0x8]
1000bf09	83610400	AND dword ptr [ECX + 0x4],0x0
1000bf0d	8901	MOV dword ptr [ECX],EAX
1000bf0f	c3	RET
