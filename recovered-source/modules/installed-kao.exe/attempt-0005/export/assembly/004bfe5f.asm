; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bfe5f FUN_004bfe5f
004bfe5f	55	PUSH EBP
004bfe60	8bec	MOV EBP,ESP
004bfe62	83ec10	SUB ESP,0x10
004bfe65	8b450c	MOV EAX,dword ptr [EBP + 0xc]
004bfe68	53	PUSH EBX
004bfe69	8b5d10	MOV EBX,dword ptr [EBP + 0x10]
004bfe6c	33d2	XOR EDX,EDX
004bfe6e	3bc2	CMP EAX,EDX
004bfe70	56	PUSH ESI
004bfe71	c745fc4e400000	MOV dword ptr [EBP + -0x4],0x404e
004bfe78	8913	MOV dword ptr [EBX],EDX
004bfe7a	895304	MOV dword ptr [EBX + 0x4],EDX
004bfe7d	895308	MOV dword ptr [EBX + 0x8],EDX
004bfe80	7651	JBE 0x004bfed3
004bfe82	57	PUSH EDI
004bfe83	894510	MOV dword ptr [EBP + 0x10],EAX
004bfe86	8bf3	MOV ESI,EBX
004bfe88	8d7df0	LEA EDI,[EBP + -0x10]
004bfe8b	a5	MOVSD ES:EDI,ESI
004bfe8c	a5	MOVSD ES:EDI,ESI
004bfe8d	53	PUSH EBX
004bfe8e	a5	MOVSD ES:EDI,ESI
004bfe8f	e870ffffff	CALL 0x004bfe04
004bfe94	53	PUSH EBX
004bfe95	e86affffff	CALL 0x004bfe04
004bfe9a	8d45f0	LEA EAX,[EBP + -0x10]
004bfe9d	50	PUSH EAX
004bfe9e	53	PUSH EBX
004bfe9f	e802ffffff	CALL 0x004bfda6
004bfea4	53	PUSH EBX
004bfea5	e85affffff	CALL 0x004bfe04
004bfeaa	8b4508	MOV EAX,dword ptr [EBP + 0x8]
004bfead	8365f400	AND dword ptr [EBP + -0xc],0x0
004bfeb1	8365f800	AND dword ptr [EBP + -0x8],0x0
004bfeb5	0fbe00	MOVSX EAX,byte ptr [EAX]
004bfeb8	8945f0	MOV dword ptr [EBP + -0x10],EAX
004bfebb	8d45f0	LEA EAX,[EBP + -0x10]
004bfebe	50	PUSH EAX
004bfebf	53	PUSH EBX
004bfec0	e8e1feffff	CALL 0x004bfda6
004bfec5	83c41c	ADD ESP,0x1c
004bfec8	ff4508	INC dword ptr [EBP + 0x8]
004bfecb	ff4d10	DEC dword ptr [EBP + 0x10]
004bfece	75b6	JNZ 0x004bfe86
004bfed0	33d2	XOR EDX,EDX
004bfed2	5f	POP EDI
004bfed3	395308	CMP dword ptr [EBX + 0x8],EDX
004bfed6	7528	JNZ 0x004bff00
004bfed8	8b4b04	MOV ECX,dword ptr [EBX + 0x4]
004bfedb	8bc1	MOV EAX,ECX
004bfedd	c1e810	SHR EAX,0x10
004bfee0	894308	MOV dword ptr [EBX + 0x8],EAX
004bfee3	8b03	MOV EAX,dword ptr [EBX]
004bfee5	8bf0	MOV ESI,EAX
004bfee7	c1ee10	SHR ESI,0x10
004bfeea	c1e110	SHL ECX,0x10
004bfeed	0bf1	OR ESI,ECX
004bfeef	c1e010	SHL EAX,0x10
004bfef2	8145fcf0ff0000	ADD dword ptr [EBP + -0x4],0xfff0
004bfef9	897304	MOV dword ptr [EBX + 0x4],ESI
004bfefc	8903	MOV dword ptr [EBX],EAX
004bfefe	ebd3	JMP 0x004bfed3
004bff00	be00800000	MOV ESI,0x8000
004bff05	857308	TEST dword ptr [EBX + 0x8],ESI
004bff08	7510	JNZ 0x004bff1a
004bff0a	53	PUSH EBX
004bff0b	e8f4feffff	CALL 0x004bfe04
004bff10	8145fcffff0000	ADD dword ptr [EBP + -0x4],0xffff
004bff17	59	POP ECX
004bff18	ebeb	JMP 0x004bff05
004bff1a	668b45fc	MOV AX,word ptr [EBP + -0x4]
004bff1e	5e	POP ESI
004bff1f	6689430a	MOV word ptr [EBX + 0xa],AX
004bff23	5b	POP EBX
004bff24	c9	LEAVE
004bff25	c3	RET
