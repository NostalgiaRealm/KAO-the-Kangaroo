; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5f9e __cintrindisp1
004b5f9e	55	PUSH EBP
004b5f9f	8bec	MOV EBP,ESP
004b5fa1	81c460fdffff	ADD ESP,0xfffffd60
004b5fa7	53	PUSH EBX
004b5fa8	9bd9bd5cffffff	FSTCW word ptr [EBP + 0xffffff5c]
004b5faf	833de8334e0000	CMP dword ptr [0x004e33e8],0x0
004b5fb6	7414	JZ 0x004b5fcc
004b5fb8	e8e3fbffff	CALL 0x004b5ba0
004b5fbd	c605587c640001	MOV byte ptr [0x00647c58],0x1
004b5fc4	e84c000000	CALL 0x004b6015
004b5fc9	5b	POP EBX
004b5fca	c9	LEAVE
004b5fcb	c3	RET
004b5fcc	dd957affffff	FST double ptr [EBP + 0xffffff7a]
004b5fd2	ebe4	JMP 0x004b5fb8
