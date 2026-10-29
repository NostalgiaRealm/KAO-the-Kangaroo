; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0044ce2c FUN_0044ce2c
0044ce2c	55	PUSH EBP
0044ce2d	8bec	MOV EBP,ESP
0044ce2f	83c4d0	ADD ESP,-0x30
0044ce32	53	PUSH EBX
0044ce33	56	PUSH ESI
0044ce34	8bd8	MOV EBX,EAX
0044ce36	8b4508	MOV EAX,dword ptr [EBP + 0x8]
0044ce39	8b40fc	MOV EAX,dword ptr [EAX + -0x4]
0044ce3c	8bb020010000	MOV ESI,dword ptr [EAX + 0x120]
0044ce42	8b4508	MOV EAX,dword ptr [EBP + 0x8]
0044ce45	8b50f8	MOV EDX,dword ptr [EAX + -0x8]
0044ce48	8b4610	MOV EAX,dword ptr [ESI + 0x10]
0044ce4b	e844a5fcff	CALL 0x00417394
0044ce50	8d4de0	LEA ECX,[EBP + -0x20]
0044ce53	8b530c	MOV EDX,dword ptr [EBX + 0xc]
0044ce56	8b03	MOV EAX,dword ptr [EBX]
0044ce58	e8731ffcff	CALL 0x0040edd0
0044ce5d	8b45e0	MOV EAX,dword ptr [EBP + -0x20]
0044ce60	8945e8	MOV dword ptr [EBP + -0x18],EAX
0044ce63	8b45e4	MOV EAX,dword ptr [EBP + -0x1c]
0044ce66	8945ec	MOV dword ptr [EBP + -0x14],EAX
0044ce69	8d4dd8	LEA ECX,[EBP + -0x28]
0044ce6c	8b5304	MOV EDX,dword ptr [EBX + 0x4]
0044ce6f	8b03	MOV EAX,dword ptr [EBX]
0044ce71	e85a1ffcff	CALL 0x0040edd0
0044ce76	8b45d8	MOV EAX,dword ptr [EBP + -0x28]
0044ce79	8945f0	MOV dword ptr [EBP + -0x10],EAX
0044ce7c	8b45dc	MOV EAX,dword ptr [EBP + -0x24]
0044ce7f	8945f4	MOV dword ptr [EBP + -0xc],EAX
0044ce82	8d4dd0	LEA ECX,[EBP + -0x30]
0044ce85	8b5304	MOV EDX,dword ptr [EBX + 0x4]
0044ce88	8b4308	MOV EAX,dword ptr [EBX + 0x8]
0044ce8b	e8401ffcff	CALL 0x0040edd0
0044ce90	8b45d0	MOV EAX,dword ptr [EBP + -0x30]
0044ce93	8945f8	MOV dword ptr [EBP + -0x8],EAX
0044ce96	8b45d4	MOV EAX,dword ptr [EBP + -0x2c]
0044ce99	8945fc	MOV dword ptr [EBP + -0x4],EAX
0044ce9c	8d55e8	LEA EDX,[EBP + -0x18]
0044ce9f	b902000000	MOV ECX,0x2
0044cea4	8bc6	MOV EAX,ESI
0044cea6	e875acfcff	CALL 0x00417b20
0044ceab	8b4508	MOV EAX,dword ptr [EBP + 0x8]
0044ceae	8b50f4	MOV EDX,dword ptr [EAX + -0xc]
0044ceb1	8b4610	MOV EAX,dword ptr [ESI + 0x10]
0044ceb4	e8dba4fcff	CALL 0x00417394
0044ceb9	8d4de0	LEA ECX,[EBP + -0x20]
0044cebc	8b5304	MOV EDX,dword ptr [EBX + 0x4]
0044cebf	8b4308	MOV EAX,dword ptr [EBX + 0x8]
0044cec2	e8091ffcff	CALL 0x0040edd0
0044cec7	8b45e0	MOV EAX,dword ptr [EBP + -0x20]
0044ceca	8945e8	MOV dword ptr [EBP + -0x18],EAX
0044cecd	8b45e4	MOV EAX,dword ptr [EBP + -0x1c]
0044ced0	8945ec	MOV dword ptr [EBP + -0x14],EAX
0044ced3	8d4dd8	LEA ECX,[EBP + -0x28]
0044ced6	8b530c	MOV EDX,dword ptr [EBX + 0xc]
0044ced9	8b4308	MOV EAX,dword ptr [EBX + 0x8]
0044cedc	e8ef1efcff	CALL 0x0040edd0
0044cee1	8b45d8	MOV EAX,dword ptr [EBP + -0x28]
0044cee4	8945f0	MOV dword ptr [EBP + -0x10],EAX
0044cee7	8b45dc	MOV EAX,dword ptr [EBP + -0x24]
0044ceea	8945f4	MOV dword ptr [EBP + -0xc],EAX
0044ceed	8d4dd0	LEA ECX,[EBP + -0x30]
0044cef0	8b530c	MOV EDX,dword ptr [EBX + 0xc]
0044cef3	8b03	MOV EAX,dword ptr [EBX]
0044cef5	e8d61efcff	CALL 0x0040edd0
0044cefa	8b45d0	MOV EAX,dword ptr [EBP + -0x30]
0044cefd	8945f8	MOV dword ptr [EBP + -0x8],EAX
0044cf00	8b45d4	MOV EAX,dword ptr [EBP + -0x2c]
0044cf03	8945fc	MOV dword ptr [EBP + -0x4],EAX
0044cf06	8d55e8	LEA EDX,[EBP + -0x18]
0044cf09	b902000000	MOV ECX,0x2
0044cf0e	8bc6	MOV EAX,ESI
0044cf10	e80bacfcff	CALL 0x00417b20
0044cf15	5e	POP ESI
0044cf16	5b	POP EBX
0044cf17	8be5	MOV ESP,EBP
0044cf19	5d	POP EBP
0044cf1a	c3	RET
