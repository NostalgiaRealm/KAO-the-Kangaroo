; module=installed-kao.exe sha256=cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
; 0042e360 FUN_0042e360
0042e360	55	PUSH EBP
0042e361	8bec	MOV EBP,ESP
0042e363	83e4f8	AND ESP,0xfffffff8
0042e366	81ec80000000	SUB ESP,0x80
0042e36c	8b4508	MOV EAX,dword ptr [EBP + 0x8]
0042e36f	d900	FLD float ptr [EAX]
0042e371	d94004	FLD float ptr [EAX + 0x4]
0042e374	d94008	FLD float ptr [EAX + 0x8]
0042e377	d9400c	FLD float ptr [EAX + 0xc]
0042e37a	d94010	FLD float ptr [EAX + 0x10]
0042e37d	d94014	FLD float ptr [EAX + 0x14]
0042e380	d94018	FLD float ptr [EAX + 0x18]
0042e383	dd5c2408	FSTP double ptr [ESP + 0x8]
0042e387	d9401c	FLD float ptr [EAX + 0x1c]
0042e38a	dd5c2400	FSTP double ptr [ESP]
0042e38e	d94020	FLD float ptr [EAX + 0x20]
0042e391	dd5c2448	FSTP double ptr [ESP + 0x48]
0042e395	d94024	FLD float ptr [EAX + 0x24]
0042e398	dd5c2440	FSTP double ptr [ESP + 0x40]
0042e39c	d94028	FLD float ptr [EAX + 0x28]
0042e39f	dd5c2438	FSTP double ptr [ESP + 0x38]
0042e3a3	d9402c	FLD float ptr [EAX + 0x2c]
0042e3a6	dd5c2430	FSTP double ptr [ESP + 0x30]
0042e3aa	d94030	FLD float ptr [EAX + 0x30]
0042e3ad	dd5c2428	FSTP double ptr [ESP + 0x28]
0042e3b1	d94034	FLD float ptr [EAX + 0x34]
0042e3b4	dd5c2420	FSTP double ptr [ESP + 0x20]
0042e3b8	d94038	FLD float ptr [EAX + 0x38]
0042e3bb	dd5c2418	FSTP double ptr [ESP + 0x18]
0042e3bf	d9403c	FLD float ptr [EAX + 0x3c]
0042e3c2	dd542410	FST double ptr [ESP + 0x10]
0042e3c6	dc4c2438	FMUL double ptr [ESP + 0x38]
0042e3ca	dd442418	FLD double ptr [ESP + 0x18]
0042e3ce	dc4c2430	FMUL double ptr [ESP + 0x30]
0042e3d2	dee9	FSUBP
0042e3d4	dd5c2450	FSTP double ptr [ESP + 0x50]
0042e3d8	dd442410	FLD double ptr [ESP + 0x10]
0042e3dc	dc4c2440	FMUL double ptr [ESP + 0x40]
0042e3e0	dd442420	FLD double ptr [ESP + 0x20]
0042e3e4	dc4c2430	FMUL double ptr [ESP + 0x30]
0042e3e8	dee9	FSUBP
0042e3ea	dd5c2458	FSTP double ptr [ESP + 0x58]
0042e3ee	dd442418	FLD double ptr [ESP + 0x18]
0042e3f2	dc4c2440	FMUL double ptr [ESP + 0x40]
0042e3f6	dd442420	FLD double ptr [ESP + 0x20]
0042e3fa	dc4c2438	FMUL double ptr [ESP + 0x38]
0042e3fe	dee9	FSUBP
0042e400	dd5c2468	FSTP double ptr [ESP + 0x68]
0042e404	dd442450	FLD double ptr [ESP + 0x50]
0042e408	d8c9	FMUL ST1
0042e40a	dd442458	FLD double ptr [ESP + 0x58]
0042e40e	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e412	dee9	FSUBP
0042e414	dd442468	FLD double ptr [ESP + 0x68]
0042e418	dc4c2400	FMUL double ptr [ESP]
0042e41c	dec1	FADDP
0042e41e	d918	FSTP float ptr [EAX]
0042e420	dd442410	FLD double ptr [ESP + 0x10]
0042e424	dc4c2448	FMUL double ptr [ESP + 0x48]
0042e428	dd442428	FLD double ptr [ESP + 0x28]
0042e42c	dc4c2430	FMUL double ptr [ESP + 0x30]
0042e430	dee9	FSUBP
0042e432	dd5c2460	FSTP double ptr [ESP + 0x60]
0042e436	dd442418	FLD double ptr [ESP + 0x18]
0042e43a	dc4c2448	FMUL double ptr [ESP + 0x48]
0042e43e	dd442428	FLD double ptr [ESP + 0x28]
0042e442	dc4c2438	FMUL double ptr [ESP + 0x38]
0042e446	dee9	FSUBP
0042e448	dd5c2470	FSTP double ptr [ESP + 0x70]
0042e44c	dd442450	FLD double ptr [ESP + 0x50]
0042e450	d8ca	FMUL ST2
0042e452	dd442460	FLD double ptr [ESP + 0x60]
0042e456	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e45a	dee9	FSUBP
0042e45c	dd442470	FLD double ptr [ESP + 0x70]
0042e460	dc4c2400	FMUL double ptr [ESP]
0042e464	dec1	FADDP
0042e466	d9e0	FCHS
0042e468	d95810	FSTP float ptr [EAX + 0x10]
0042e46b	dd442420	FLD double ptr [ESP + 0x20]
0042e46f	dc4c2448	FMUL double ptr [ESP + 0x48]
0042e473	dd442428	FLD double ptr [ESP + 0x28]
0042e477	dc4c2440	FMUL double ptr [ESP + 0x40]
0042e47b	dee9	FSUBP
0042e47d	dd5c2478	FSTP double ptr [ESP + 0x78]
0042e481	dd442458	FLD double ptr [ESP + 0x58]
0042e485	d8ca	FMUL ST2
0042e487	dd442460	FLD double ptr [ESP + 0x60]
0042e48b	d8ca	FMUL ST2
0042e48d	dee9	FSUBP
0042e48f	dd442478	FLD double ptr [ESP + 0x78]
0042e493	dc4c2400	FMUL double ptr [ESP]
0042e497	dec1	FADDP
0042e499	d95820	FSTP float ptr [EAX + 0x20]
0042e49c	dd442468	FLD double ptr [ESP + 0x68]
0042e4a0	d8ca	FMUL ST2
0042e4a2	dd442470	FLD double ptr [ESP + 0x70]
0042e4a6	d8ca	FMUL ST2
0042e4a8	dee9	FSUBP
0042e4aa	dd442478	FLD double ptr [ESP + 0x78]
0042e4ae	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e4b2	dec1	FADDP
0042e4b4	d9e0	FCHS
0042e4b6	d95830	FSTP float ptr [EAX + 0x30]
0042e4b9	dd442450	FLD double ptr [ESP + 0x50]
0042e4bd	d8cd	FMUL ST5
0042e4bf	dd442458	FLD double ptr [ESP + 0x58]
0042e4c3	d8cd	FMUL ST5
0042e4c5	dee9	FSUBP
0042e4c7	dd442468	FLD double ptr [ESP + 0x68]
0042e4cb	d8cc	FMUL ST4
0042e4cd	dec1	FADDP
0042e4cf	d9e0	FCHS
0042e4d1	d95804	FSTP float ptr [EAX + 0x4]
0042e4d4	dd442450	FLD double ptr [ESP + 0x50]
0042e4d8	d8ce	FMUL ST6
0042e4da	dd442460	FLD double ptr [ESP + 0x60]
0042e4de	d8cd	FMUL ST5
0042e4e0	dee9	FSUBP
0042e4e2	dd442470	FLD double ptr [ESP + 0x70]
0042e4e6	d8cc	FMUL ST4
0042e4e8	dec1	FADDP
0042e4ea	d95814	FSTP float ptr [EAX + 0x14]
0042e4ed	dd442458	FLD double ptr [ESP + 0x58]
0042e4f1	d8ce	FMUL ST6
0042e4f3	dd442460	FLD double ptr [ESP + 0x60]
0042e4f7	d8ce	FMUL ST6
0042e4f9	dee9	FSUBP
0042e4fb	dd442478	FLD double ptr [ESP + 0x78]
0042e4ff	d8cc	FMUL ST4
0042e501	dec1	FADDP
0042e503	d9e0	FCHS
0042e505	d95824	FSTP float ptr [EAX + 0x24]
0042e508	dd442468	FLD double ptr [ESP + 0x68]
0042e50c	d8ce	FMUL ST6
0042e50e	dd442470	FLD double ptr [ESP + 0x70]
0042e512	d8ce	FMUL ST6
0042e514	dee9	FSUBP
0042e516	dd442478	FLD double ptr [ESP + 0x78]
0042e51a	d8cd	FMUL ST5
0042e51c	dec1	FADDP
0042e51e	d95834	FSTP float ptr [EAX + 0x34]
0042e521	dd442410	FLD double ptr [ESP + 0x10]
0042e525	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e529	dd442418	FLD double ptr [ESP + 0x18]
0042e52d	dc4c2400	FMUL double ptr [ESP]
0042e531	dee9	FSUBP
0042e533	dd5c2478	FSTP double ptr [ESP + 0x78]
0042e537	dd442410	FLD double ptr [ESP + 0x10]
0042e53b	d8c9	FMUL ST1
0042e53d	dd442420	FLD double ptr [ESP + 0x20]
0042e541	dc4c2400	FMUL double ptr [ESP]
0042e545	dee9	FSUBP
0042e547	dd5c2470	FSTP double ptr [ESP + 0x70]
0042e54b	dd442418	FLD double ptr [ESP + 0x18]
0042e54f	d8c9	FMUL ST1
0042e551	dd442420	FLD double ptr [ESP + 0x20]
0042e555	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e559	dee9	FSUBP
0042e55b	dd5c2460	FSTP double ptr [ESP + 0x60]
0042e55f	dd442478	FLD double ptr [ESP + 0x78]
0042e563	d8cd	FMUL ST5
0042e565	dd442470	FLD double ptr [ESP + 0x70]
0042e569	d8cd	FMUL ST5
0042e56b	dee9	FSUBP
0042e56d	dd442460	FLD double ptr [ESP + 0x60]
0042e571	d8cc	FMUL ST4
0042e573	dec1	FADDP
0042e575	d95808	FSTP float ptr [EAX + 0x8]
0042e578	dd442410	FLD double ptr [ESP + 0x10]
0042e57c	d8ca	FMUL ST2
0042e57e	dd442428	FLD double ptr [ESP + 0x28]
0042e582	dc4c2400	FMUL double ptr [ESP]
0042e586	dee9	FSUBP
0042e588	dd5c2468	FSTP double ptr [ESP + 0x68]
0042e58c	dd442418	FLD double ptr [ESP + 0x18]
0042e590	d8ca	FMUL ST2
0042e592	dd442428	FLD double ptr [ESP + 0x28]
0042e596	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e59a	dee9	FSUBP
0042e59c	dd5c2458	FSTP double ptr [ESP + 0x58]
0042e5a0	dd442478	FLD double ptr [ESP + 0x78]
0042e5a4	d8ce	FMUL ST6
0042e5a6	dd442468	FLD double ptr [ESP + 0x68]
0042e5aa	d8cd	FMUL ST5
0042e5ac	dee9	FSUBP
0042e5ae	dd442458	FLD double ptr [ESP + 0x58]
0042e5b2	d8cc	FMUL ST4
0042e5b4	dec1	FADDP
0042e5b6	d9e0	FCHS
0042e5b8	d95818	FSTP float ptr [EAX + 0x18]
0042e5bb	dd442420	FLD double ptr [ESP + 0x20]
0042e5bf	d8ca	FMUL ST2
0042e5c1	dd442428	FLD double ptr [ESP + 0x28]
0042e5c5	d8ca	FMUL ST2
0042e5c7	dee9	FSUBP
0042e5c9	dd5c2478	FSTP double ptr [ESP + 0x78]
0042e5cd	dd442470	FLD double ptr [ESP + 0x70]
0042e5d1	d8ce	FMUL ST6
0042e5d3	dd442468	FLD double ptr [ESP + 0x68]
0042e5d7	d8ce	FMUL ST6
0042e5d9	dee9	FSUBP
0042e5db	dd442478	FLD double ptr [ESP + 0x78]
0042e5df	d8cc	FMUL ST4
0042e5e1	dec1	FADDP
0042e5e3	d95828	FSTP float ptr [EAX + 0x28]
0042e5e6	dd442460	FLD double ptr [ESP + 0x60]
0042e5ea	d8ce	FMUL ST6
0042e5ec	dd442458	FLD double ptr [ESP + 0x58]
0042e5f0	d8ce	FMUL ST6
0042e5f2	dee9	FSUBP
0042e5f4	dd442478	FLD double ptr [ESP + 0x78]
0042e5f8	d8cd	FMUL ST5
0042e5fa	dec1	FADDP
0042e5fc	d9e0	FCHS
0042e5fe	d95838	FSTP float ptr [EAX + 0x38]
0042e601	dd442430	FLD double ptr [ESP + 0x30]
0042e605	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e609	dd442438	FLD double ptr [ESP + 0x38]
0042e60d	dc4c2400	FMUL double ptr [ESP]
0042e611	dee9	FSUBP
0042e613	dd5c2478	FSTP double ptr [ESP + 0x78]
0042e617	dd442430	FLD double ptr [ESP + 0x30]
0042e61b	d8c9	FMUL ST1
0042e61d	dd442440	FLD double ptr [ESP + 0x40]
0042e621	dc4c2400	FMUL double ptr [ESP]
0042e625	dee9	FSUBP
0042e627	dd5c2470	FSTP double ptr [ESP + 0x70]
0042e62b	dd442438	FLD double ptr [ESP + 0x38]
0042e62f	d8c9	FMUL ST1
0042e631	dd442440	FLD double ptr [ESP + 0x40]
0042e635	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e639	dee9	FSUBP
0042e63b	dd5c2460	FSTP double ptr [ESP + 0x60]
0042e63f	dd442478	FLD double ptr [ESP + 0x78]
0042e643	d8cd	FMUL ST5
0042e645	dd442470	FLD double ptr [ESP + 0x70]
0042e649	d8cd	FMUL ST5
0042e64b	dee9	FSUBP
0042e64d	dd442460	FLD double ptr [ESP + 0x60]
0042e651	d8cc	FMUL ST4
0042e653	dec1	FADDP
0042e655	d9e0	FCHS
0042e657	d9580c	FSTP float ptr [EAX + 0xc]
0042e65a	dd442430	FLD double ptr [ESP + 0x30]
0042e65e	d8ca	FMUL ST2
0042e660	dd442448	FLD double ptr [ESP + 0x48]
0042e664	dc4c2400	FMUL double ptr [ESP]
0042e668	dee9	FSUBP
0042e66a	dd5c2468	FSTP double ptr [ESP + 0x68]
0042e66e	dd442438	FLD double ptr [ESP + 0x38]
0042e672	d8ca	FMUL ST2
0042e674	dd442448	FLD double ptr [ESP + 0x48]
0042e678	dc4c2408	FMUL double ptr [ESP + 0x8]
0042e67c	dee9	FSUBP
0042e67e	dd5c2458	FSTP double ptr [ESP + 0x58]
0042e682	dd442478	FLD double ptr [ESP + 0x78]
0042e686	d8ce	FMUL ST6
0042e688	dd442468	FLD double ptr [ESP + 0x68]
0042e68c	d8cd	FMUL ST5
0042e68e	dee9	FSUBP
0042e690	dd442458	FLD double ptr [ESP + 0x58]
0042e694	d8cc	FMUL ST4
0042e696	dec1	FADDP
0042e698	d9581c	FSTP float ptr [EAX + 0x1c]
0042e69b	dd442440	FLD double ptr [ESP + 0x40]
0042e69f	d8ca	FMUL ST2
0042e6a1	dd442448	FLD double ptr [ESP + 0x48]
0042e6a5	d8ca	FMUL ST2
0042e6a7	dee9	FSUBP
0042e6a9	dd5c2478	FSTP double ptr [ESP + 0x78]
0042e6ad	ddd8	FSTP ST0
0042e6af	ddd8	FSTP ST0
0042e6b1	dd442470	FLD double ptr [ESP + 0x70]
0042e6b5	d8cc	FMUL ST4
0042e6b7	dd442468	FLD double ptr [ESP + 0x68]
0042e6bb	d8cc	FMUL ST4
0042e6bd	dee9	FSUBP
0042e6bf	dd442478	FLD double ptr [ESP + 0x78]
0042e6c3	d8ca	FMUL ST2
0042e6c5	dec1	FADDP
0042e6c7	d9e0	FCHS
0042e6c9	d9582c	FSTP float ptr [EAX + 0x2c]
0042e6cc	ddd8	FSTP ST0
0042e6ce	dd442460	FLD double ptr [ESP + 0x60]
0042e6d2	d8cb	FMUL ST3
0042e6d4	dd442458	FLD double ptr [ESP + 0x58]
0042e6d8	d8cb	FMUL ST3
0042e6da	dee9	FSUBP
0042e6dc	dd442478	FLD double ptr [ESP + 0x78]
0042e6e0	d8ca	FMUL ST2
0042e6e2	dec1	FADDP
0042e6e4	d9583c	FSTP float ptr [EAX + 0x3c]
0042e6e7	ddd8	FSTP ST0
0042e6e9	ddd8	FSTP ST0
0042e6eb	ddd8	FSTP ST0
0042e6ed	8be5	MOV ESP,EBP
0042e6ef	5d	POP EBP
0042e6f0	c3	RET
