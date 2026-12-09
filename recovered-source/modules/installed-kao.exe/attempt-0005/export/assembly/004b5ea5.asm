; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5ea5 gap_routine_004b5ea5
004b5ea5	83ec08	SUB ESP,0x8
004b5ea8	dd1424	FST double ptr [ESP]
004b5eab	8b442404	MOV EAX,dword ptr [ESP + 0x4]
004b5eaf	83c408	ADD ESP,0x8
004b5eb2	250000f07f	AND EAX,0x7ff00000
004b5eb7	eb14	JMP 0x004b5ecd
