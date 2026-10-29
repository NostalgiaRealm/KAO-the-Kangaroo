; module=derived-kaodll32-live sha256=92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
; 1000ecb0 __controlfp
1000ecb0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
1000ecb4	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
1000ecb8	25fffff7ff	AND EAX,0xfff7ffff
1000ecbd	50	PUSH EAX
1000ecbe	51	PUSH ECX
1000ecbf	e8acffffff	CALL 0x1000ec70
1000ecc4	83c408	ADD ESP,0x8
1000ecc7	c3	RET
