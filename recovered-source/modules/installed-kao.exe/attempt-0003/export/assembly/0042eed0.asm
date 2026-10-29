; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042eed0 reviewed_ilt_target_0042eed0
0042eed0	8b442404	MOV EAX,dword ptr [ESP + 0x4]
0042eed4	8b4c240c	MOV ECX,dword ptr [ESP + 0xc]
0042eed8	8b542408	MOV EDX,dword ptr [ESP + 0x8]
0042eedc	50	PUSH EAX
0042eedd	51	PUSH ECX
0042eede	52	PUSH EDX
0042eedf	68c0054d00	PUSH 0x4d05c0
0042eee4	e8fb32fdff	CALL 0x004021e4
0042eee9	83c410	ADD ESP,0x10
0042eeec	c3	RET
