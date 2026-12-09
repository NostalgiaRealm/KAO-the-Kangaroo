; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 004bc75e FUN_004bc75e
004b5ca6	ddd8	FSTP ST0
004b5ca8	d9ee	FLDZ
004b5caa	c3	RET
004bc710	58	POP EAX
004bc711	d9e4	FTST
004bc713	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004bc71a	9b	WAIT
004bc71b	f68561ffffff01	TEST byte ptr [EBP + 0xffffff61],0x1
004bc722	750f	JNZ 0x004bc733
004bc724	ddd8	FSTP ST0
004bc726	db2dd02f4e00	FLD extended double ptr [0x004e2fd0]
004bc72c	0aed	OR CH,CH
004bc72e	7402	JZ 0x004bc732
004bc730	d9e0	FCHS
004bc732	c3	RET
004bc733	c68570ffffff04	MOV byte ptr [EBP + 0xffffff70],0x4
004bc73a	e96795ffff	JMP 0x004b5ca6
004bc75e	d9c0	FLD ST0
004bc760	d9e1	FABS
004bc762	db2dee2f4e00	FLD extended double ptr [0x004e2fee]
004bc768	ded9	FCOMPP
004bc76a	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004bc771	9b	WAIT
004bc772	f68561ffffff41	TEST byte ptr [EBP + 0xffffff61],0x41
004bc779	7595	JNZ 0x004bc710
004bc77b	d9c0	FLD ST0
004bc77d	d9fc	FRNDINT
004bc77f	d9e4	FTST
004bc781	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004bc788	9b	WAIT
004bc789	8a9561ffffff	MOV DL,byte ptr [EBP + 0xffffff61]
004bc78f	d9c9	FXCH
004bc791	d8e1	FSUB ST0,ST1
004bc793	d9e4	FTST
004bc795	9bddbd60ffffff	FSTSW word ptr [EBP + 0xffffff60]
004bc79c	d9e1	FABS
004bc79e	d9f0	F2XM1
004bc7a0	c3	RET
