; module=installed-kaodll32.dll sha256=cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
; 1000ecb0 __controlfp
1000ecb0	8b442408	MOV EAX,dword ptr [ESP + 0x8]
1000ecb4	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
1000ecb8	25fffff7ff	AND EAX,0xfff7ffff
1000ecbd	50	PUSH EAX
1000ecbe	51	PUSH ECX
1000ecbf	e8acffffff	CALL 0x1000ec70
1000ecc4	83c408	ADD ESP,0x8
1000ecc7	c3	RET
