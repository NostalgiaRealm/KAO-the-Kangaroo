; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0040eea0 reviewed_ilt_target_0040eea0
0040eea0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0040eea4	83b874010000ff	CMP dword ptr [EAX + 0x174],-0x1
0040eeab	740a	JZ 0x0040eeb7
0040eead	8b4004	MOV EAX,dword ptr [EAX + 0x4]
0040eeb0	50	PUSH EAX
0040eeb1	e8a840ffff	CALL 0x00402f5e
0040eeb6	59	POP ECX
0040eeb7	c3	RET
