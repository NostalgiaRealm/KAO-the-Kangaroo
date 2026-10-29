
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004644c0 <.text+0x634c0>:
  4644c0:	a1 6c 5a 56 00       	mov    eax,ds:0x565a6c
  4644c5:	83 ec 18             	sub    esp,0x18
  4644c8:	55                   	push   ebp
  4644c9:	33 ed                	xor    ebp,ebp
  4644cb:	3b c5                	cmp    eax,ebp
  4644cd:	0f 84 c5 00 00 00    	je     0x464598
  4644d3:	d9 05 64 6c 56 00    	fld    DWORD PTR ds:0x566c64
  4644d9:	d9 05 68 6c 56 00    	fld    DWORD PTR ds:0x566c68
  4644df:	d8 0d 68 6c 56 00    	fmul   DWORD PTR ds:0x566c68
  4644e5:	d9 05 6c 6c 56 00    	fld    DWORD PTR ds:0x566c6c
  4644eb:	d8 0d 6c 6c 56 00    	fmul   DWORD PTR ds:0x566c6c
  4644f1:	de c1                	faddp  st(1),st
  4644f3:	d9 c1                	fld    st(1)
  4644f5:	d8 ca                	fmul   st,st(2)
  4644f7:	de c1                	faddp  st(1),st
  4644f9:	d9 fa                	fsqrt
  4644fb:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  464501:	df e0                	fnstsw ax
  464503:	f6 c4 41             	test   ah,0x41
  464506:	75 28                	jne    0x464530
  464508:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  46450e:	d9 c9                	fxch   st(1)
  464510:	d8 c9                	fmul   st,st(1)
  464512:	d9 c9                	fxch   st(1)
  464514:	d9 05 68 6c 56 00    	fld    DWORD PTR ds:0x566c68
  46451a:	d8 c9                	fmul   st,st(1)
  46451c:	d9 1d 68 6c 56 00    	fstp   DWORD PTR ds:0x566c68
  464522:	d9 05 6c 6c 56 00    	fld    DWORD PTR ds:0x566c6c
  464528:	d8 c9                	fmul   st,st(1)
  46452a:	d9 1d 6c 6c 56 00    	fstp   DWORD PTR ds:0x566c6c
  464530:	dd d8                	fstp   st(0)
  464532:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  464538:	d9 1d 64 6c 56 00    	fstp   DWORD PTR ds:0x566c64
  46453e:	d9 05 68 6c 56 00    	fld    DWORD PTR ds:0x566c68
  464544:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  46454a:	d9 1d 68 6c 56 00    	fstp   DWORD PTR ds:0x566c68
  464550:	d9 05 6c 6c 56 00    	fld    DWORD PTR ds:0x566c6c
  464556:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  46455c:	d9 1d 6c 6c 56 00    	fstp   DWORD PTR ds:0x566c6c
  464562:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  464568:	d8 05 64 6c 56 00    	fadd   DWORD PTR ds:0x566c64
  46456e:	d9 1d 24 8d 57 00    	fstp   DWORD PTR ds:0x578d24
  464574:	d9 05 68 6c 56 00    	fld    DWORD PTR ds:0x566c68
  46457a:	d8 05 28 8d 57 00    	fadd   DWORD PTR ds:0x578d28
  464580:	d9 1d 28 8d 57 00    	fstp   DWORD PTR ds:0x578d28
  464586:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  46458c:	d8 05 6c 6c 56 00    	fadd   DWORD PTR ds:0x566c6c
  464592:	d9 1d 2c 8d 57 00    	fstp   DWORD PTR ds:0x578d2c
  464598:	a1 70 6b 56 00       	mov    eax,ds:0x566b70
  46459d:	3b c5                	cmp    eax,ebp
  46459f:	75 49                	jne    0x4645ea
  4645a1:	a1 40 6b 56 00       	mov    eax,ds:0x566b40
  4645a6:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  4645aa:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  4645ae:	8b 0d 08 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d08
  4645b4:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  4645b8:	8b 15 0c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d0c
  4645be:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  4645c2:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  4645c6:	89 54 24 08          	mov    DWORD PTR [esp+0x8],edx
  4645ca:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  4645d0:	89 6c 24 0c          	mov    DWORD PTR [esp+0xc],ebp
  4645d4:	d9 5c 24 04          	fstp   DWORD PTR [esp+0x4]
  4645d8:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  4645dc:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4645e0:	df 6c 24 08          	fild   QWORD PTR [esp+0x8]
  4645e4:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  4645e8:	eb 6d                	jmp    0x464657
  4645ea:	8b 0d 40 6b 56 00    	mov    ecx,DWORD PTR ds:0x566b40
  4645f0:	8b 15 18 8d 57 00    	mov    edx,DWORD PTR ds:0x578d18
  4645f6:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  4645fa:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  4645fe:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  464602:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  464606:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  46460a:	8b 0d 0c 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d0c
  464610:	89 6c 24 0c          	mov    DWORD PTR [esp+0xc],ebp
  464614:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  46461a:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  46461e:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  464622:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  464626:	a1 08 8d 57 00       	mov    eax,ds:0x578d08
  46462b:	89 4c 24 08          	mov    DWORD PTR [esp+0x8],ecx
  46462f:	d8 c1                	fadd   st,st(1)
  464631:	da 74 24 14          	fidiv  DWORD PTR [esp+0x14]
  464635:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  464639:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  46463d:	d9 5c 24 04          	fstp   DWORD PTR [esp+0x4]
  464641:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  464645:	d8 c1                	fadd   st,st(1)
  464647:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  46464b:	df 6c 24 08          	fild   QWORD PTR [esp+0x8]
  46464f:	d8 c1                	fadd   st,st(1)
  464651:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  464655:	dd d8                	fstp   st(0)
  464657:	39 2d 78 8d 57 00    	cmp    DWORD PTR ds:0x578d78,ebp
  46465d:	0f 84 02 01 00 00    	je     0x464765
  464663:	8b 0d 70 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d70
  464669:	53                   	push   ebx
  46466a:	8b 1d 68 8d 57 00    	mov    ebx,DWORD PTR ds:0x578d68
  464670:	56                   	push   esi
  464671:	8b 35 6c 8d 57 00    	mov    esi,DWORD PTR ds:0x578d6c
  464677:	57                   	push   edi
  464678:	3b de                	cmp    ebx,esi
  46467a:	73 04                	jae    0x464680
  46467c:	8b fb                	mov    edi,ebx
  46467e:	eb 10                	jmp    0x464690
  464680:	8b c3                	mov    eax,ebx
  464682:	8b fe                	mov    edi,esi
  464684:	2b c1                	sub    eax,ecx
  464686:	2b f9                	sub    edi,ecx
  464688:	33 d2                	xor    edx,edx
  46468a:	f7 f7                	div    edi
  46468c:	8b fa                	mov    edi,edx
  46468e:	03 f9                	add    edi,ecx
  464690:	8d 43 01             	lea    eax,[ebx+0x1]
  464693:	3b c6                	cmp    eax,esi
  464695:	73 04                	jae    0x46469b
  464697:	8b d0                	mov    edx,eax
  464699:	eb 0a                	jmp    0x4646a5
  46469b:	2b f1                	sub    esi,ecx
  46469d:	2b c1                	sub    eax,ecx
  46469f:	33 d2                	xor    edx,edx
  4646a1:	f7 f6                	div    esi
  4646a3:	03 d1                	add    edx,ecx
  4646a5:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  4646a9:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  4646ad:	89 6c 24 24          	mov    DWORD PTR [esp+0x24],ebp
  4646b1:	50                   	push   eax
  4646b2:	df 6c 24 24          	fild   QWORD PTR [esp+0x24]
  4646b6:	51                   	push   ecx
  4646b7:	89 7c 24 28          	mov    DWORD PTR [esp+0x28],edi
  4646bb:	89 6c 24 2c          	mov    DWORD PTR [esp+0x2c],ebp
  4646bf:	d9 1c 24             	fstp   DWORD PTR [esp]
  4646c2:	df 6c 24 28          	fild   QWORD PTR [esp+0x28]
  4646c6:	55                   	push   ebp
  4646c7:	51                   	push   ecx
  4646c8:	8d 4c 24 24          	lea    ecx,[esp+0x24]
  4646cc:	d9 1c 24             	fstp   DWORD PTR [esp]
  4646cf:	55                   	push   ebp
  4646d0:	51                   	push   ecx
  4646d1:	68 68 59 56 00       	push   0x565968
  4646d6:	e8 c0 e2 f9 ff       	call   0x40299b
  4646db:	66 8b 15 1e 8d 57 00 	mov    dx,WORD PTR ds:0x578d1e
  4646e2:	83 c4 1c             	add    esp,0x1c
  4646e5:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  4646e9:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  4646ef:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  4646f3:	66 89 54 24 20       	mov    WORD PTR [esp+0x20],dx
  4646f8:	5f                   	pop    edi
  4646f9:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
  4646fd:	5e                   	pop    esi
  4646fe:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  464704:	25 ff ff 00 00       	and    eax,0xffff
  464709:	5b                   	pop    ebx
  46470a:	c1 e8 03             	shr    eax,0x3
  46470d:	c1 e0 02             	shl    eax,0x2
