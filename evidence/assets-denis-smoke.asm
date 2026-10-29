
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004813d0 <.text+0x803d0>:
  4813d0:	83 ec 18             	sub    esp,0x18
  4813d3:	53                   	push   ebx
  4813d4:	56                   	push   esi
  4813d5:	8b 74 24 24          	mov    esi,DWORD PTR [esp+0x24]
  4813d9:	33 db                	xor    ebx,ebx
  4813db:	57                   	push   edi
  4813dc:	8b 7c 24 2c          	mov    edi,DWORD PTR [esp+0x2c]
  4813e0:	89 5e 48             	mov    DWORD PTR [esi+0x48],ebx
  4813e3:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  4813e9:	d8 27                	fsub   DWORD PTR [edi]
  4813eb:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  4813f1:	d8 67 04             	fsub   DWORD PTR [edi+0x4]
  4813f4:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  4813f8:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  4813fe:	d8 67 08             	fsub   DWORD PTR [edi+0x8]
  481401:	d9 54 24 20          	fst    DWORD PTR [esp+0x20]
  481405:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  481409:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48140d:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  481411:	de c1                	faddp  st(1),st
  481413:	d9 c1                	fld    st(1)
  481415:	d8 ca                	fmul   st,st(2)
  481417:	de c1                	faddp  st(1),st
  481419:	d9 fa                	fsqrt
  48141b:	dc 15 70 70 4c 00    	fcom   QWORD PTR ds:0x4c7070
  481421:	df e0                	fnstsw ax
  481423:	f6 c4 41             	test   ah,0x41
  481426:	75 2c                	jne    0x481454
  481428:	83 7f 40 0f          	cmp    DWORD PTR [edi+0x40],0xf
  48142c:	73 26                	jae    0x481454
  48142e:	83 7f 34 02          	cmp    DWORD PTR [edi+0x34],0x2
  481432:	74 10                	je     0x481444
  481434:	c7 46 44 80 80 80 00 	mov    DWORD PTR [esi+0x44],0x808080
  48143b:	8b 47 40             	mov    eax,DWORD PTR [edi+0x40]
  48143e:	40                   	inc    eax
  48143f:	89 47 40             	mov    DWORD PTR [edi+0x40],eax
  481442:	eb 23                	jmp    0x481467
  481444:	c7 46 44 10 10 10 00 	mov    DWORD PTR [esi+0x44],0x101010
  48144b:	8b 47 40             	mov    eax,DWORD PTR [edi+0x40]
  48144e:	40                   	inc    eax
  48144f:	89 47 40             	mov    DWORD PTR [edi+0x40],eax
  481452:	eb 13                	jmp    0x481467
  481454:	dc 15 80 72 4c 00    	fcom   QWORD PTR ds:0x4c7280
  48145a:	df e0                	fnstsw ax
  48145c:	f6 c4 40             	test   ah,0x40
  48145f:	74 03                	je     0x481464
  481461:	89 5f 40             	mov    DWORD PTR [edi+0x40],ebx
  481464:	89 5e 44             	mov    DWORD PTR [esi+0x44],ebx
  481467:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48146d:	df e0                	fnstsw ax
  48146f:	f6 c4 41             	test   ah,0x41
  481472:	75 1e                	jne    0x481492
  481474:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  48147a:	d9 c0                	fld    st(0)
  48147c:	de ca                	fmulp  st(2),st
  48147e:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  481482:	d8 c9                	fmul   st,st(1)
  481484:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  481488:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48148c:	d8 c9                	fmul   st,st(1)
  48148e:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  481492:	dd d8                	fstp   st(0)
  481494:	d8 0d 98 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a98
  48149a:	8b 0d 24 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d24
  4814a0:	8b c7                	mov    eax,edi
  4814a2:	c7 44 24 0c 00 00 20 	mov    DWORD PTR [esp+0xc],0xc1200000
  4814a9:	c1 
  4814aa:	c7 44 24 10 00 00 00 	mov    DWORD PTR [esp+0x10],0x0
  4814b1:	00 
  4814b2:	89 08                	mov    DWORD PTR [eax],ecx
  4814b4:	8b 15 28 8d 57 00    	mov    edx,DWORD PTR ds:0x578d28
  4814ba:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4814be:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  4814c2:	d8 0d 98 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a98
  4814c8:	89 50 04             	mov    DWORD PTR [eax+0x4],edx
  4814cb:	8b 0d 2c 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d2c
  4814d1:	c7 44 24 14 00 00 00 	mov    DWORD PTR [esp+0x14],0x0
  4814d8:	00 
  4814d9:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  4814dc:	8d 44 24 0c          	lea    eax,[esp+0xc]
  4814e0:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  4814e4:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  4814e8:	d8 0d 98 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a98
  4814ee:	8d 4c 24 0c          	lea    ecx,[esp+0xc]
  4814f2:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  4814f6:	d9 47 04             	fld    DWORD PTR [edi+0x4]
  4814f9:	d8 05 f4 74 4c 00    	fadd   DWORD PTR ds:0x4c74f4
  4814ff:	d9 5f 04             	fstp   DWORD PTR [edi+0x4]
  481502:	66 8b 15 1e 8d 57 00 	mov    dx,WORD PTR ds:0x578d1e
  481509:	52                   	push   edx
  48150a:	50                   	push   eax
  48150b:	51                   	push   ecx
  48150c:	e8 d7 1c f8 ff       	call   0x4031e8
  481511:	83 c4 0c             	add    esp,0xc
  481514:	e8 ad 02 f8 ff       	call   0x4017c6
  481519:	dc 0d 30 70 4c 00    	fmul   QWORD PTR ds:0x4c7030
  48151f:	d8 1d 94 7a 4c 00    	fcomp  DWORD PTR ds:0x4c7a94
  481525:	df e0                	fnstsw ax
  481527:	f6 c4 01             	test   ah,0x1
  48152a:	74 1b                	je     0x481547
  48152c:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  481530:	d8 07                	fadd   DWORD PTR [edi]
  481532:	d9 1f                	fstp   DWORD PTR [edi]
  481534:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  481538:	d8 47 04             	fadd   DWORD PTR [edi+0x4]
  48153b:	d9 5f 04             	fstp   DWORD PTR [edi+0x4]
  48153e:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  481542:	d8 47 08             	fadd   DWORD PTR [edi+0x8]
  481545:	eb 19                	jmp    0x481560
  481547:	d9 07                	fld    DWORD PTR [edi]
  481549:	d8 64 24 0c          	fsub   DWORD PTR [esp+0xc]
  48154d:	d9 1f                	fstp   DWORD PTR [edi]
  48154f:	d9 47 04             	fld    DWORD PTR [edi+0x4]
  481552:	d8 64 24 10          	fsub   DWORD PTR [esp+0x10]
  481556:	d9 5f 04             	fstp   DWORD PTR [edi+0x4]
  481559:	d9 47 08             	fld    DWORD PTR [edi+0x8]
  48155c:	d8 64 24 14          	fsub   DWORD PTR [esp+0x14]
  481560:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  481564:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  481568:	d9 5f 08             	fstp   DWORD PTR [edi+0x8]
  48156b:	55                   	push   ebp
  48156c:	8d 6e 0c             	lea    ebp,[esi+0xc]
  48156f:	8b d5                	mov    edx,ebp
  481571:	89 02                	mov    DWORD PTR [edx],eax
  481573:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
  481577:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  48157a:	89 42 08             	mov    DWORD PTR [edx+0x8],eax
  48157d:	d9 45 00             	fld    DWORD PTR [ebp+0x0]
  481580:	d8 0d 6c 73 4c 00    	fmul   DWORD PTR ds:0x4c736c
  481586:	d9 5d 00             	fstp   DWORD PTR [ebp+0x0]
  481589:	d9 45 04             	fld    DWORD PTR [ebp+0x4]
  48158c:	d8 0d 6c 73 4c 00    	fmul   DWORD PTR ds:0x4c736c
  481592:	d9 5d 04             	fstp   DWORD PTR [ebp+0x4]
  481595:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
  481598:	d8 0d 6c 73 4c 00    	fmul   DWORD PTR ds:0x4c736c
  48159e:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
  4815a1:	e8 20 02 f8 ff       	call   0x4017c6
  4815a6:	dc 05 48 72 4c 00    	fadd   QWORD PTR ds:0x4c7248
  4815ac:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  4815af:	8b 0f                	mov    ecx,DWORD PTR [edi]
  4815b1:	89 0e                	mov    DWORD PTR [esi],ecx
  4815b3:	8b 57 04             	mov    edx,DWORD PTR [edi+0x4]
  4815b6:	89 56 04             	mov    DWORD PTR [esi+0x4],edx
  4815b9:	8b 47 08             	mov    eax,DWORD PTR [edi+0x8]
  4815bc:	89 46 08             	mov    DWORD PTR [esi+0x8],eax
  4815bf:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  4815c2:	c7 46 1c cd cc 4c 3e 	mov    DWORD PTR [esi+0x1c],0x3e4ccccd
  4815c9:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  4815cc:	e8 f5 01 f8 ff       	call   0x4017c6
  4815d1:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  4815d7:	d8 05 84 7a 4c 00    	fadd   DWORD PTR ds:0x4c7a84
  4815dd:	e8 5e 1a 03 00       	call   0x4b3040
  4815e2:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  4815e5:	e8 dc 01 f8 ff       	call   0x4017c6
  4815ea:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  4815f0:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  4815f6:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  4815f9:	83 7f 34 02          	cmp    DWORD PTR [edi+0x34],0x2
  4815fd:	0f 85 ba 00 00 00    	jne    0x4816bd
  481603:	e8 be 01 f8 ff       	call   0x4017c6
  481608:	dc 0d 88 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a88
  48160e:	dc 05 e8 77 4c 00    	fadd   QWORD PTR ds:0x4c77e8
  481614:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  481617:	e8 aa 01 f8 ff       	call   0x4017c6
  48161c:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  481622:	d8 05 dc 71 4c 00    	fadd   DWORD PTR ds:0x4c71dc
  481628:	e8 13 1a 03 00       	call   0x4b3040
  48162d:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  481630:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  481637:	8d 54 24 10          	lea    edx,[esp+0x10]
  48163b:	51                   	push   ecx
  48163c:	8d 44 24 14          	lea    eax,[esp+0x14]
  481640:	52                   	push   edx
  481641:	50                   	push   eax
  481642:	c7 44 24 1c 00 00 00 	mov    DWORD PTR [esp+0x1c],0x0
  481649:	00 
  48164a:	c7 44 24 20 00 00 00 	mov    DWORD PTR [esp+0x20],0x0
  481651:	00 
  481652:	c7 44 24 24 00 00 00 	mov    DWORD PTR [esp+0x24],0x41000000
  481659:	41 
  48165a:	e8 89 1b f8 ff       	call   0x4031e8
  48165f:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  481663:	d8 06                	fadd   DWORD PTR [esi]
  481665:	83 c4 0c             	add    esp,0xc
  481668:	d9 1e                	fstp   DWORD PTR [esi]
  48166a:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48166e:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  481671:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  481674:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  481678:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  48167b:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  48167e:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  481682:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  481688:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  48168c:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  481690:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  481696:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
  48169a:	89 4d 00             	mov    DWORD PTR [ebp+0x0],ecx
  48169d:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4816a1:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  4816a5:	d8 0d 6c 75 4c 00    	fmul   DWORD PTR ds:0x4c756c
  4816ab:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  4816af:	89 55 04             	mov    DWORD PTR [ebp+0x4],edx
  4816b2:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4816b6:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  4816ba:	89 45 08             	mov    DWORD PTR [ebp+0x8],eax
  4816bd:	8b 15 24 8d 57 00    	mov    edx,DWORD PTR ds:0x578d24
  4816c3:	8b cf                	mov    ecx,edi
  4816c5:	5d                   	pop    ebp
  4816c6:	89 11                	mov    DWORD PTR [ecx],edx
  4816c8:	a1 28 8d 57 00       	mov    eax,ds:0x578d28
  4816cd:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  4816d0:	8b 15 2c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d2c
  4816d6:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  4816d9:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  4816dc:	83 f8 ff             	cmp    eax,0xffffffff
  4816df:	75 71                	jne    0x481752
  4816e1:	8b 47 34             	mov    eax,DWORD PTR [edi+0x34]
  4816e4:	3b c3                	cmp    eax,ebx
  4816e6:	bb 01 00 00 00       	mov    ebx,0x1
  4816eb:	75 2c                	jne    0x481719
  4816ed:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  4816f0:	a1 3c cc 58 00       	mov    eax,ds:0x58cc3c
  4816f5:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  4816f8:	50                   	push   eax
  4816f9:	51                   	push   ecx
  4816fa:	e8 7e 12 f8 ff       	call   0x40297d
  4816ff:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  481702:	83 c4 08             	add    esp,0x8
  481705:	c7 40 34 00 00 00 00 	mov    DWORD PTR [eax+0x34],0x0
  48170c:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48170f:	5f                   	pop    edi
  481710:	5e                   	pop    esi
  481711:	88 5a 3e             	mov    BYTE PTR [edx+0x3e],bl
  481714:	5b                   	pop    ebx
  481715:	83 c4 18             	add    esp,0x18
  481718:	c3                   	ret
  481719:	3b c3                	cmp    eax,ebx
  48171b:	75 0a                	jne    0x481727
  48171d:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  481720:	a1 68 c8 4d 00       	mov    eax,ds:0x4dc868
  481725:	eb ce                	jmp    0x4816f5
  481727:	83 f8 02             	cmp    eax,0x2
  48172a:	75 26                	jne    0x481752
  48172c:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  48172f:	a1 6c c8 4d 00       	mov    eax,ds:0x4dc86c
  481734:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  481737:	50                   	push   eax
  481738:	51                   	push   ecx
  481739:	e8 3f 12 f8 ff       	call   0x40297d
  48173e:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  481741:	c7 40 34 00 00 00 00 	mov    DWORD PTR [eax+0x34],0x0
  481748:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48174b:	83 c4 08             	add    esp,0x8
  48174e:	c6 42 3e 02          	mov    BYTE PTR [edx+0x3e],0x2
  481752:	5f                   	pop    edi
  481753:	5e                   	pop    esi
  481754:	5b                   	pop    ebx
  481755:	83 c4 18             	add    esp,0x18
  481758:	c3                   	ret
  481759:	90                   	nop
  48175a:	90                   	nop
  48175b:	90                   	nop
  48175c:	90                   	nop
  48175d:	90                   	nop
  48175e:	90                   	nop
  48175f:	90                   	nop
  481760:	cc                   	int3
  481761:	cc                   	int3
  481762:	cc                   	int3
  481763:	cc                   	int3
  481764:	cc                   	int3
  481765:	cc                   	int3
  481766:	cc                   	int3
  481767:	cc                   	int3
  481768:	cc                   	int3
  481769:	cc                   	int3
  48176a:	cc                   	int3
  48176b:	cc                   	int3
  48176c:	cc                   	int3
  48176d:	cc                   	int3
  48176e:	cc                   	int3
  48176f:	cc                   	int3
  481770:	cc                   	int3
  481771:	cc                   	int3
  481772:	cc                   	int3
  481773:	cc                   	int3
  481774:	cc                   	int3
  481775:	cc                   	int3
  481776:	cc                   	int3
  481777:	cc                   	int3
  481778:	cc                   	int3
  481779:	cc                   	int3
  48177a:	cc                   	int3
  48177b:	cc                   	int3
  48177c:	cc                   	int3
  48177d:	cc                   	int3
  48177e:	cc                   	int3
  48177f:	cc                   	int3
  481780:	cc                   	int3
  481781:	cc                   	int3
  481782:	cc                   	int3
  481783:	cc                   	int3
  481784:	cc                   	int3
  481785:	cc                   	int3
  481786:	cc                   	int3
  481787:	cc                   	int3
  481788:	cc                   	int3
  481789:	cc                   	int3
  48178a:	cc                   	int3
  48178b:	cc                   	int3
  48178c:	cc                   	int3
  48178d:	cc                   	int3
  48178e:	cc                   	int3
  48178f:	cc                   	int3
  481790:	cc                   	int3
  481791:	cc                   	int3
  481792:	cc                   	int3
  481793:	cc                   	int3
  481794:	cc                   	int3
  481795:	cc                   	int3
  481796:	cc                   	int3
  481797:	cc                   	int3
  481798:	cc                   	int3
  481799:	cc                   	int3
  48179a:	cc                   	int3
  48179b:	cc                   	int3
  48179c:	cc                   	int3
  48179d:	cc                   	int3
  48179e:	cc                   	int3
  48179f:	cc                   	int3
  4817a0:	cc                   	int3
  4817a1:	cc                   	int3
  4817a2:	cc                   	int3
  4817a3:	cc                   	int3
  4817a4:	cc                   	int3
  4817a5:	cc                   	int3
  4817a6:	cc                   	int3
  4817a7:	cc                   	int3
  4817a8:	cc                   	int3
  4817a9:	cc                   	int3
  4817aa:	cc                   	int3
  4817ab:	cc                   	int3
  4817ac:	cc                   	int3
  4817ad:	cc                   	int3
  4817ae:	cc                   	int3
  4817af:	cc                   	int3
  4817b0:	cc                   	int3
  4817b1:	cc                   	int3
  4817b2:	cc                   	int3
  4817b3:	cc                   	int3
  4817b4:	cc                   	int3
  4817b5:	cc                   	int3
  4817b6:	cc                   	int3
  4817b7:	cc                   	int3
  4817b8:	cc                   	int3
  4817b9:	cc                   	int3
  4817ba:	cc                   	int3
  4817bb:	cc                   	int3
  4817bc:	cc                   	int3
  4817bd:	cc                   	int3
  4817be:	cc                   	int3
  4817bf:	cc                   	int3
  4817c0:	cc                   	int3
  4817c1:	cc                   	int3
  4817c2:	cc                   	int3
  4817c3:	cc                   	int3
  4817c4:	cc                   	int3
  4817c5:	cc                   	int3
  4817c6:	cc                   	int3
  4817c7:	cc                   	int3
  4817c8:	cc                   	int3
  4817c9:	cc                   	int3
  4817ca:	cc                   	int3
  4817cb:	cc                   	int3
  4817cc:	cc                   	int3
  4817cd:	cc                   	int3
  4817ce:	cc                   	int3
  4817cf:	cc                   	int3
  4817d0:	cc                   	int3
  4817d1:	cc                   	int3
  4817d2:	cc                   	int3
  4817d3:	cc                   	int3
  4817d4:	cc                   	int3
  4817d5:	cc                   	int3
  4817d6:	cc                   	int3
  4817d7:	cc                   	int3
  4817d8:	cc                   	int3
  4817d9:	cc                   	int3
  4817da:	cc                   	int3
  4817db:	cc                   	int3
  4817dc:	cc                   	int3
  4817dd:	cc                   	int3
  4817de:	cc                   	int3
  4817df:	cc                   	int3
  4817e0:	cc                   	int3
  4817e1:	cc                   	int3
  4817e2:	cc                   	int3
  4817e3:	cc                   	int3
  4817e4:	cc                   	int3
  4817e5:	cc                   	int3
  4817e6:	cc                   	int3
  4817e7:	cc                   	int3
  4817e8:	cc                   	int3
  4817e9:	cc                   	int3
  4817ea:	cc                   	int3
  4817eb:	cc                   	int3
  4817ec:	cc                   	int3
  4817ed:	cc                   	int3
  4817ee:	cc                   	int3
  4817ef:	cc                   	int3
  4817f0:	cc                   	int3
  4817f1:	cc                   	int3
  4817f2:	cc                   	int3
  4817f3:	cc                   	int3
  4817f4:	cc                   	int3
  4817f5:	cc                   	int3
  4817f6:	cc                   	int3
  4817f7:	cc                   	int3
  4817f8:	cc                   	int3
  4817f9:	cc                   	int3
  4817fa:	cc                   	int3
  4817fb:	cc                   	int3
  4817fc:	cc                   	int3
  4817fd:	cc                   	int3
  4817fe:	cc                   	int3
  4817ff:	cc                   	int3
  481800:	cc                   	int3
  481801:	cc                   	int3
  481802:	cc                   	int3
  481803:	cc                   	int3
  481804:	cc                   	int3
  481805:	cc                   	int3
  481806:	cc                   	int3
  481807:	cc                   	int3
  481808:	cc                   	int3
  481809:	cc                   	int3
  48180a:	cc                   	int3
  48180b:	cc                   	int3
  48180c:	cc                   	int3
  48180d:	cc                   	int3
  48180e:	cc                   	int3
  48180f:	cc                   	int3
  481810:	cc                   	int3
  481811:	cc                   	int3
  481812:	cc                   	int3
  481813:	cc                   	int3
  481814:	cc                   	int3
  481815:	cc                   	int3
  481816:	cc                   	int3
  481817:	cc                   	int3
  481818:	cc                   	int3
  481819:	cc                   	int3
  48181a:	cc                   	int3
  48181b:	cc                   	int3
  48181c:	cc                   	int3
  48181d:	cc                   	int3
  48181e:	cc                   	int3
  48181f:	cc                   	int3
  481820:	cc                   	int3
  481821:	cc                   	int3
  481822:	cc                   	int3
  481823:	cc                   	int3
  481824:	cc                   	int3
  481825:	cc                   	int3
  481826:	cc                   	int3
  481827:	cc                   	int3
  481828:	cc                   	int3
  481829:	cc                   	int3
  48182a:	cc                   	int3
  48182b:	cc                   	int3
  48182c:	cc                   	int3
  48182d:	cc                   	int3
  48182e:	cc                   	int3
  48182f:	cc                   	int3
  481830:	cc                   	int3
  481831:	cc                   	int3
  481832:	cc                   	int3
  481833:	cc                   	int3
  481834:	cc                   	int3
  481835:	cc                   	int3
  481836:	cc                   	int3
  481837:	cc                   	int3
  481838:	cc                   	int3
  481839:	cc                   	int3
  48183a:	cc                   	int3
  48183b:	cc                   	int3
  48183c:	cc                   	int3
  48183d:	cc                   	int3
  48183e:	cc                   	int3
  48183f:	cc                   	int3
  481840:	cc                   	int3
  481841:	cc                   	int3
  481842:	cc                   	int3
  481843:	cc                   	int3
  481844:	cc                   	int3
  481845:	cc                   	int3
  481846:	cc                   	int3
  481847:	cc                   	int3
  481848:	cc                   	int3
  481849:	cc                   	int3
  48184a:	cc                   	int3
  48184b:	cc                   	int3
  48184c:	cc                   	int3
  48184d:	cc                   	int3
  48184e:	cc                   	int3
  48184f:	cc                   	int3
  481850:	83 ec 10             	sub    esp,0x10
  481853:	55                   	push   ebp
  481854:	56                   	push   esi
  481855:	8b 74 24 1c          	mov    esi,DWORD PTR [esp+0x1c]
  481859:	33 ed                	xor    ebp,ebp
  48185b:	57                   	push   edi
  48185c:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  481862:	8b 06                	mov    eax,DWORD PTR [esi]
  481864:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  481867:	42                   	inc    edx
  481868:	3b c1                	cmp    eax,ecx
  48186a:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  481870:	7d 31                	jge    0x4818a3
  481872:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  481878:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  48187e:	3b ca                	cmp    ecx,edx
  481880:	7e 21                	jle    0x4818a3
  481882:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  481885:	8d 04 40             	lea    eax,[eax+eax*2]
  481888:	c1 e0 05             	shl    eax,0x5
  48188b:	8d 56 1c             	lea    edx,[esi+0x1c]
  48188e:	03 c7                	add    eax,edi
  481890:	52                   	push   edx
  481891:	50                   	push   eax
  481892:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  481895:	8b 06                	mov    eax,DWORD PTR [esi]
  481897:	83 c4 08             	add    esp,0x8
  48189a:	40                   	inc    eax
  48189b:	89 ae 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebp
  4818a1:	89 06                	mov    DWORD PTR [esi],eax
  4818a3:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  4818a9:	8b 06                	mov    eax,DWORD PTR [esi]
  4818ab:	41                   	inc    ecx
  4818ac:	3b c5                	cmp    eax,ebp
  4818ae:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  4818b4:	89 6c 24 0c          	mov    DWORD PTR [esp+0xc],ebp
  4818b8:	0f 86 58 01 00 00    	jbe    0x481a16
  4818be:	53                   	push   ebx
  4818bf:	33 ff                	xor    edi,edi
  4818c1:	eb 02                	jmp    0x4818c5
  4818c3:	33 ed                	xor    ebp,ebp
  4818c5:	8b 5e 14             	mov    ebx,DWORD PTR [esi+0x14]
  4818c8:	8b c7                	mov    eax,edi
  4818ca:	03 c3                	add    eax,ebx
  4818cc:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4818cf:	d8 00                	fadd   DWORD PTR [eax]
  4818d1:	d9 18                	fstp   DWORD PTR [eax]
  4818d3:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4818d6:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  4818d9:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  4818dc:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4818df:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  4818e2:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  4818e5:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4818e8:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  4818eb:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  4818ee:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4818f1:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  4818f4:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  4818f7:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4818fa:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  4818fd:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  481900:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  481903:	42                   	inc    edx
  481904:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  481907:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48190a:	8b 54 0f 48          	mov    edx,DWORD PTR [edi+ecx*1+0x48]
  48190e:	8d 04 0f             	lea    eax,[edi+ecx*1]
  481911:	8b 4c 0f 4c          	mov    ecx,DWORD PTR [edi+ecx*1+0x4c]
  481915:	3b d1                	cmp    edx,ecx
  481917:	7e 0b                	jle    0x481924
  481919:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  48191c:	51                   	push   ecx
  48191d:	50                   	push   eax
  48191e:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  481921:	83 c4 08             	add    esp,0x8
  481924:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  481927:	db 44 17 48          	fild   DWORD PTR [edi+edx*1+0x48]
  48192b:	8d 0c 17             	lea    ecx,[edi+edx*1]
  48192e:	8b c1                	mov    eax,ecx
  481930:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  481934:	db 41 4c             	fild   DWORD PTR [ecx+0x4c]
  481937:	8b 10                	mov    edx,DWORD PTR [eax]
  481939:	d8 7c 24 24          	fdivr  DWORD PTR [esp+0x24]
  48193d:	8b 58 04             	mov    ebx,DWORD PTR [eax+0x4]
  481940:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  481943:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  481947:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48194d:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  481953:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  481959:	df e0                	fnstsw ax
  48195b:	f6 c4 01             	test   ah,0x1
  48195e:	74 08                	je     0x481968
  481960:	dd d8                	fstp   st(0)
  481962:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  481968:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  48196c:	d8 49 3c             	fmul   DWORD PTR [ecx+0x3c]
  48196f:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  481972:	d8 0d 64 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a64
  481978:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48197e:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  481981:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  481984:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  481987:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  48198b:	89 28                	mov    DWORD PTR [eax],ebp
  48198d:	89 68 04             	mov    DWORD PTR [eax+0x4],ebp
  481990:	89 68 08             	mov    DWORD PTR [eax+0x8],ebp
  481993:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  481996:	03 c7                	add    eax,edi
  481998:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  48199b:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48199e:	83 e1 7f             	and    ecx,0x7f
  4819a1:	8d 68 0c             	lea    ebp,[eax+0xc]
  4819a4:	c1 e1 09             	shl    ecx,0x9
  4819a7:	89 55 00             	mov    DWORD PTR [ebp+0x0],edx
  4819aa:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  4819ae:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  4819b2:	89 5d 04             	mov    DWORD PTR [ebp+0x4],ebx
  4819b5:	89 55 08             	mov    DWORD PTR [ebp+0x8],edx
  4819b8:	33 d2                	xor    edx,edx
  4819ba:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  4819c0:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  4819c4:	0f 94 c1             	sete   cl
  4819c7:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  4819cb:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  4819ce:	80 e1 01             	and    cl,0x1
  4819d1:	80 e2 ef             	and    dl,0xef
  4819d4:	c0 e1 04             	shl    cl,0x4
  4819d7:	0a ca                	or     cl,dl
  4819d9:	80 c9 0c             	or     cl,0xc
  4819dc:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  4819df:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4819e2:	8b 6c 07 44          	mov    ebp,DWORD PTR [edi+eax*1+0x44]
  4819e6:	8d 1c 07             	lea    ebx,[edi+eax*1]
  4819e9:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  4819ef:	e8 4c 16 03 00       	call   0x4b3040
  4819f4:	8b 4b 54             	mov    ecx,DWORD PTR [ebx+0x54]
  4819f7:	83 c7 60             	add    edi,0x60
  4819fa:	c1 e0 18             	shl    eax,0x18
  4819fd:	0b e8                	or     ebp,eax
  4819ff:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  481a03:	89 69 34             	mov    DWORD PTR [ecx+0x34],ebp
  481a06:	8b 0e                	mov    ecx,DWORD PTR [esi]
  481a08:	40                   	inc    eax
  481a09:	3b c1                	cmp    eax,ecx
  481a0b:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  481a0f:	0f 82 ae fe ff ff    	jb     0x4818c3
  481a15:	5b                   	pop    ebx
  481a16:	5f                   	pop    edi
  481a17:	5e                   	pop    esi
  481a18:	5d                   	pop    ebp
  481a19:	83 c4 10             	add    esp,0x10
  481a1c:	c3                   	ret
  481a1d:	90                   	nop
  481a1e:	90                   	nop
  481a1f:	90                   	nop
  481a20:	cc                   	int3
  481a21:	cc                   	int3
  481a22:	cc                   	int3
  481a23:	cc                   	int3
  481a24:	cc                   	int3
  481a25:	cc                   	int3
  481a26:	cc                   	int3
  481a27:	cc                   	int3
  481a28:	cc                   	int3
  481a29:	cc                   	int3
  481a2a:	cc                   	int3
  481a2b:	cc                   	int3
  481a2c:	cc                   	int3
  481a2d:	cc                   	int3
  481a2e:	cc                   	int3
  481a2f:	cc                   	int3
  481a30:	cc                   	int3
  481a31:	cc                   	int3
  481a32:	cc                   	int3
  481a33:	cc                   	int3
  481a34:	cc                   	int3
  481a35:	cc                   	int3
  481a36:	cc                   	int3
  481a37:	cc                   	int3
  481a38:	cc                   	int3
  481a39:	cc                   	int3
  481a3a:	cc                   	int3
  481a3b:	cc                   	int3
  481a3c:	cc                   	int3
  481a3d:	cc                   	int3
  481a3e:	cc                   	int3
  481a3f:	cc                   	int3
  481a40:	cc                   	int3
  481a41:	cc                   	int3
  481a42:	cc                   	int3
  481a43:	cc                   	int3
  481a44:	cc                   	int3
  481a45:	cc                   	int3
  481a46:	cc                   	int3
  481a47:	cc                   	int3
  481a48:	cc                   	int3
  481a49:	cc                   	int3
  481a4a:	cc                   	int3
  481a4b:	cc                   	int3
  481a4c:	cc                   	int3
  481a4d:	cc                   	int3
  481a4e:	cc                   	int3
  481a4f:	cc                   	int3
  481a50:	cc                   	int3
  481a51:	cc                   	int3
  481a52:	cc                   	int3
  481a53:	cc                   	int3
  481a54:	cc                   	int3
  481a55:	cc                   	int3
  481a56:	cc                   	int3
  481a57:	cc                   	int3
  481a58:	cc                   	int3
  481a59:	cc                   	int3
  481a5a:	cc                   	int3
  481a5b:	cc                   	int3
  481a5c:	cc                   	int3
  481a5d:	cc                   	int3
  481a5e:	cc                   	int3
  481a5f:	cc                   	int3
  481a60:	cc                   	int3
  481a61:	cc                   	int3
  481a62:	cc                   	int3
  481a63:	cc                   	int3
  481a64:	cc                   	int3
  481a65:	cc                   	int3
  481a66:	cc                   	int3
  481a67:	cc                   	int3
  481a68:	cc                   	int3
  481a69:	cc                   	int3
  481a6a:	cc                   	int3
  481a6b:	cc                   	int3
  481a6c:	cc                   	int3
  481a6d:	cc                   	int3
  481a6e:	cc                   	int3
  481a6f:	cc                   	int3
  481a70:	cc                   	int3
  481a71:	cc                   	int3
  481a72:	cc                   	int3
  481a73:	cc                   	int3
  481a74:	cc                   	int3
  481a75:	cc                   	int3
  481a76:	cc                   	int3
  481a77:	cc                   	int3
  481a78:	cc                   	int3
  481a79:	cc                   	int3
  481a7a:	cc                   	int3
  481a7b:	cc                   	int3
  481a7c:	cc                   	int3
  481a7d:	cc                   	int3
  481a7e:	cc                   	int3
  481a7f:	cc                   	int3
  481a80:	cc                   	int3
  481a81:	cc                   	int3
  481a82:	cc                   	int3
  481a83:	cc                   	int3
  481a84:	cc                   	int3
  481a85:	cc                   	int3
  481a86:	cc                   	int3
  481a87:	cc                   	int3
  481a88:	cc                   	int3
  481a89:	cc                   	int3
  481a8a:	cc                   	int3
  481a8b:	cc                   	int3
  481a8c:	cc                   	int3
  481a8d:	cc                   	int3
  481a8e:	cc                   	int3
  481a8f:	cc                   	int3
  481a90:	cc                   	int3
  481a91:	cc                   	int3
  481a92:	cc                   	int3
  481a93:	cc                   	int3
  481a94:	cc                   	int3
  481a95:	cc                   	int3
  481a96:	cc                   	int3
  481a97:	cc                   	int3
  481a98:	cc                   	int3
  481a99:	cc                   	int3
  481a9a:	cc                   	int3
  481a9b:	cc                   	int3
  481a9c:	cc                   	int3
  481a9d:	cc                   	int3
  481a9e:	cc                   	int3
  481a9f:	cc                   	int3
  481aa0:	83 ec 0c             	sub    esp,0xc
  481aa3:	33 c9                	xor    ecx,ecx
  481aa5:	b8 c0 d5 58 00       	mov    eax,0x58d5c0
  481aaa:	53                   	push   ebx
  481aab:	55                   	push   ebp
  481aac:	56                   	push   esi
  481aad:	57                   	push   edi
  481aae:	83 38 00             	cmp    DWORD PTR [eax],0x0
  481ab1:	0f 84 d6 00 00 00    	je     0x481b8d
  481ab7:	05 e0 00 00 00       	add    eax,0xe0
  481abc:	41                   	inc    ecx
  481abd:	3d c0 95 5a 00       	cmp    eax,0x5a95c0
  481ac2:	7c ea                	jl     0x481aae
  481ac4:	68 24 df 4d 00       	push   0x4ddf24
  481ac9:	e8 16 07 f8 ff       	call   0x4021e4
  481ace:	83 c4 04             	add    esp,0x4
  481ad1:	83 cd ff             	or     ebp,0xffffffff
  481ad4:	6a 00                	push   0x0
  481ad6:	6a 00                	push   0x0
  481ad8:	6a 00                	push   0x0
  481ada:	6a 0a                	push   0xa
  481adc:	68 ac 18 40 00       	push   0x4018ac
  481ae1:	68 c4 19 40 00       	push   0x4019c4
  481ae6:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  481aed:	83 ec 68             	sub    esp,0x68
  481af0:	2b dd                	sub    ebx,ebp
  481af2:	b9 1a 00 00 00       	mov    ecx,0x1a
  481af7:	8d b4 24 a0 00 00 00 	lea    esi,[esp+0xa0]
  481afe:	8b fc                	mov    edi,esp
  481b00:	c1 e3 05             	shl    ebx,0x5
  481b03:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  481b05:	6a 02                	push   0x2
  481b07:	8d 8b a8 d5 58 00    	lea    ecx,[ebx+0x58d5a8]
  481b0d:	6a 0a                	push   0xa
  481b0f:	51                   	push   ecx
  481b10:	c7 83 38 d6 58 00 03 	mov    DWORD PTR [ebx+0x58d638],0x3
  481b17:	00 00 00 
  481b1a:	e8 b5 f8 f7 ff       	call   0x4013d4
  481b1f:	8b 8b 10 d6 58 00    	mov    ecx,DWORD PTR [ebx+0x58d610]
  481b25:	8d 94 24 ac 00 00 00 	lea    edx,[esp+0xac]
  481b2c:	8d 84 24 9c 00 00 00 	lea    eax,[esp+0x9c]
  481b33:	52                   	push   edx
  481b34:	50                   	push   eax
  481b35:	51                   	push   ecx
  481b36:	c7 84 24 a8 00 00 00 	mov    DWORD PTR [esp+0xa8],0xc7800880
  481b3d:	80 08 80 c7 
  481b41:	c7 84 24 ac 00 00 00 	mov    DWORD PTR [esp+0xac],0xc7800880
  481b48:	80 08 80 c7 
  481b4c:	c7 84 24 b0 00 00 00 	mov    DWORD PTR [esp+0xb0],0xc7800880
  481b53:	80 08 80 c7 
  481b57:	c7 84 24 b8 00 00 00 	mov    DWORD PTR [esp+0xb8],0x47800880
  481b5e:	80 08 80 47 
  481b62:	c7 84 24 bc 00 00 00 	mov    DWORD PTR [esp+0xbc],0x47800880
  481b69:	80 08 80 47 
  481b6d:	c7 84 24 c0 00 00 00 	mov    DWORD PTR [esp+0xc0],0x47800880
  481b74:	80 08 80 47 
  481b78:	e8 7d f5 f7 ff       	call   0x4010fa
  481b7d:	81 c4 98 00 00 00    	add    esp,0x98
  481b83:	8b c5                	mov    eax,ebp
  481b85:	5f                   	pop    edi
  481b86:	5e                   	pop    esi
  481b87:	5d                   	pop    ebp
  481b88:	5b                   	pop    ebx
  481b89:	83 c4 0c             	add    esp,0xc
  481b8c:	c3                   	ret
  481b8d:	8d 04 cd 00 00 00 00 	lea    eax,[ecx*8+0x0]
  481b94:	2b c1                	sub    eax,ecx
  481b96:	c1 e0 05             	shl    eax,0x5
  481b99:	c7 80 c0 d5 58 00 01 	mov    DWORD PTR [eax+0x58d5c0],0x1
  481ba0:	00 00 00 
  481ba3:	89 88 34 d6 58 00    	mov    DWORD PTR [eax+0x58d634],ecx
  481ba9:	3b 0d 7c b2 5a 00    	cmp    ecx,DWORD PTR ds:0x5ab27c
  481baf:	7e 06                	jle    0x481bb7
  481bb1:	89 0d 7c b2 5a 00    	mov    DWORD PTR ds:0x5ab27c,ecx
  481bb7:	66 0f be 05 b0 95 5a 	movsx  ax,BYTE PTR ds:0x5a95b0
  481bbe:	00 
  481bbf:	66 89 04 4d d0 cc 58 	mov    WORD PTR [ecx*2+0x58ccd0],ax
  481bc6:	00 
  481bc7:	8b e9                	mov    ebp,ecx
  481bc9:	e9 06 ff ff ff       	jmp    0x481ad4
  481bce:	90                   	nop
  481bcf:	90                   	nop
