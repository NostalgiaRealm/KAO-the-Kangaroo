; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0040eed0 reviewed_ilt_target_0040eed0
0040eed0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0040eed4	83b874010000ff	CMP dword ptr [EAX + 0x174],-0x1
0040eedb	740a	JZ 0x0040eee7
0040eedd	8b4004	MOV EAX,dword ptr [EAX + 0x4]
0040eee0	50	PUSH EAX
0040eee1	e84028ffff	CALL 0x00401726
0040eee6	59	POP ECX
0040eee7	c3	RET
