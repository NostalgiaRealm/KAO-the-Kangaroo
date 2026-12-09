; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b8da0 seh_scope_filter_004b8da0
004b8da0	33c0	XOR EAX,EAX
004b8da2	38450c	CMP byte ptr [EBP + 0xc],AL
004b8da5	0f95c0	SETNZ AL
004b8da8	c3	RET
