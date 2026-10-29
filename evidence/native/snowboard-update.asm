
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048c4d0 <.text+0x8b4d0>:
  48c4d0:	83 ec 24             	sub    esp,0x24
  48c4d3:	53                   	push   ebx
  48c4d4:	55                   	push   ebp
  48c4d5:	56                   	push   esi
  48c4d6:	57                   	push   edi
  48c4d7:	e8 9b 65 f7 ff       	call   0x402a77
  48c4dc:	8b 74 24 38          	mov    esi,DWORD PTR [esp+0x38]
  48c4e0:	a1 a4 b2 5a 00       	mov    eax,ds:0x5ab2a4
  48c4e5:	33 db                	xor    ebx,ebx
  48c4e7:	bd 28 00 00 00       	mov    ebp,0x28
  48c4ec:	3b c3                	cmp    eax,ebx
  48c4ee:	8d 7e 1c             	lea    edi,[esi+0x1c]
  48c4f1:	75 33                	jne    0x48c526
  48c4f3:	39 1d a0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a0,ebx
  48c4f9:	74 2b                	je     0x48c526
  48c4fb:	39 1d b0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2b0,ebx
  48c501:	75 23                	jne    0x48c526
  48c503:	53                   	push   ebx
  48c504:	53                   	push   ebx
  48c505:	53                   	push   ebx
  48c506:	53                   	push   ebx
  48c507:	53                   	push   ebx
  48c508:	6a 01                	push   0x1
  48c50a:	68 ac e1 4d 00       	push   0x4de1ac
  48c50f:	e8 d2 64 f7 ff       	call   0x4029e6
  48c514:	83 c4 08             	add    esp,0x8
  48c517:	50                   	push   eax
  48c518:	e8 c3 51 f7 ff       	call   0x4016e0
  48c51d:	83 c4 18             	add    esp,0x18
  48c520:	89 2d b0 b2 5a 00    	mov    DWORD PTR ds:0x5ab2b0,ebp
  48c526:	db 05 b8 b2 5a 00    	fild   DWORD PTR ds:0x5ab2b8
  48c52c:	d9 e1                	fabs
  48c52e:	dc 1d c0 71 4c 00    	fcomp  QWORD PTR ds:0x4c71c0
  48c534:	df e0                	fnstsw ax
  48c536:	f6 c4 41             	test   ah,0x41
  48c539:	75 37                	jne    0x48c572
  48c53b:	39 1d c4 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2c4,ebx
  48c541:	75 2f                	jne    0x48c572
  48c543:	39 1d a0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a0,ebx
  48c549:	75 27                	jne    0x48c572
  48c54b:	53                   	push   ebx
  48c54c:	53                   	push   ebx
  48c54d:	53                   	push   ebx
  48c54e:	53                   	push   ebx
  48c54f:	53                   	push   ebx
  48c550:	6a 01                	push   0x1
  48c552:	68 9c e1 4d 00       	push   0x4de19c
  48c557:	e8 8a 64 f7 ff       	call   0x4029e6
  48c55c:	83 c4 08             	add    esp,0x8
  48c55f:	50                   	push   eax
  48c560:	e8 7b 51 f7 ff       	call   0x4016e0
  48c565:	83 c4 18             	add    esp,0x18
  48c568:	c7 05 c4 b2 5a 00 50 	mov    DWORD PTR ds:0x5ab2c4,0x50
  48c56f:	00 00 00 
  48c572:	39 1d a4 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a4,ebx
  48c578:	74 3b                	je     0x48c5b5
  48c57a:	39 1d a0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a0,ebx
  48c580:	75 33                	jne    0x48c5b5
  48c582:	39 1d b4 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2b4,ebx
  48c588:	75 2b                	jne    0x48c5b5
  48c58a:	39 1d b0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2b0,ebx
  48c590:	75 23                	jne    0x48c5b5
  48c592:	53                   	push   ebx
  48c593:	53                   	push   ebx
  48c594:	53                   	push   ebx
  48c595:	53                   	push   ebx
  48c596:	53                   	push   ebx
  48c597:	6a 01                	push   0x1
  48c599:	68 7c e1 4d 00       	push   0x4de17c
  48c59e:	e8 43 64 f7 ff       	call   0x4029e6
  48c5a3:	83 c4 08             	add    esp,0x8
  48c5a6:	50                   	push   eax
  48c5a7:	e8 34 51 f7 ff       	call   0x4016e0
  48c5ac:	83 c4 18             	add    esp,0x18
  48c5af:	89 2d b4 b2 5a 00    	mov    DWORD PTR ds:0x5ab2b4,ebp
  48c5b5:	d9 05 84 b2 5a 00    	fld    DWORD PTR ds:0x5ab284
  48c5bb:	dc 0d 70 74 4c 00    	fmul   QWORD PTR ds:0x4c7470
  48c5c1:	d9 54 24 38          	fst    DWORD PTR [esp+0x38]
  48c5c5:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  48c5cb:	df e0                	fnstsw ax
  48c5cd:	f6 c4 01             	test   ah,0x1
  48c5d0:	74 08                	je     0x48c5da
  48c5d2:	c7 44 24 38 00 00 00 	mov    DWORD PTR [esp+0x38],0x0
  48c5d9:	00 
  48c5da:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48c5de:	dc 1d 70 70 4c 00    	fcomp  QWORD PTR ds:0x4c7070
  48c5e4:	df e0                	fnstsw ax
  48c5e6:	f6 c4 41             	test   ah,0x41
  48c5e9:	75 08                	jne    0x48c5f3
  48c5eb:	c7 44 24 38 00 00 80 	mov    DWORD PTR [esp+0x38],0x3f800000
  48c5f2:	3f 
  48c5f3:	8b 06                	mov    eax,DWORD PTR [esi]
  48c5f5:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  48c5f8:	3b c1                	cmp    eax,ecx
  48c5fa:	7d 29                	jge    0x48c625
  48c5fc:	83 be 94 00 00 00 02 	cmp    DWORD PTR [esi+0x94],0x2
  48c603:	7e 20                	jle    0x48c625
  48c605:	8d 04 40             	lea    eax,[eax+eax*2]
  48c608:	57                   	push   edi
  48c609:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  48c60c:	c1 e0 05             	shl    eax,0x5
  48c60f:	03 c7                	add    eax,edi
  48c611:	50                   	push   eax
  48c612:	e8 69 56 f7 ff       	call   0x401c80
  48c617:	8b 06                	mov    eax,DWORD PTR [esi]
  48c619:	83 c4 08             	add    esp,0x8
  48c61c:	40                   	inc    eax
  48c61d:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  48c623:	89 06                	mov    DWORD PTR [esi],eax
  48c625:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  48c62b:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  48c631:	8b 06                	mov    eax,DWORD PTR [esi]
  48c633:	42                   	inc    edx
  48c634:	41                   	inc    ecx
  48c635:	83 f8 01             	cmp    eax,0x1
  48c638:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  48c63e:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  48c644:	c7 44 24 10 01 00 00 	mov    DWORD PTR [esp+0x10],0x1
  48c64b:	00 
  48c64c:	0f 8e e7 01 00 00    	jle    0x48c839
  48c652:	bf 60 00 00 00       	mov    edi,0x60
  48c657:	eb 02                	jmp    0x48c65b
  48c659:	33 db                	xor    ebx,ebx
  48c65b:	8b 6e 14             	mov    ebp,DWORD PTR [esi+0x14]
  48c65e:	8b c7                	mov    eax,edi
  48c660:	03 c5                	add    eax,ebp
  48c662:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48c665:	d8 00                	fadd   DWORD PTR [eax]
  48c667:	d9 18                	fstp   DWORD PTR [eax]
  48c669:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48c66c:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  48c66f:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  48c672:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48c675:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  48c678:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  48c67b:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48c67e:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  48c681:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  48c684:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48c687:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  48c68a:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  48c68d:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48c690:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  48c693:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  48c696:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  48c699:	42                   	inc    edx
  48c69a:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  48c69d:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48c6a0:	8b 54 0f 48          	mov    edx,DWORD PTR [edi+ecx*1+0x48]
  48c6a4:	8d 04 0f             	lea    eax,[edi+ecx*1]
  48c6a7:	8b 4c 0f 4c          	mov    ecx,DWORD PTR [edi+ecx*1+0x4c]
  48c6ab:	3b d1                	cmp    edx,ecx
  48c6ad:	7e 0d                	jle    0x48c6bc
  48c6af:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  48c6b2:	51                   	push   ecx
  48c6b3:	50                   	push   eax
  48c6b4:	e8 c7 55 f7 ff       	call   0x401c80
  48c6b9:	83 c4 08             	add    esp,0x8
  48c6bc:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48c6bf:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  48c6c5:	8d 0c 07             	lea    ecx,[edi+eax*1]
  48c6c8:	8b d1                	mov    edx,ecx
  48c6ca:	8b 02                	mov    eax,DWORD PTR [edx]
  48c6cc:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  48c6d0:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  48c6d4:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
  48c6d7:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  48c6db:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  48c6de:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48c6e2:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48c6e6:	d8 05 28 8d 57 00    	fadd   DWORD PTR ds:0x578d28
  48c6ec:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  48c6f0:	8b 51 48             	mov    edx,DWORD PTR [ecx+0x48]
  48c6f3:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  48c6f7:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48c6fb:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  48c6ff:	d8 05 2c 8d 57 00    	fadd   DWORD PTR ds:0x578d2c
  48c705:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  48c709:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  48c70d:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  48c710:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48c716:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48c71c:	dc 0d 40 74 4c 00    	fmul   QWORD PTR ds:0x4c7440
  48c722:	d8 15 ac 73 4c 00    	fcom   DWORD PTR ds:0x4c73ac
  48c728:	df e0                	fnstsw ax
  48c72a:	f6 c4 41             	test   ah,0x41
  48c72d:	75 0a                	jne    0x48c739
  48c72f:	dd d8                	fstp   st(0)
  48c731:	d9 05 ac 73 4c 00    	fld    DWORD PTR ds:0x4c73ac
  48c737:	eb 15                	jmp    0x48c74e
  48c739:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48c73f:	df e0                	fnstsw ax
  48c741:	f6 c4 01             	test   ah,0x1
  48c744:	74 08                	je     0x48c74e
  48c746:	dd d8                	fstp   st(0)
  48c748:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48c74e:	8d 04 52             	lea    eax,[edx+edx*2]
  48c751:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  48c755:	a1 a0 b2 5a 00       	mov    eax,ds:0x5ab2a0
  48c75a:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  48c75e:	3b c3                	cmp    eax,ebx
  48c760:	d8 41 3c             	fadd   DWORD PTR [ecx+0x3c]
  48c763:	74 16                	je     0x48c77b
  48c765:	dd d8                	fstp   st(0)
  48c767:	dd d8                	fstp   st(0)
  48c769:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48c76f:	c7 44 24 18 00 00 00 	mov    DWORD PTR [esp+0x18],0x0
  48c776:	00 
  48c777:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48c77b:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  48c77e:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  48c784:	df e0                	fnstsw ax
  48c786:	f6 c4 40             	test   ah,0x40
  48c789:	74 08                	je     0x48c793
  48c78b:	dd d8                	fstp   st(0)
  48c78d:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48c793:	dc 0d c8 7c 4c 00    	fmul   QWORD PTR ds:0x4c7cc8
  48c799:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  48c79c:	8b 6c 24 1c          	mov    ebp,DWORD PTR [esp+0x1c]
  48c7a0:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  48c7a3:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  48c7a6:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48c7a9:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  48c7ad:	89 18                	mov    DWORD PTR [eax],ebx
  48c7af:	89 58 04             	mov    DWORD PTR [eax+0x4],ebx
  48c7b2:	89 58 08             	mov    DWORD PTR [eax+0x8],ebx
  48c7b5:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48c7b8:	8b 4c 17 48          	mov    ecx,DWORD PTR [edi+edx*1+0x48]
  48c7bc:	8d 04 17             	lea    eax,[edi+edx*1]
  48c7bf:	c1 e1 08             	shl    ecx,0x8
  48c7c2:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48c7c5:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  48c7cb:	8d 50 0c             	lea    edx,[eax+0xc]
  48c7ce:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  48c7d2:	0f 94 c1             	sete   cl
  48c7d5:	89 2a                	mov    DWORD PTR [edx],ebp
  48c7d7:	8b 6c 24 20          	mov    ebp,DWORD PTR [esp+0x20]
  48c7db:	80 e1 01             	and    cl,0x1
  48c7de:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  48c7e2:	89 6a 04             	mov    DWORD PTR [edx+0x4],ebp
  48c7e5:	8b 6c 24 24          	mov    ebp,DWORD PTR [esp+0x24]
  48c7e9:	c0 e1 04             	shl    cl,0x4
  48c7ec:	89 6a 08             	mov    DWORD PTR [edx+0x8],ebp
  48c7ef:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  48c7f2:	80 e2 ef             	and    dl,0xef
  48c7f5:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  48c7f9:	0a ca                	or     cl,dl
  48c7fb:	80 c9 0c             	or     cl,0xc
  48c7fe:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  48c801:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48c804:	8b 6c 07 44          	mov    ebp,DWORD PTR [edi+eax*1+0x44]
  48c808:	8d 1c 07             	lea    ebx,[edi+eax*1]
  48c80b:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  48c811:	e8 2a 68 02 00       	call   0x4b3040
  48c816:	8b 4b 54             	mov    ecx,DWORD PTR [ebx+0x54]
  48c819:	83 c7 60             	add    edi,0x60
  48c81c:	c1 e0 18             	shl    eax,0x18
  48c81f:	0b e8                	or     ebp,eax
  48c821:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  48c825:	89 69 34             	mov    DWORD PTR [ecx+0x34],ebp
  48c828:	8b 0e                	mov    ecx,DWORD PTR [esi]
  48c82a:	40                   	inc    eax
  48c82b:	3b c1                	cmp    eax,ecx
  48c82d:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  48c831:	0f 8c 22 fe ff ff    	jl     0x48c659
  48c837:	33 db                	xor    ebx,ebx
  48c839:	a1 50 c8 4d 00       	mov    eax,ds:0x4dc850
  48c83e:	83 f8 ff             	cmp    eax,0xffffffff
  48c841:	0f 84 80 00 00 00    	je     0x48c8c7
  48c847:	39 1d a0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a0,ebx
  48c84d:	74 10                	je     0x48c85f
  48c84f:	33 d2                	xor    edx,edx
  48c851:	89 54 24 28          	mov    DWORD PTR [esp+0x28],edx
  48c855:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  48c859:	89 54 24 30          	mov    DWORD PTR [esp+0x30],edx
  48c85d:	eb 1e                	jmp    0x48c87d
  48c85f:	8b 0d 24 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d24
  48c865:	8b 15 28 8d 57 00    	mov    edx,DWORD PTR ds:0x578d28
  48c86b:	89 4c 24 28          	mov    DWORD PTR [esp+0x28],ecx
  48c86f:	8b 0d 2c 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d2c
  48c875:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  48c879:	89 4c 24 30          	mov    DWORD PTR [esp+0x30],ecx
  48c87d:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  48c881:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48c887:	53                   	push   ebx
  48c888:	68 00 00 80 44       	push   0x44800000
  48c88d:	8d 54 24 30          	lea    edx,[esp+0x30]
  48c891:	68 00 00 80 44       	push   0x44800000
  48c896:	52                   	push   edx
  48c897:	50                   	push   eax
  48c898:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  48c89c:	e8 ec 5a f7 ff       	call   0x40238d
  48c8a1:	d9 44 24 4c          	fld    DWORD PTR [esp+0x4c]
  48c8a5:	dc 0d 00 74 4c 00    	fmul   QWORD PTR ds:0x4c7400
  48c8ab:	a1 50 c8 4d 00       	mov    eax,ds:0x4dc850
  48c8b0:	83 c4 14             	add    esp,0x14
  48c8b3:	dc 05 40 74 4c 00    	fadd   QWORD PTR ds:0x4c7440
  48c8b9:	53                   	push   ebx
  48c8ba:	51                   	push   ecx
  48c8bb:	d9 1c 24             	fstp   DWORD PTR [esp]
  48c8be:	50                   	push   eax
  48c8bf:	e8 d5 4e f7 ff       	call   0x401799
  48c8c4:	83 c4 0c             	add    esp,0xc
  48c8c7:	8b 3d a0 b2 5a 00    	mov    edi,DWORD PTR ds:0x5ab2a0
  48c8cd:	33 c9                	xor    ecx,ecx
  48c8cf:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48c8d3:	dc 2d 40 77 4c 00    	fsubr  QWORD PTR ds:0x4c7740
  48c8d9:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48c8dc:	3b fb                	cmp    edi,ebx
  48c8de:	0f 94 c1             	sete   cl
  48c8e1:	8b 42 54             	mov    eax,DWORD PTR [edx+0x54]
  48c8e4:	51                   	push   ecx
  48c8e5:	68 cd cc 4c 3f       	push   0x3f4ccccd
  48c8ea:	53                   	push   ebx
  48c8eb:	51                   	push   ecx
  48c8ec:	d9 1c 24             	fstp   DWORD PTR [esp]
  48c8ef:	68 24 8d 57 00       	push   0x578d24
  48c8f4:	50                   	push   eax
  48c8f5:	e8 af 66 f7 ff       	call   0x402fa9
  48c8fa:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  48c900:	83 c4 18             	add    esp,0x18
  48c903:	8d 14 8d a6 ff ff ff 	lea    edx,[ecx*4-0x5a]
  48c90a:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  48c90e:	db 44 24 38          	fild   DWORD PTR [esp+0x38]
  48c912:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48c918:	df e0                	fnstsw ax
  48c91a:	f6 c4 01             	test   ah,0x1
  48c91d:	75 40                	jne    0x48c95f
  48c91f:	d8 15 ac 73 4c 00    	fcom   DWORD PTR ds:0x4c73ac
  48c925:	df e0                	fnstsw ax
  48c927:	f6 c4 41             	test   ah,0x41
  48c92a:	74 1f                	je     0x48c94b
  48c92c:	d8 1d 34 71 4c 00    	fcomp  DWORD PTR ds:0x4c7134
  48c932:	df e0                	fnstsw ax
  48c934:	f6 c4 41             	test   ah,0x41
  48c937:	75 28                	jne    0x48c961
  48c939:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48c93c:	5f                   	pop    edi
  48c93d:	5e                   	pop    esi
  48c93e:	5d                   	pop    ebp
  48c93f:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48c942:	5b                   	pop    ebx
  48c943:	80 48 21 01          	or     BYTE PTR [eax+0x21],0x1
  48c947:	83 c4 24             	add    esp,0x24
  48c94a:	c3                   	ret
  48c94b:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48c94e:	5f                   	pop    edi
  48c94f:	5e                   	pop    esi
  48c950:	5d                   	pop    ebp
  48c951:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48c954:	5b                   	pop    ebx
  48c955:	dd d8                	fstp   st(0)
  48c957:	80 48 21 01          	or     BYTE PTR [eax+0x21],0x1
  48c95b:	83 c4 24             	add    esp,0x24
  48c95e:	c3                   	ret
  48c95f:	dd d8                	fstp   st(0)
  48c961:	5f                   	pop    edi
  48c962:	5e                   	pop    esi
  48c963:	5d                   	pop    ebp
  48c964:	5b                   	pop    ebx
  48c965:	83 c4 24             	add    esp,0x24
  48c968:	c3                   	ret
  48c969:	90                   	nop
  48c96a:	90                   	nop
  48c96b:	90                   	nop
  48c96c:	90                   	nop
  48c96d:	90                   	nop
  48c96e:	90                   	nop
  48c96f:	90                   	nop
  48c970:	cc                   	int3
  48c971:	cc                   	int3
  48c972:	cc                   	int3
  48c973:	cc                   	int3
  48c974:	cc                   	int3
  48c975:	cc                   	int3
  48c976:	cc                   	int3
  48c977:	cc                   	int3
  48c978:	cc                   	int3
  48c979:	cc                   	int3
  48c97a:	cc                   	int3
  48c97b:	cc                   	int3
  48c97c:	cc                   	int3
  48c97d:	cc                   	int3
  48c97e:	cc                   	int3
  48c97f:	cc                   	int3
  48c980:	cc                   	int3
  48c981:	cc                   	int3
  48c982:	cc                   	int3
  48c983:	cc                   	int3
  48c984:	cc                   	int3
  48c985:	cc                   	int3
  48c986:	cc                   	int3
  48c987:	cc                   	int3
  48c988:	cc                   	int3
  48c989:	cc                   	int3
  48c98a:	cc                   	int3
  48c98b:	cc                   	int3
  48c98c:	cc                   	int3
  48c98d:	cc                   	int3
  48c98e:	cc                   	int3
  48c98f:	cc                   	int3
  48c990:	cc                   	int3
  48c991:	cc                   	int3
  48c992:	cc                   	int3
  48c993:	cc                   	int3
  48c994:	cc                   	int3
  48c995:	cc                   	int3
  48c996:	cc                   	int3
  48c997:	cc                   	int3
  48c998:	cc                   	int3
  48c999:	cc                   	int3
  48c99a:	cc                   	int3
  48c99b:	cc                   	int3
  48c99c:	cc                   	int3
  48c99d:	cc                   	int3
  48c99e:	cc                   	int3
  48c99f:	cc                   	int3
  48c9a0:	cc                   	int3
  48c9a1:	cc                   	int3
  48c9a2:	cc                   	int3
  48c9a3:	cc                   	int3
  48c9a4:	cc                   	int3
  48c9a5:	cc                   	int3
  48c9a6:	cc                   	int3
  48c9a7:	cc                   	int3
  48c9a8:	cc                   	int3
  48c9a9:	cc                   	int3
  48c9aa:	cc                   	int3
  48c9ab:	cc                   	int3
  48c9ac:	cc                   	int3
  48c9ad:	cc                   	int3
  48c9ae:	cc                   	int3
  48c9af:	cc                   	int3
  48c9b0:	cc                   	int3
  48c9b1:	cc                   	int3
  48c9b2:	cc                   	int3
  48c9b3:	cc                   	int3
  48c9b4:	cc                   	int3
  48c9b5:	cc                   	int3
  48c9b6:	cc                   	int3
  48c9b7:	cc                   	int3
  48c9b8:	cc                   	int3
  48c9b9:	cc                   	int3
  48c9ba:	cc                   	int3
  48c9bb:	cc                   	int3
  48c9bc:	cc                   	int3
  48c9bd:	cc                   	int3
  48c9be:	cc                   	int3
  48c9bf:	cc                   	int3
  48c9c0:	cc                   	int3
  48c9c1:	cc                   	int3
  48c9c2:	cc                   	int3
  48c9c3:	cc                   	int3
  48c9c4:	cc                   	int3
  48c9c5:	cc                   	int3
  48c9c6:	cc                   	int3
  48c9c7:	cc                   	int3
  48c9c8:	cc                   	int3
  48c9c9:	cc                   	int3
  48c9ca:	cc                   	int3
  48c9cb:	cc                   	int3
  48c9cc:	cc                   	int3
  48c9cd:	cc                   	int3
  48c9ce:	cc                   	int3
  48c9cf:	cc                   	int3
  48c9d0:	cc                   	int3
  48c9d1:	cc                   	int3
  48c9d2:	cc                   	int3
  48c9d3:	cc                   	int3
  48c9d4:	cc                   	int3
  48c9d5:	cc                   	int3
  48c9d6:	cc                   	int3
  48c9d7:	cc                   	int3
  48c9d8:	cc                   	int3
  48c9d9:	cc                   	int3
  48c9da:	cc                   	int3
  48c9db:	cc                   	int3
  48c9dc:	cc                   	int3
  48c9dd:	cc                   	int3
  48c9de:	cc                   	int3
  48c9df:	cc                   	int3
  48c9e0:	cc                   	int3
  48c9e1:	cc                   	int3
  48c9e2:	cc                   	int3
  48c9e3:	cc                   	int3
  48c9e4:	cc                   	int3
  48c9e5:	cc                   	int3
  48c9e6:	cc                   	int3
  48c9e7:	cc                   	int3
  48c9e8:	cc                   	int3
  48c9e9:	cc                   	int3
  48c9ea:	cc                   	int3
  48c9eb:	cc                   	int3
  48c9ec:	cc                   	int3
  48c9ed:	cc                   	int3
  48c9ee:	cc                   	int3
  48c9ef:	cc                   	int3
  48c9f0:	cc                   	int3
  48c9f1:	cc                   	int3
  48c9f2:	cc                   	int3
  48c9f3:	cc                   	int3
  48c9f4:	cc                   	int3
  48c9f5:	cc                   	int3
  48c9f6:	cc                   	int3
  48c9f7:	cc                   	int3
  48c9f8:	cc                   	int3
  48c9f9:	cc                   	int3
  48c9fa:	cc                   	int3
  48c9fb:	cc                   	int3
  48c9fc:	cc                   	int3
  48c9fd:	cc                   	int3
  48c9fe:	cc                   	int3
  48c9ff:	cc                   	int3
  48ca00:	cc                   	int3
  48ca01:	cc                   	int3
  48ca02:	cc                   	int3
  48ca03:	cc                   	int3
  48ca04:	cc                   	int3
  48ca05:	cc                   	int3
  48ca06:	cc                   	int3
  48ca07:	cc                   	int3
  48ca08:	cc                   	int3
  48ca09:	cc                   	int3
  48ca0a:	cc                   	int3
  48ca0b:	cc                   	int3
  48ca0c:	cc                   	int3
  48ca0d:	cc                   	int3
  48ca0e:	cc                   	int3
  48ca0f:	cc                   	int3
  48ca10:	cc                   	int3
  48ca11:	cc                   	int3
  48ca12:	cc                   	int3
  48ca13:	cc                   	int3
  48ca14:	cc                   	int3
  48ca15:	cc                   	int3
  48ca16:	cc                   	int3
  48ca17:	cc                   	int3
  48ca18:	cc                   	int3
  48ca19:	cc                   	int3
  48ca1a:	cc                   	int3
  48ca1b:	cc                   	int3
  48ca1c:	cc                   	int3
  48ca1d:	cc                   	int3
  48ca1e:	cc                   	int3
  48ca1f:	cc                   	int3
  48ca20:	cc                   	int3
  48ca21:	cc                   	int3
  48ca22:	cc                   	int3
  48ca23:	cc                   	int3
  48ca24:	cc                   	int3
  48ca25:	cc                   	int3
  48ca26:	cc                   	int3
  48ca27:	cc                   	int3
  48ca28:	cc                   	int3
  48ca29:	cc                   	int3
  48ca2a:	cc                   	int3
  48ca2b:	cc                   	int3
  48ca2c:	cc                   	int3
  48ca2d:	cc                   	int3
  48ca2e:	cc                   	int3
  48ca2f:	cc                   	int3
  48ca30:	cc                   	int3
  48ca31:	cc                   	int3
  48ca32:	cc                   	int3
  48ca33:	cc                   	int3
  48ca34:	cc                   	int3
  48ca35:	cc                   	int3
  48ca36:	cc                   	int3
  48ca37:	cc                   	int3
  48ca38:	cc                   	int3
  48ca39:	cc                   	int3
  48ca3a:	cc                   	int3
  48ca3b:	cc                   	int3
  48ca3c:	cc                   	int3
  48ca3d:	cc                   	int3
  48ca3e:	cc                   	int3
  48ca3f:	cc                   	int3
  48ca40:	cc                   	int3
  48ca41:	cc                   	int3
  48ca42:	cc                   	int3
  48ca43:	cc                   	int3
  48ca44:	cc                   	int3
  48ca45:	cc                   	int3
  48ca46:	cc                   	int3
  48ca47:	cc                   	int3
  48ca48:	cc                   	int3
  48ca49:	cc                   	int3
  48ca4a:	cc                   	int3
  48ca4b:	cc                   	int3
  48ca4c:	cc                   	int3
  48ca4d:	cc                   	int3
  48ca4e:	cc                   	int3
  48ca4f:	cc                   	int3
  48ca50:	cc                   	int3
  48ca51:	cc                   	int3
  48ca52:	cc                   	int3
  48ca53:	cc                   	int3
  48ca54:	cc                   	int3
  48ca55:	cc                   	int3
  48ca56:	cc                   	int3
  48ca57:	cc                   	int3
  48ca58:	cc                   	int3
  48ca59:	cc                   	int3
  48ca5a:	cc                   	int3
  48ca5b:	cc                   	int3
  48ca5c:	cc                   	int3
  48ca5d:	cc                   	int3
  48ca5e:	cc                   	int3
  48ca5f:	cc                   	int3
  48ca60:	cc                   	int3
  48ca61:	cc                   	int3
  48ca62:	cc                   	int3
  48ca63:	cc                   	int3
  48ca64:	cc                   	int3
  48ca65:	cc                   	int3
  48ca66:	cc                   	int3
  48ca67:	cc                   	int3
  48ca68:	cc                   	int3
  48ca69:	cc                   	int3
  48ca6a:	cc                   	int3
  48ca6b:	cc                   	int3
  48ca6c:	cc                   	int3
  48ca6d:	cc                   	int3
  48ca6e:	cc                   	int3
  48ca6f:	cc                   	int3
  48ca70:	cc                   	int3
  48ca71:	cc                   	int3
  48ca72:	cc                   	int3
  48ca73:	cc                   	int3
  48ca74:	cc                   	int3
  48ca75:	cc                   	int3
  48ca76:	cc                   	int3
  48ca77:	cc                   	int3
  48ca78:	cc                   	int3
  48ca79:	cc                   	int3
  48ca7a:	cc                   	int3
  48ca7b:	cc                   	int3
  48ca7c:	cc                   	int3
  48ca7d:	cc                   	int3
  48ca7e:	cc                   	int3
  48ca7f:	cc                   	int3
  48ca80:	cc                   	int3
  48ca81:	cc                   	int3
  48ca82:	cc                   	int3
  48ca83:	cc                   	int3
  48ca84:	cc                   	int3
  48ca85:	cc                   	int3
  48ca86:	cc                   	int3
  48ca87:	cc                   	int3
  48ca88:	cc                   	int3
  48ca89:	cc                   	int3
  48ca8a:	cc                   	int3
  48ca8b:	cc                   	int3
  48ca8c:	cc                   	int3
  48ca8d:	cc                   	int3
  48ca8e:	cc                   	int3
  48ca8f:	cc                   	int3
  48ca90:	cc                   	int3
  48ca91:	cc                   	int3
  48ca92:	cc                   	int3
  48ca93:	cc                   	int3
  48ca94:	cc                   	int3
  48ca95:	cc                   	int3
  48ca96:	cc                   	int3
  48ca97:	cc                   	int3
  48ca98:	cc                   	int3
  48ca99:	cc                   	int3
  48ca9a:	cc                   	int3
  48ca9b:	cc                   	int3
  48ca9c:	cc                   	int3
  48ca9d:	cc                   	int3
  48ca9e:	cc                   	int3
  48ca9f:	cc                   	int3
