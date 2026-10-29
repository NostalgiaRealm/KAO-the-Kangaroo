; module=disc-autorun.exe sha256=63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
; 0040ae74 FUN_0040ae74
0040ae74	55	PUSH EBP
0040ae75	8bec	MOV EBP,ESP
0040ae77	81c4a8fbffff	ADD ESP,0xfffffba8
0040ae7d	53	PUSH EBX
0040ae7e	56	PUSH ESI
0040ae7f	57	PUSH EDI
0040ae80	894dfc	MOV dword ptr [EBP + -0x4],ECX
0040ae83	8bda	MOV EBX,EDX
0040ae85	8bf0	MOV ESI,EAX
0040ae87	6a1c	PUSH 0x1c
0040ae89	8d85d0fcffff	LEA EAX,[EBP + 0xfffffcd0]
0040ae8f	50	PUSH EAX
0040ae90	53	PUSH EBX
0040ae91	e846b7ffff	CALL 0x004065dc
0040ae96	81bde0fcffff00100000	CMP dword ptr [EBP + 0xfffffce0],0x1000
0040aea0	751c	JNZ 0x0040aebe
0040aea2	6805010000	PUSH 0x105
0040aea7	8d85eefdffff	LEA EAX,[EBP + 0xfffffdee]
0040aead	50	PUSH EAX
0040aeae	8b85d4fcffff	MOV EAX,dword ptr [EBP + 0xfffffcd4]
0040aeb4	50	PUSH EAX
0040aeb5	e80ab6ffff	CALL 0x004064c4
0040aeba	85c0	TEST EAX,EAX
0040aebc	7523	JNZ 0x0040aee1
0040aebe	6805010000	PUSH 0x105
0040aec3	8d85eefdffff	LEA EAX,[EBP + 0xfffffdee]
0040aec9	50	PUSH EAX
0040aeca	a1d8d44700	MOV EAX,[0x0047d4d8]
0040aecf	50	PUSH EAX
0040aed0	e8efb5ffff	CALL 0x004064c4
0040aed5	8bc3	MOV EAX,EBX
0040aed7	e88cffffff	CALL 0x0040ae68
0040aedc	8945f8	MOV dword ptr [EBP + -0x8],EAX
0040aedf	eb09	JMP 0x0040aeea
0040aee1	2b9dd4fcffff	SUB EBX,dword ptr [EBP + 0xfffffcd4]
0040aee7	895df8	MOV dword ptr [EBP + -0x8],EBX
0040aeea	8d85eefdffff	LEA EAX,[EBP + 0xfffffdee]
0040aef0	b25c	MOV DL,0x5c
0040aef2	e8910d0000	CALL 0x0040bc88
0040aef7	8bd0	MOV EDX,EAX
0040aef9	42	INC EDX
0040aefa	8d85f3feffff	LEA EAX,[EBP + 0xfffffef3]
0040af00	b904010000	MOV ECX,0x104
0040af05	e84ad8ffff	CALL 0x00408754
0040af0a	bbf4af4000	MOV EBX,0x40aff4
0040af0f	bff4af4000	MOV EDI,0x40aff4
0040af14	8bc6	MOV EAX,ESI
0040af16	8b15a4724000	MOV EDX,dword ptr [0x004072a4]
0040af1c	e89b80ffff	CALL 0x00402fbc
0040af21	84c0	TEST AL,AL
0040af23	7421	JZ 0x0040af46
0040af25	8b4604	MOV EAX,dword ptr [ESI + 0x4]
0040af28	e8ff8fffff	CALL 0x00403f2c
0040af2d	8bd8	MOV EBX,EAX
0040af2f	8bc3	MOV EAX,EBX
0040af31	e88ed7ffff	CALL 0x004086c4
0040af36	85c0	TEST EAX,EAX
0040af38	740c	JZ 0x0040af46
0040af3a	807c03ff2e	CMP byte ptr [EBX + EAX*0x1 + -0x1],0x2e
0040af3f	7405	JZ 0x0040af46
0040af41	bff8af4000	MOV EDI,0x40aff8
0040af46	6800010000	PUSH 0x100
0040af4b	8d85eefcffff	LEA EAX,[EBP + 0xfffffcee]
0040af51	50	PUSH EAX
0040af52	a1b4cd4700	MOV EAX,[0x0047cdb4]
0040af57	8b4004	MOV EAX,dword ptr [EAX + 0x4]
0040af5a	50	PUSH EAX
0040af5b	a1d8d44700	MOV EAX,[0x0047d4d8]
0040af60	e8af9fffff	CALL 0x00404f14
0040af65	50	PUSH EAX
0040af66	e861bcffff	CALL 0x00406bcc
0040af6b	8d95a8fbffff	LEA EDX,[EBP + 0xfffffba8]
0040af71	8b06	MOV EAX,dword ptr [ESI]
0040af73	e8187effff	CALL 0x00402d90
0040af78	8d85a8fbffff	LEA EAX,[EBP + 0xfffffba8]
0040af7e	8985a8fcffff	MOV dword ptr [EBP + 0xfffffca8],EAX
0040af84	c685acfcffff04	MOV byte ptr [EBP + 0xfffffcac],0x4
0040af8b	8d85f3feffff	LEA EAX,[EBP + 0xfffffef3]
0040af91	8985b0fcffff	MOV dword ptr [EBP + 0xfffffcb0],EAX
0040af97	c685b4fcffff06	MOV byte ptr [EBP + 0xfffffcb4],0x6
0040af9e	8b45f8	MOV EAX,dword ptr [EBP + -0x8]
0040afa1	8985b8fcffff	MOV dword ptr [EBP + 0xfffffcb8],EAX
0040afa7	c685bcfcffff05	MOV byte ptr [EBP + 0xfffffcbc],0x5
0040afae	899dc0fcffff	MOV dword ptr [EBP + 0xfffffcc0],EBX
0040afb4	c685c4fcffff06	MOV byte ptr [EBP + 0xfffffcc4],0x6
0040afbb	89bdc8fcffff	MOV dword ptr [EBP + 0xfffffcc8],EDI
0040afc1	c685ccfcffff06	MOV byte ptr [EBP + 0xfffffccc],0x6
0040afc8	8d85a8fcffff	LEA EAX,[EBP + 0xfffffca8]
0040afce	50	PUSH EAX
0040afcf	6a04	PUSH 0x4
0040afd1	8d8deefcffff	LEA ECX,[EBP + 0xfffffcee]
0040afd7	8b5508	MOV EDX,dword ptr [EBP + 0x8]
0040afda	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0040afdd	e82adeffff	CALL 0x00408e0c
0040afe2	8b45fc	MOV EAX,dword ptr [EBP + -0x4]
0040afe5	e8dad6ffff	CALL 0x004086c4
0040afea	5f	POP EDI
0040afeb	5e	POP ESI
0040afec	5b	POP EBX
0040afed	8be5	MOV ESP,EBP
0040afef	5d	POP EBP
0040aff0	c20400	RET 0x4
