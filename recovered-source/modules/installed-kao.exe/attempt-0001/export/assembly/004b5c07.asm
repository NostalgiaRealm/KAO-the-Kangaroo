; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5c07 __trandisp2
004b5c07	807a0e05	CMP byte ptr [EDX + 0xe],0x5
004b5c0b	7511	JNZ 0x004b5c1e
004b5c0d	668b9d5cffffff	MOV BX,word ptr [EBP + 0xffffff5c]
004b5c14	80cf02	OR BH,0x2
004b5c17	80e7fe	AND BH,0xfe
004b5c1a	b33f	MOV BL,0x3f
004b5c1c	eb04	JMP 0x004b5c22
004b5c1e	66bb3f13	MOV BX,0x133f
004b5c22	66899d5effffff	MOV word ptr [EBP + 0xffffff5e],BX
004b5c29	d9ad5effffff	FLDCW word ptr [EBP + 0xffffff5e]
004b5c2f	bb7d074e00	MOV EBX,0x4e077d
004b5c34	d9e5	FXAM
004b5c36	89956cffffff	MOV dword ptr [EBP + 0xffffff6c],EDX
004b5c3c	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004b5c43	c68570ffffff00	MOV byte ptr [EBP + 0xffffff70],0x0
004b5c4a	d9c9	FXCH
004b5c4c	8a8d61ffffff	MOV CL,byte ptr [EBP + 0xffffff61]
004b5c52	d9e5	FXAM
004b5c54	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004b5c5b	d9c9	FXCH
004b5c5d	8aad61ffffff	MOV CH,byte ptr [EBP + 0xffffff61]
004b5c63	d0e5	SHL CH,0x1
004b5c65	d0fd	SAR CH,0x1
004b5c67	d0c5	ROL CH,0x1
004b5c69	8ac5	MOV AL,CH
004b5c6b	240f	AND AL,0xf
004b5c6d	d7	XLAT EBX
004b5c6e	8ae0	MOV AH,AL
004b5c70	d0e1	SHL CL,0x1
004b5c72	d0f9	SAR CL,0x1
004b5c74	d0c1	ROL CL,0x1
004b5c76	8ac1	MOV AL,CL
004b5c78	240f	AND AL,0xf
004b5c7a	d7	XLAT EBX
004b5c7b	d0e4	SHL AH,0x1
004b5c7d	d0e4	SHL AH,0x1
004b5c7f	0ac4	OR AL,AH
004b5c81	0fbec0	MOVSX EAX,AL
004b5c84	81e104040000	AND ECX,0x404
004b5c8a	8bda	MOV EBX,EDX
004b5c8c	03d8	ADD EBX,EAX
004b5c8e	83c310	ADD EBX,0x10
004b5c91	ff23	JMP dword ptr [EBX]
