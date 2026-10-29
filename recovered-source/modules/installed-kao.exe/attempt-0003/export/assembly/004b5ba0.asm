; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004b5ba0 __trandisp1
004b5ba0	807a0e05	CMP byte ptr [EDX + 0xe],0x5
004b5ba4	7511	JNZ 0x004b5bb7
004b5ba6	668b9d5cffffff	MOV BX,word ptr [EBP + 0xffffff5c]
004b5bad	80cf02	OR BH,0x2
004b5bb0	80e7fe	AND BH,0xfe
004b5bb3	b33f	MOV BL,0x3f
004b5bb5	eb04	JMP 0x004b5bbb
004b5bb7	66bb3f13	MOV BX,0x133f
004b5bbb	66899d5effffff	MOV word ptr [EBP + 0xffffff5e],BX
004b5bc2	d9ad5effffff	FLDCW word ptr [EBP + 0xffffff5e]
004b5bc8	bb7d074e00	MOV EBX,0x4e077d
004b5bcd	d9e5	FXAM
004b5bcf	89956cffffff	MOV dword ptr [EBP + 0xffffff6c],EDX
004b5bd5	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004b5bdc	c68570ffffff00	MOV byte ptr [EBP + 0xffffff70],0x0
004b5be3	9b	WAIT
004b5be4	8a8d61ffffff	MOV CL,byte ptr [EBP + 0xffffff61]
004b5bea	d0e1	SHL CL,0x1
004b5bec	d0f9	SAR CL,0x1
004b5bee	d0c1	ROL CL,0x1
004b5bf0	8ac1	MOV AL,CL
004b5bf2	240f	AND AL,0xf
004b5bf4	d7	XLAT EBX
004b5bf5	0fbec0	MOVSX EAX,AL
004b5bf8	81e104040000	AND ECX,0x404
004b5bfe	8bda	MOV EBX,EDX
004b5c00	03d8	ADD EBX,EAX
004b5c02	83c310	ADD EBX,0x10
004b5c05	ff23	JMP dword ptr [EBX]
