; module=derived-kaodll32-live sha256=92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
; 1000f0c0 __FillZeroMan
1000f0c0	8b4c2404	MOV ECX,dword ptr [ESP + 0x4]
1000f0c4	33c0	XOR EAX,EAX
1000f0c6	8901	MOV dword ptr [ECX],EAX
1000f0c8	894104	MOV dword ptr [ECX + 0x4],EAX
1000f0cb	894108	MOV dword ptr [ECX + 0x8],EAX
1000f0ce	c3	RET
