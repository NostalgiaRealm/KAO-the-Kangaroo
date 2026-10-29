
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00468430 <.text+0x67430>:
  468430:	c7 05 c8 8d 57 00 00 	mov    DWORD PTR ds:0x578dc8,0x0
  468437:	00 00 00 
  46843a:	66 89 2d 20 8d 57 00 	mov    WORD PTR ds:0x578d20,bp
  468441:	66 89 2d 1c 8d 57 00 	mov    WORD PTR ds:0x578d1c,bp
  468448:	89 2d ec 69 56 00    	mov    DWORD PTR ds:0x5669ec,ebp
  46844e:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  468454:	db 05 bc 6b 56 00    	fild   DWORD PTR ds:0x566bbc
  46845a:	c7 05 78 5c 56 00 00 	mov    DWORD PTR ds:0x565c78,0x0
  468461:	00 00 00 
  468464:	d9 1d 48 5d 56 00    	fstp   DWORD PTR ds:0x565d48
  46846a:	d9 05 60 6b 56 00    	fld    DWORD PTR ds:0x566b60
  468470:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  468476:	d9 1d dc 5f 56 00    	fstp   DWORD PTR ds:0x565fdc
  46847c:	d9 05 e8 5f 56 00    	fld    DWORD PTR ds:0x565fe8
  468482:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  468488:	d9 1d 48 6b 56 00    	fstp   DWORD PTR ds:0x566b48
  46848e:	eb 06                	jmp    0x468496
  468490:	8b 3d c0 61 56 00    	mov    edi,DWORD PTR ds:0x5661c0
  468496:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  46849c:	dc 0d 30 72 4c 00    	fmul   QWORD PTR ds:0x4c7230
  4684a2:	8b 35 4c 6b 56 00    	mov    esi,DWORD PTR ds:0x566b4c
  4684a8:	3b f5                	cmp    esi,ebp
  4684aa:	d9 1d d0 8d 57 00    	fstp   DWORD PTR ds:0x578dd0
  4684b0:	75 0c                	jne    0x4684be
  4684b2:	39 2d 74 6a 56 00    	cmp    DWORD PTR ds:0x566a74,ebp
  4684b8:	75 04                	jne    0x4684be
  4684ba:	33 c9                	xor    ecx,ecx
  4684bc:	eb 05                	jmp    0x4684c3
  4684be:	b9 01 00 00 00       	mov    ecx,0x1
  4684c3:	8b 15 54 6b 56 00    	mov    edx,DWORD PTR ds:0x566b54
  4684c9:	3b d5                	cmp    edx,ebp
  4684cb:	75 0c                	jne    0x4684d9
  4684cd:	39 2d 3c 6a 56 00    	cmp    DWORD PTR ds:0x566a3c,ebp
  4684d3:	75 04                	jne    0x4684d9
  4684d5:	33 c0                	xor    eax,eax
  4684d7:	eb 05                	jmp    0x4684de
  4684d9:	b8 01 00 00 00       	mov    eax,0x1
  4684de:	3b c8                	cmp    ecx,eax
  4684e0:	74 60                	je     0x468542
  4684e2:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  4684e8:	3b cd                	cmp    ecx,ebp
  4684ea:	74 08                	je     0x4684f4
  4684ec:	dc 05 70 74 4c 00    	fadd   QWORD PTR ds:0x4c7470
  4684f2:	eb 06                	jmp    0x4684fa
  4684f4:	dc 25 70 74 4c 00    	fsub   QWORD PTR ds:0x4c7470
  4684fa:	d9 1d d0 8d 57 00    	fstp   DWORD PTR ds:0x578dd0
  468500:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  468506:	d9 e1                	fabs
  468508:	d8 1d f0 aa 4d 00    	fcomp  DWORD PTR ds:0x4daaf0
  46850e:	df e0                	fnstsw ax
  468510:	f6 c4 41             	test   ah,0x41
  468513:	75 2d                	jne    0x468542
  468515:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  46851b:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  468521:	df e0                	fnstsw ax
  468523:	f6 c4 01             	test   ah,0x1
  468526:	74 10                	je     0x468538
  468528:	d9 05 f0 aa 4d 00    	fld    DWORD PTR ds:0x4daaf0
  46852e:	d9 e0                	fchs
  468530:	d9 1d d0 8d 57 00    	fstp   DWORD PTR ds:0x578dd0
  468536:	eb 0a                	jmp    0x468542
  468538:	a1 f0 aa 4d 00       	mov    eax,ds:0x4daaf0
  46853d:	a3 d0 8d 57 00       	mov    ds:0x578dd0,eax
  468542:	d9 05 d4 8d 57 00    	fld    DWORD PTR ds:0x578dd4
  468548:	dc 0d 30 72 4c 00    	fmul   QWORD PTR ds:0x4c7230
  46854e:	3b d6                	cmp    edx,esi
  468550:	d9 1d d4 8d 57 00    	fstp   DWORD PTR ds:0x578dd4
  468556:	74 5a                	je     0x4685b2
  468558:	d9 05 d4 8d 57 00    	fld    DWORD PTR ds:0x578dd4
  46855e:	3b f5                	cmp    esi,ebp
  468560:	74 08                	je     0x46856a
  468562:	dc 05 70 74 4c 00    	fadd   QWORD PTR ds:0x4c7470
  468568:	eb 06                	jmp    0x468570
  46856a:	dc 25 70 74 4c 00    	fsub   QWORD PTR ds:0x4c7470
  468570:	d9 1d d4 8d 57 00    	fstp   DWORD PTR ds:0x578dd4
  468576:	d9 05 d4 8d 57 00    	fld    DWORD PTR ds:0x578dd4
  46857c:	dc 1d 70 70 4c 00    	fcomp  QWORD PTR ds:0x4c7070
  468582:	df e0                	fnstsw ax
  468584:	f6 c4 41             	test   ah,0x41
  468587:	75 0c                	jne    0x468595
  468589:	c7 05 d4 8d 57 00 00 	mov    DWORD PTR ds:0x578dd4,0x3f800000
  468590:	00 80 3f 
  468593:	eb 1d                	jmp    0x4685b2
  468595:	d9 05 d4 8d 57 00    	fld    DWORD PTR ds:0x578dd4
  46859b:	dc 1d c0 77 4c 00    	fcomp  QWORD PTR ds:0x4c77c0
  4685a1:	df e0                	fnstsw ax
  4685a3:	f6 c4 01             	test   ah,0x1
  4685a6:	74 0a                	je     0x4685b2
  4685a8:	c7 05 d4 8d 57 00 00 	mov    DWORD PTR ds:0x578dd4,0xbf800000
  4685af:	00 80 bf 
  4685b2:	a1 b4 6b 56 00       	mov    eax,ds:0x566bb4
  4685b7:	8b 0d 70 5c 56 00    	mov    ecx,DWORD PTR ds:0x565c70
  4685bd:	d9 05 04 78 4c 00    	fld    DWORD PTR ds:0x4c7804
  4685c3:	3b c1                	cmp    eax,ecx
  4685c5:	5e                   	pop    esi
  4685c6:	74 20                	je     0x4685e8
  4685c8:	dd d8                	fstp   st(0)
  4685ca:	d9 05 fc aa 4d 00    	fld    DWORD PTR ds:0x4daafc
  4685d0:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  4685d6:	3b c5                	cmp    eax,ebp
  4685d8:	74 08                	je     0x4685e2
  4685da:	dc 0d f8 77 4c 00    	fmul   QWORD PTR ds:0x4c77f8
  4685e0:	eb 06                	jmp    0x4685e8
  4685e2:	dc 3d f8 77 4c 00    	fdivr  QWORD PTR ds:0x4c77f8
  4685e8:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  4685ef:	83 ff 02             	cmp    edi,0x2
  4685f2:	75 35                	jne    0x468629
  4685f4:	d9 05 c4 8d 57 00    	fld    DWORD PTR ds:0x578dc4
  4685fa:	33 c0                	xor    eax,eax
  4685fc:	66 8b c1             	mov    ax,cx
  4685ff:	c1 e8 03             	shr    eax,0x3
  468602:	c1 e0 02             	shl    eax,0x2
  468605:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  46860b:	dc 0d 70 74 4c 00    	fmul   QWORD PTR ds:0x4c7470
  468611:	de e9                	fsubp  st(1),st
  468613:	d9 05 cc 8d 57 00    	fld    DWORD PTR ds:0x578dcc
  468619:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  46861f:	dc 0d 70 74 4c 00    	fmul   QWORD PTR ds:0x4c7470
  468625:	de e9                	fsubp  st(1),st
  468627:	eb 70                	jmp    0x468699
  468629:	d9 05 88 60 56 00    	fld    DWORD PTR ds:0x566088
  46862f:	d9 05 90 60 56 00    	fld    DWORD PTR ds:0x566090
  468635:	d9 c0                	fld    st(0)
  468637:	d8 c9                	fmul   st,st(1)
  468639:	d9 c2                	fld    st(2)
  46863b:	d8 cb                	fmul   st,st(3)
  46863d:	de c1                	faddp  st(1),st
  46863f:	d9 fa                	fsqrt
  468641:	dd da                	fstp   st(2)
  468643:	dd d8                	fstp   st(0)
  468645:	dc 15 68 76 4c 00    	fcom   QWORD PTR ds:0x4c7668
  46864b:	df e0                	fnstsw ax
  46864d:	f6 c4 41             	test   ah,0x41
  468650:	75 1d                	jne    0x46866f
  468652:	dc 15 e8 77 4c 00    	fcom   QWORD PTR ds:0x4c77e8
  468658:	df e0                	fnstsw ax
  46865a:	f6 c4 01             	test   ah,0x1
  46865d:	74 08                	je     0x468667
  46865f:	dc 3d e8 77 4c 00    	fdivr  QWORD PTR ds:0x4c77e8
  468665:	eb 08                	jmp    0x46866f
  468667:	dd d8                	fstp   st(0)
  468669:	d9 05 7c 70 4c 00    	fld    DWORD PTR ds:0x4c707c
  46866f:	dc 0d b8 73 4c 00    	fmul   QWORD PTR ds:0x4c73b8
  468675:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  468679:	d9 05 88 60 56 00    	fld    DWORD PTR ds:0x566088
  46867f:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  468683:	d8 05 c4 8d 57 00    	fadd   DWORD PTR ds:0x578dc4
  468689:	d9 05 90 60 56 00    	fld    DWORD PTR ds:0x566090
  46868f:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  468693:	d8 05 cc 8d 57 00    	fadd   DWORD PTR ds:0x578dcc
  468699:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  46869f:	d8 c9                	fmul   st,st(1)
  4686a1:	d9 1d c4 8d 57 00    	fstp   DWORD PTR ds:0x578dc4
  4686a7:	d9 05 c8 8d 57 00    	fld    DWORD PTR ds:0x578dc8
  4686ad:	d8 c9                	fmul   st,st(1)
  4686af:	d9 1d c8 8d 57 00    	fstp   DWORD PTR ds:0x578dc8
  4686b5:	d9 05 cc 8d 57 00    	fld    DWORD PTR ds:0x578dcc
  4686bb:	d8 c9                	fmul   st,st(1)
  4686bd:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  4686c3:	dd d8                	fstp   st(0)
  4686c5:	d9 05 cc 8d 57 00    	fld    DWORD PTR ds:0x578dcc
  4686cb:	d8 0d cc 8d 57 00    	fmul   DWORD PTR ds:0x578dcc
  4686d1:	d9 05 c4 8d 57 00    	fld    DWORD PTR ds:0x578dc4
  4686d7:	d8 0d c4 8d 57 00    	fmul   DWORD PTR ds:0x578dc4
  4686dd:	de c1                	faddp  st(1),st
  4686df:	d9 05 c8 8d 57 00    	fld    DWORD PTR ds:0x578dc8
  4686e5:	d8 0d c8 8d 57 00    	fmul   DWORD PTR ds:0x578dc8
  4686eb:	de c1                	faddp  st(1),st
  4686ed:	d9 fa                	fsqrt
  4686ef:	d9 54 24 08          	fst    DWORD PTR [esp+0x8]
  4686f3:	dc 1d 70 74 4c 00    	fcomp  QWORD PTR ds:0x4c7470
  4686f9:	df e0                	fnstsw ax
  4686fb:	f6 c4 01             	test   ah,0x1
  4686fe:	74 50                	je     0x468750
  468700:	66 89 4c 24 08       	mov    WORD PTR [esp+0x8],cx
  468705:	33 d2                	xor    edx,edx
  468707:	8b 44 24 08          	mov    eax,DWORD PTR [esp+0x8]
  46870b:	89 15 c4 8d 57 00    	mov    DWORD PTR ds:0x578dc4,edx
  468711:	25 ff ff 00 00       	and    eax,0xffff
  468716:	89 15 c8 8d 57 00    	mov    DWORD PTR ds:0x578dc8,edx
  46871c:	c1 e8 03             	shr    eax,0x3
  46871f:	c1 e0 02             	shl    eax,0x2
  468722:	89 15 cc 8d 57 00    	mov    DWORD PTR ds:0x578dcc,edx
  468728:	5f                   	pop    edi
  468729:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  46872f:	d8 2d c4 8d 57 00    	fsubr  DWORD PTR ds:0x578dc4
  468735:	5d                   	pop    ebp
  468736:	d9 1d c4 8d 57 00    	fstp   DWORD PTR ds:0x578dc4
  46873c:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  468742:	d8 2d cc 8d 57 00    	fsubr  DWORD PTR ds:0x578dcc
  468748:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  46874e:	59                   	pop    ecx
  46874f:	c3                   	ret
  468750:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  468754:	d8 1d e8 aa 4d 00    	fcomp  DWORD PTR ds:0x4daae8
  46875a:	df e0                	fnstsw ax
  46875c:	f6 c4 01             	test   ah,0x1
  46875f:	74 3a                	je     0x46879b
  468761:	d9 05 e8 aa 4d 00    	fld    DWORD PTR ds:0x4daae8
  468767:	d8 74 24 08          	fdiv   DWORD PTR [esp+0x8]
  46876b:	5f                   	pop    edi
  46876c:	5d                   	pop    ebp
  46876d:	d9 05 c4 8d 57 00    	fld    DWORD PTR ds:0x578dc4
  468773:	d8 c9                	fmul   st,st(1)
  468775:	d9 1d c4 8d 57 00    	fstp   DWORD PTR ds:0x578dc4
  46877b:	d9 05 c8 8d 57 00    	fld    DWORD PTR ds:0x578dc8
  468781:	d8 c9                	fmul   st,st(1)
  468783:	d9 1d c8 8d 57 00    	fstp   DWORD PTR ds:0x578dc8
  468789:	d9 05 cc 8d 57 00    	fld    DWORD PTR ds:0x578dcc
  46878f:	d8 c9                	fmul   st,st(1)
  468791:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  468797:	dd d8                	fstp   st(0)
  468799:	59                   	pop    ecx
  46879a:	c3                   	ret
  46879b:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  46879f:	d8 1d ec aa 4d 00    	fcomp  DWORD PTR ds:0x4daaec
  4687a5:	df e0                	fnstsw ax
  4687a7:	f6 c4 41             	test   ah,0x41
  4687aa:	0f 85 96 00 00 00    	jne    0x468846
  4687b0:	d9 05 ec aa 4d 00    	fld    DWORD PTR ds:0x4daaec
  4687b6:	eb af                	jmp    0x468767
  4687b8:	39 2d ec 69 56 00    	cmp    DWORD PTR ds:0x5669ec,ebp
  4687be:	0f 85 82 00 00 00    	jne    0x468846
  4687c4:	39 2d 70 6b 56 00    	cmp    DWORD PTR ds:0x566b70,ebp
  4687ca:	75 7a                	jne    0x468846
  4687cc:	a1 10 59 56 00       	mov    eax,ds:0x565910
  4687d1:	66 89 2d 20 8d 57 00 	mov    WORD PTR ds:0x578d20,bp
  4687d8:	a3 70 6b 56 00       	mov    ds:0x566b70,eax
  4687dd:	3b c5                	cmp    eax,ebp
  4687df:	a1 84 6b 56 00       	mov    eax,ds:0x566b84
  4687e4:	66 89 2d 1c 8d 57 00 	mov    WORD PTR ds:0x578d1c,bp
  4687eb:	75 1c                	jne    0x468809
  4687ed:	a3 a4 60 56 00       	mov    ds:0x5660a4,eax
  4687f2:	89 2d 08 8d 57 00    	mov    DWORD PTR ds:0x578d08,ebp
  4687f8:	a3 ac 60 56 00       	mov    ds:0x5660ac,eax
  4687fd:	c7 05 0c 8d 57 00 01 	mov    DWORD PTR ds:0x578d0c,0x1
  468804:	00 00 00 
  468807:	eb 0b                	jmp    0x468814
  468809:	a3 ac 60 56 00       	mov    ds:0x5660ac,eax
  46880e:	89 2d 0c 8d 57 00    	mov    DWORD PTR ds:0x578d0c,ebp
  468814:	c7 05 78 5c 56 00 00 	mov    DWORD PTR ds:0x565c78,0x0
  46881b:	00 00 00 
  46881e:	c7 05 dc 5f 56 00 00 	mov    DWORD PTR ds:0x565fdc,0x0
  468825:	00 00 00 
  468828:	c7 05 48 6b 56 00 00 	mov    DWORD PTR ds:0x566b48,0x0
  46882f:	00 00 00 
  468832:	c7 05 48 5d 56 00 00 	mov    DWORD PTR ds:0x565d48,0x0
  468839:	00 00 00 
  46883c:	c7 05 ec 69 56 00 01 	mov    DWORD PTR ds:0x5669ec,0x1
  468843:	00 00 00 
  468846:	5f                   	pop    edi
  468847:	5d                   	pop    ebp
  468848:	59                   	pop    ecx
  468849:	c3                   	ret
  46884a:	90                   	nop
  46884b:	90                   	nop
  46884c:	90                   	nop
  46884d:	90                   	nop
  46884e:	90                   	nop
  46884f:	90                   	nop
  468850:	cc                   	int3
  468851:	cc                   	int3
  468852:	cc                   	int3
  468853:	cc                   	int3
  468854:	cc                   	int3
  468855:	cc                   	int3
  468856:	cc                   	int3
  468857:	cc                   	int3
  468858:	cc                   	int3
  468859:	cc                   	int3
  46885a:	cc                   	int3
  46885b:	cc                   	int3
  46885c:	cc                   	int3
  46885d:	cc                   	int3
  46885e:	cc                   	int3
  46885f:	cc                   	int3
  468860:	cc                   	int3
  468861:	cc                   	int3
  468862:	cc                   	int3
  468863:	cc                   	int3
  468864:	cc                   	int3
  468865:	cc                   	int3
  468866:	cc                   	int3
  468867:	cc                   	int3
  468868:	cc                   	int3
  468869:	cc                   	int3
  46886a:	cc                   	int3
  46886b:	cc                   	int3
  46886c:	cc                   	int3
  46886d:	cc                   	int3
  46886e:	cc                   	int3
  46886f:	cc                   	int3
  468870:	cc                   	int3
  468871:	cc                   	int3
  468872:	cc                   	int3
  468873:	cc                   	int3
  468874:	cc                   	int3
  468875:	cc                   	int3
  468876:	cc                   	int3
  468877:	cc                   	int3
  468878:	cc                   	int3
  468879:	cc                   	int3
  46887a:	cc                   	int3
  46887b:	cc                   	int3
  46887c:	cc                   	int3
  46887d:	cc                   	int3
  46887e:	cc                   	int3
  46887f:	cc                   	int3
  468880:	cc                   	int3
  468881:	cc                   	int3
  468882:	cc                   	int3
  468883:	cc                   	int3
  468884:	cc                   	int3
  468885:	cc                   	int3
  468886:	cc                   	int3
  468887:	cc                   	int3
  468888:	cc                   	int3
  468889:	cc                   	int3
  46888a:	cc                   	int3
  46888b:	cc                   	int3
  46888c:	cc                   	int3
  46888d:	cc                   	int3
  46888e:	cc                   	int3
  46888f:	cc                   	int3
  468890:	cc                   	int3
  468891:	cc                   	int3
  468892:	cc                   	int3
  468893:	cc                   	int3
  468894:	cc                   	int3
  468895:	cc                   	int3
  468896:	cc                   	int3
  468897:	cc                   	int3
  468898:	cc                   	int3
  468899:	cc                   	int3
  46889a:	cc                   	int3
  46889b:	cc                   	int3
  46889c:	cc                   	int3
  46889d:	cc                   	int3
  46889e:	cc                   	int3
  46889f:	cc                   	int3
  4688a0:	cc                   	int3
  4688a1:	cc                   	int3
  4688a2:	cc                   	int3
  4688a3:	cc                   	int3
  4688a4:	cc                   	int3
  4688a5:	cc                   	int3
  4688a6:	cc                   	int3
  4688a7:	cc                   	int3
  4688a8:	cc                   	int3
  4688a9:	cc                   	int3
  4688aa:	cc                   	int3
  4688ab:	cc                   	int3
  4688ac:	cc                   	int3
  4688ad:	cc                   	int3
  4688ae:	cc                   	int3
  4688af:	cc                   	int3
  4688b0:	cc                   	int3
  4688b1:	cc                   	int3
  4688b2:	cc                   	int3
  4688b3:	cc                   	int3
  4688b4:	cc                   	int3
  4688b5:	cc                   	int3
  4688b6:	cc                   	int3
  4688b7:	cc                   	int3
  4688b8:	cc                   	int3
  4688b9:	cc                   	int3
  4688ba:	cc                   	int3
  4688bb:	cc                   	int3
  4688bc:	cc                   	int3
  4688bd:	cc                   	int3
  4688be:	cc                   	int3
  4688bf:	cc                   	int3
  4688c0:	cc                   	int3
  4688c1:	cc                   	int3
  4688c2:	cc                   	int3
  4688c3:	cc                   	int3
  4688c4:	cc                   	int3
  4688c5:	cc                   	int3
  4688c6:	cc                   	int3
  4688c7:	cc                   	int3
  4688c8:	cc                   	int3
  4688c9:	cc                   	int3
  4688ca:	cc                   	int3
  4688cb:	cc                   	int3
  4688cc:	cc                   	int3
  4688cd:	cc                   	int3
  4688ce:	cc                   	int3
  4688cf:	cc                   	int3
