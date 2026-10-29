
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0045f4b0 <.text+0x5e4b0>:
  45f4b0:	83 ec 4c             	sub    esp,0x4c
  45f4b3:	a1 14 59 56 00       	mov    eax,ds:0x565914
  45f4b8:	8b 0d ac 60 56 00    	mov    ecx,DWORD PTR ds:0x5660ac
  45f4be:	56                   	push   esi
  45f4bf:	89 44 24 0c          	mov    DWORD PTR [esp+0xc],eax
  45f4c3:	8a 81 98 8c 57 00    	mov    al,BYTE PTR [ecx+0x578c98]
  45f4c9:	57                   	push   edi
  45f4ca:	33 ff                	xor    edi,edi
  45f4cc:	a8 01                	test   al,0x1
  45f4ce:	89 7c 24 0c          	mov    DWORD PTR [esp+0xc],edi
  45f4d2:	89 3d 34 6a 56 00    	mov    DWORD PTR ds:0x566a34,edi
  45f4d8:	74 3d                	je     0x45f517
  45f4da:	33 d2                	xor    edx,edx
  45f4dc:	33 c0                	xor    eax,eax
  45f4de:	89 15 88 60 56 00    	mov    DWORD PTR ds:0x566088,edx
  45f4e4:	a3 64 6c 56 00       	mov    ds:0x566c64,eax
  45f4e9:	89 15 8c 60 56 00    	mov    DWORD PTR ds:0x56608c,edx
  45f4ef:	a3 68 6c 56 00       	mov    ds:0x566c68,eax
  45f4f4:	89 15 90 60 56 00    	mov    DWORD PTR ds:0x566090,edx
  45f4fa:	89 3d 14 59 56 00    	mov    DWORD PTR ds:0x565914,edi
  45f500:	89 3d 5c 6c 56 00    	mov    DWORD PTR ds:0x566c5c,edi
  45f506:	5f                   	pop    edi
  45f507:	89 15 94 60 56 00    	mov    DWORD PTR ds:0x566094,edx
  45f50d:	a3 6c 6c 56 00       	mov    ds:0x566c6c,eax
  45f512:	5e                   	pop    esi
  45f513:	83 c4 4c             	add    esp,0x4c
  45f516:	c3                   	ret
  45f517:	a1 30 62 56 00       	mov    eax,ds:0x566230
  45f51c:	3b c7                	cmp    eax,edi
  45f51e:	a1 c0 61 56 00       	mov    eax,ds:0x5661c0
  45f523:	74 65                	je     0x45f58a
  45f525:	83 f8 02             	cmp    eax,0x2
  45f528:	75 14                	jne    0x45f53e
  45f52a:	8b 0d e0 8d 57 00    	mov    ecx,DWORD PTR ds:0x578de0
  45f530:	8b 91 9c 01 00 00    	mov    edx,DWORD PTR [ecx+0x19c]
  45f536:	d9 82 2c 03 00 00    	fld    DWORD PTR [edx+0x32c]
  45f53c:	eb 06                	jmp    0x45f544
  45f53e:	d9 05 30 6a 56 00    	fld    DWORD PTR ds:0x566a30
  45f544:	39 3d 08 59 56 00    	cmp    DWORD PTR ds:0x565908,edi
  45f54a:	74 15                	je     0x45f561
  45f54c:	8b 0d 5c 6c 56 00    	mov    ecx,DWORD PTR ds:0x566c5c
  45f552:	d9 e0                	fchs
  45f554:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  45f558:	41                   	inc    ecx
  45f559:	89 0d 5c 6c 56 00    	mov    DWORD PTR ds:0x566c5c,ecx
  45f55f:	eb 37                	jmp    0x45f598
  45f561:	d9 05 c4 5a 56 00    	fld    DWORD PTR ds:0x565ac4
  45f567:	8b 0d c4 5a 56 00    	mov    ecx,DWORD PTR ds:0x565ac4
  45f56d:	d8 e1                	fsub   st,st(1)
  45f56f:	89 4c 24 08          	mov    DWORD PTR [esp+0x8],ecx
  45f573:	8b 0d 5c 6c 56 00    	mov    ecx,DWORD PTR ds:0x566c5c
  45f579:	41                   	inc    ecx
  45f57a:	89 0d 5c 6c 56 00    	mov    DWORD PTR ds:0x566c5c,ecx
  45f580:	d9 1d c4 5a 56 00    	fstp   DWORD PTR ds:0x565ac4
  45f586:	dd d8                	fstp   st(0)
  45f588:	eb 0e                	jmp    0x45f598
  45f58a:	c7 44 24 08 00 00 00 	mov    DWORD PTR [esp+0x8],0x0
  45f591:	00 
  45f592:	89 3d 5c 6c 56 00    	mov    DWORD PTR ds:0x566c5c,edi
  45f598:	8b 0d 9c 60 56 00    	mov    ecx,DWORD PTR ds:0x56609c
  45f59e:	8b 15 a0 60 56 00    	mov    edx,DWORD PTR ds:0x5660a0
  45f5a4:	f7 d9                	neg    ecx
  45f5a6:	1b c9                	sbb    ecx,ecx
  45f5a8:	53                   	push   ebx
  45f5a9:	23 ca                	and    ecx,edx
  45f5ab:	8b 15 24 8d 57 00    	mov    edx,DWORD PTR ds:0x578d24
  45f5b1:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  45f5b5:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  45f5bb:	89 4c 24 28          	mov    DWORD PTR [esp+0x28],ecx
  45f5bf:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  45f5c3:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  45f5c7:	d8 25 e8 8d 57 00    	fsub   DWORD PTR ds:0x578de8
  45f5cd:	8b 15 2c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d2c
  45f5d3:	55                   	push   ebp
  45f5d4:	89 54 24 30          	mov    DWORD PTR [esp+0x30],edx
  45f5d8:	83 cb ff             	or     ebx,0xffffffff
  45f5db:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  45f5df:	8b 0d 2c 5a 56 00    	mov    ecx,DWORD PTR ds:0x565a2c
  45f5e5:	83 e8 02             	sub    eax,0x2
  45f5e8:	f7 d8                	neg    eax
  45f5ea:	1b c0                	sbb    eax,eax
  45f5ec:	24 f1                	and    al,0xf1
  45f5ee:	83 c0 10             	add    eax,0x10
  45f5f1:	3b cf                	cmp    ecx,edi
  45f5f3:	74 03                	je     0x45f5f8
  45f5f5:	83 09 08             	or     DWORD PTR [ecx],0x8
  45f5f8:	0c 08                	or     al,0x8
  45f5fa:	68 00 00 48 42       	push   0x42480000
  45f5ff:	50                   	push   eax
  45f600:	8d 44 24 30          	lea    eax,[esp+0x30]
  45f604:	68 88 60 56 00       	push   0x566088
  45f609:	50                   	push   eax
  45f60a:	e8 ed 1d fa ff       	call   0x4013fc
  45f60f:	d9 05 e8 8d 57 00    	fld    DWORD PTR ds:0x578de8
  45f615:	d8 44 24 3c          	fadd   DWORD PTR [esp+0x3c]
  45f619:	a3 7c 6c 56 00       	mov    ds:0x566c7c,eax
  45f61e:	a1 2c 5a 56 00       	mov    eax,ds:0x565a2c
  45f623:	83 c4 10             	add    esp,0x10
  45f626:	3b c7                	cmp    eax,edi
  45f628:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  45f62c:	74 03                	je     0x45f631
  45f62e:	83 20 f7             	and    DWORD PTR [eax],0xfffffff7
  45f631:	39 3d 7c 6c 56 00    	cmp    DWORD PTR ds:0x566c7c,edi
  45f637:	0f 84 46 01 00 00    	je     0x45f783
  45f63d:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  45f641:	a1 98 60 56 00       	mov    eax,ds:0x566098
  45f646:	89 0d 64 6b 56 00    	mov    DWORD PTR ds:0x566b64,ecx
  45f64c:	66 8b 50 18          	mov    dx,WORD PTR [eax+0x18]
  45f650:	c1 ea 0d             	shr    edx,0xd
  45f653:	83 e2 01             	and    edx,0x1
  45f656:	89 15 2c 62 56 00    	mov    DWORD PTR ds:0x56622c,edx
  45f65c:	8a 48 18             	mov    cl,BYTE PTR [eax+0x18]
  45f65f:	c1 e9 02             	shr    ecx,0x2
  45f662:	83 e1 0f             	and    ecx,0xf
  45f665:	8b 15 bc 68 56 00    	mov    edx,DWORD PTR ds:0x5668bc
  45f66b:	8b f1                	mov    esi,ecx
  45f66d:	89 35 14 59 56 00    	mov    DWORD PTR ds:0x565914,esi
  45f673:	66 8b 68 18          	mov    bp,WORD PTR [eax+0x18]
  45f677:	a1 c0 61 56 00       	mov    eax,ds:0x5661c0
  45f67c:	89 15 6c 5a 56 00    	mov    DWORD PTR ds:0x565a6c,edx
  45f682:	c1 ed 0c             	shr    ebp,0xc
  45f685:	83 e5 01             	and    ebp,0x1
  45f688:	83 f8 02             	cmp    eax,0x2
  45f68b:	a1 a0 60 56 00       	mov    eax,ds:0x5660a0
  45f690:	75 26                	jne    0x45f6b8
  45f692:	39 3d 98 61 56 00    	cmp    DWORD PTR ds:0x566198,edi
  45f698:	74 1e                	je     0x45f6b8
  45f69a:	83 fe 03             	cmp    esi,0x3
  45f69d:	74 19                	je     0x45f6b8
  45f69f:	83 fe 02             	cmp    esi,0x2
  45f6a2:	74 14                	je     0x45f6b8
  45f6a4:	3b c7                	cmp    eax,edi
  45f6a6:	74 10                	je     0x45f6b8
  45f6a8:	8b 48 34             	mov    ecx,DWORD PTR [eax+0x34]
  45f6ab:	f6 c5 40             	test   ch,0x40
  45f6ae:	75 08                	jne    0x45f6b8
  45f6b0:	c7 44 24 14 01 00 00 	mov    DWORD PTR [esp+0x14],0x1
  45f6b7:	00 
  45f6b8:	83 fe 07             	cmp    esi,0x7
  45f6bb:	75 74                	jne    0x45f731
  45f6bd:	39 74 24 18          	cmp    DWORD PTR [esp+0x18],esi
  45f6c1:	75 12                	jne    0x45f6d5
  45f6c3:	a1 3c 7d 55 00       	mov    eax,ds:0x557d3c
  45f6c8:	8b 15 58 5d 56 00    	mov    edx,DWORD PTR ds:0x565d58
  45f6ce:	2b c2                	sub    eax,edx
  45f6d0:	83 f8 1f             	cmp    eax,0x1f
  45f6d3:	76 5c                	jbe    0x45f731
  45f6d5:	8b 0d 24 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d24
  45f6db:	8b 15 28 8d 57 00    	mov    edx,DWORD PTR ds:0x578d28
  45f6e1:	a1 2c 8d 57 00       	mov    eax,ds:0x578d2c
  45f6e6:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
  45f6ea:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  45f6ee:	68 00 00 16 43       	push   0x43160000
  45f6f3:	8d 4c 24 44          	lea    ecx,[esp+0x44]
  45f6f7:	57                   	push   edi
  45f6f8:	8d 54 24 3c          	lea    edx,[esp+0x3c]
  45f6fc:	51                   	push   ecx
  45f6fd:	52                   	push   edx
  45f6fe:	89 44 24 4c          	mov    DWORD PTR [esp+0x4c],eax
  45f702:	e8 f5 1c fa ff       	call   0x4013fc
  45f707:	83 c4 10             	add    esp,0x10
  45f70a:	85 c0                	test   eax,eax
  45f70c:	74 19                	je     0x45f727
  45f70e:	8b 44 24 50          	mov    eax,DWORD PTR [esp+0x50]
  45f712:	8a 48 18             	mov    cl,BYTE PTR [eax+0x18]
  45f715:	80 e1 3c             	and    cl,0x3c
  45f718:	80 f9 18             	cmp    cl,0x18
  45f71b:	75 0a                	jne    0x45f727
  45f71d:	8b 54 24 38          	mov    edx,DWORD PTR [esp+0x38]
  45f721:	89 15 7c 6a 56 00    	mov    DWORD PTR ds:0x566a7c,edx
  45f727:	a1 3c 7d 55 00       	mov    eax,ds:0x557d3c
  45f72c:	a3 58 5d 56 00       	mov    ds:0x565d58,eax
  45f731:	39 3d 40 6b 56 00    	cmp    DWORD PTR ds:0x566b40,edi
  45f737:	0f 85 a6 02 00 00    	jne    0x45f9e3
  45f73d:	8d 4c 24 1c          	lea    ecx,[esp+0x1c]
  45f741:	68 24 8d 57 00       	push   0x578d24
  45f746:	51                   	push   ecx
  45f747:	e8 1b 2a fa ff       	call   0x402167
  45f74c:	83 c4 08             	add    esp,0x8
  45f74f:	85 c0                	test   eax,eax
  45f751:	74 25                	je     0x45f778
  45f753:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f759:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  45f75d:	dc 25 d0 77 4c 00    	fsub   QWORD PTR ds:0x4c77d0
  45f763:	de d9                	fcompp
  45f765:	df e0                	fnstsw ax
  45f767:	f6 c4 41             	test   ah,0x41
  45f76a:	75 0c                	jne    0x45f778
  45f76c:	83 05 84 8d 57 00 04 	add    DWORD PTR ds:0x578d84,0x4
  45f773:	e9 6b 02 00 00       	jmp    0x45f9e3
  45f778:	89 3d 84 8d 57 00    	mov    DWORD PTR ds:0x578d84,edi
  45f77e:	e9 60 02 00 00       	jmp    0x45f9e3
  45f783:	a1 ac 60 56 00       	mov    eax,ds:0x5660ac
  45f788:	8b 2d d0 61 56 00    	mov    ebp,DWORD PTR ds:0x5661d0
  45f78e:	33 d2                	xor    edx,edx
  45f790:	3b c5                	cmp    eax,ebp
  45f792:	a1 88 8d 57 00       	mov    eax,ds:0x578d88
  45f797:	0f 95 c2             	setne  dl
  45f79a:	4a                   	dec    edx
  45f79b:	83 e2 05             	and    edx,0x5
  45f79e:	3b c7                	cmp    eax,edi
  45f7a0:	89 15 14 59 56 00    	mov    DWORD PTR ds:0x565914,edx
  45f7a6:	74 0c                	je     0x45f7b4
  45f7a8:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  45f7ae:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
  45f7b2:	eb 08                	jmp    0x45f7bc
  45f7b4:	c7 44 24 2c 00 00 80 	mov    DWORD PTR [esp+0x2c],0xc7800000
  45f7bb:	c7 
  45f7bc:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  45f7c0:	a1 40 6b 56 00       	mov    eax,ds:0x566b40
  45f7c5:	33 ed                	xor    ebp,ebp
  45f7c7:	d9 e0                	fchs
  45f7c9:	d9 1d 94 60 56 00    	fstp   DWORD PTR ds:0x566094
  45f7cf:	3b c7                	cmp    eax,edi
  45f7d1:	89 3d 2c 62 56 00    	mov    DWORD PTR ds:0x56622c,edi
  45f7d7:	89 3d 6c 5a 56 00    	mov    DWORD PTR ds:0x565a6c,edi
  45f7dd:	c7 05 88 60 56 00 00 	mov    DWORD PTR ds:0x566088,0x0
  45f7e4:	00 00 00 
  45f7e7:	c7 05 8c 60 56 00 00 	mov    DWORD PTR ds:0x56608c,0x3f800000
  45f7ee:	00 80 3f 
  45f7f1:	c7 05 90 60 56 00 00 	mov    DWORD PTR ds:0x566090,0x0
  45f7f8:	00 00 00 
  45f7fb:	0f 85 e0 01 00 00    	jne    0x45f9e1
  45f801:	8b 15 40 57 63 00    	mov    edx,DWORD PTR ds:0x635740
  45f807:	8b 0d 44 57 63 00    	mov    ecx,DWORD PTR ds:0x635744
  45f80d:	8b 35 e0 8d 57 00    	mov    esi,DWORD PTR ds:0x578de0
  45f813:	3b d7                	cmp    edx,edi
  45f815:	76 79                	jbe    0x45f890
  45f817:	3b ce                	cmp    ecx,esi
  45f819:	74 6c                	je     0x45f887
  45f81b:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f821:	d8 59 08             	fcomp  DWORD PTR [ecx+0x8]
  45f824:	df e0                	fnstsw ax
  45f826:	f6 c4 41             	test   ah,0x41
  45f829:	75 5c                	jne    0x45f887
  45f82b:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f831:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f837:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  45f83a:	df e0                	fnstsw ax
  45f83c:	f6 c4 01             	test   ah,0x1
  45f83f:	75 46                	jne    0x45f887
  45f841:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f847:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f84d:	d8 59 0c             	fcomp  DWORD PTR [ecx+0xc]
  45f850:	df e0                	fnstsw ax
  45f852:	f6 c4 01             	test   ah,0x1
  45f855:	75 30                	jne    0x45f887
  45f857:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f85d:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f863:	d8 59 10             	fcomp  DWORD PTR [ecx+0x10]
  45f866:	df e0                	fnstsw ax
  45f868:	f6 c4 41             	test   ah,0x41
  45f86b:	74 1a                	je     0x45f887
  45f86d:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f873:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f879:	d8 59 18             	fcomp  DWORD PTR [ecx+0x18]
  45f87c:	df e0                	fnstsw ax
  45f87e:	f6 c4 41             	test   ah,0x41
  45f881:	0f 85 24 01 00 00    	jne    0x45f9ab
  45f887:	81 c1 00 02 00 00    	add    ecx,0x200
  45f88d:	4a                   	dec    edx
  45f88e:	75 87                	jne    0x45f817
  45f890:	8b 15 38 57 63 00    	mov    edx,DWORD PTR ds:0x635738
  45f896:	a1 48 57 63 00       	mov    eax,ds:0x635748
  45f89b:	8b 0d 3c 57 63 00    	mov    ecx,DWORD PTR ds:0x63573c
  45f8a1:	03 d0                	add    edx,eax
  45f8a3:	3b d7                	cmp    edx,edi
  45f8a5:	76 79                	jbe    0x45f920
  45f8a7:	3b ce                	cmp    ecx,esi
  45f8a9:	74 6c                	je     0x45f917
  45f8ab:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f8b1:	d8 59 08             	fcomp  DWORD PTR [ecx+0x8]
  45f8b4:	df e0                	fnstsw ax
  45f8b6:	f6 c4 41             	test   ah,0x41
  45f8b9:	75 5c                	jne    0x45f917
  45f8bb:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f8c1:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f8c7:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  45f8ca:	df e0                	fnstsw ax
  45f8cc:	f6 c4 01             	test   ah,0x1
  45f8cf:	75 46                	jne    0x45f917
  45f8d1:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f8d7:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f8dd:	d8 59 0c             	fcomp  DWORD PTR [ecx+0xc]
  45f8e0:	df e0                	fnstsw ax
  45f8e2:	f6 c4 01             	test   ah,0x1
  45f8e5:	75 30                	jne    0x45f917
  45f8e7:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f8ed:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f8f3:	d8 59 10             	fcomp  DWORD PTR [ecx+0x10]
  45f8f6:	df e0                	fnstsw ax
  45f8f8:	f6 c4 41             	test   ah,0x41
  45f8fb:	74 1a                	je     0x45f917
  45f8fd:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f903:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f909:	d8 59 18             	fcomp  DWORD PTR [ecx+0x18]
  45f90c:	df e0                	fnstsw ax
  45f90e:	f6 c4 41             	test   ah,0x41
  45f911:	0f 85 94 00 00 00    	jne    0x45f9ab
  45f917:	81 c1 00 02 00 00    	add    ecx,0x200
  45f91d:	4a                   	dec    edx
  45f91e:	75 87                	jne    0x45f8a7
  45f920:	8b 15 50 57 63 00    	mov    edx,DWORD PTR ds:0x635750
  45f926:	8b 0d 54 57 63 00    	mov    ecx,DWORD PTR ds:0x635754
  45f92c:	3b d7                	cmp    edx,edi
  45f92e:	0f 86 a6 00 00 00    	jbe    0x45f9da
  45f934:	3b ce                	cmp    ecx,esi
  45f936:	74 68                	je     0x45f9a0
  45f938:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f93e:	d8 59 08             	fcomp  DWORD PTR [ecx+0x8]
  45f941:	df e0                	fnstsw ax
  45f943:	f6 c4 41             	test   ah,0x41
  45f946:	75 58                	jne    0x45f9a0
  45f948:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f94e:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f954:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  45f957:	df e0                	fnstsw ax
  45f959:	f6 c4 01             	test   ah,0x1
  45f95c:	75 42                	jne    0x45f9a0
  45f95e:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f964:	d8 05 cc 77 4c 00    	fadd   DWORD PTR ds:0x4c77cc
  45f96a:	d8 59 0c             	fcomp  DWORD PTR [ecx+0xc]
  45f96d:	df e0                	fnstsw ax
  45f96f:	f6 c4 01             	test   ah,0x1
  45f972:	75 2c                	jne    0x45f9a0
  45f974:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  45f97a:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f980:	d8 59 10             	fcomp  DWORD PTR [ecx+0x10]
  45f983:	df e0                	fnstsw ax
  45f985:	f6 c4 41             	test   ah,0x41
  45f988:	74 16                	je     0x45f9a0
  45f98a:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  45f990:	d8 25 cc 77 4c 00    	fsub   DWORD PTR ds:0x4c77cc
  45f996:	d8 59 18             	fcomp  DWORD PTR [ecx+0x18]
  45f999:	df e0                	fnstsw ax
  45f99b:	f6 c4 41             	test   ah,0x41
  45f99e:	75 0b                	jne    0x45f9ab
  45f9a0:	81 c1 00 02 00 00    	add    ecx,0x200
  45f9a6:	4a                   	dec    edx
  45f9a7:	75 8b                	jne    0x45f934
  45f9a9:	eb 2f                	jmp    0x45f9da
  45f9ab:	8d 4c 24 20          	lea    ecx,[esp+0x20]
  45f9af:	68 24 8d 57 00       	push   0x578d24
  45f9b4:	51                   	push   ecx
  45f9b5:	e8 ad 27 fa ff       	call   0x402167
  45f9ba:	83 c4 08             	add    esp,0x8
  45f9bd:	85 c0                	test   eax,eax
  45f9bf:	74 20                	je     0x45f9e1
  45f9c1:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f9c7:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  45f9cb:	dc 25 b0 72 4c 00    	fsub   QWORD PTR ds:0x4c72b0
  45f9d1:	de d9                	fcompp
  45f9d3:	df e0                	fnstsw ax
  45f9d5:	f6 c4 41             	test   ah,0x41
  45f9d8:	75 07                	jne    0x45f9e1
  45f9da:	83 05 84 8d 57 00 04 	add    DWORD PTR ds:0x578d84,0x4
  45f9e1:	33 f6                	xor    esi,esi
  45f9e3:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  45f9e9:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  45f9ed:	dc 05 60 74 4c 00    	fadd   QWORD PTR ds:0x4c7460
  45f9f3:	de d9                	fcompp
  45f9f5:	df e0                	fnstsw ax
  45f9f7:	f6 c4 01             	test   ah,0x1
  45f9fa:	75 0c                	jne    0x45fa08
  45f9fc:	b8 01 00 00 00       	mov    eax,0x1
  45fa01:	a3 98 61 56 00       	mov    ds:0x566198,eax
  45fa06:	eb 13                	jmp    0x45fa1b
  45fa08:	33 c0                	xor    eax,eax
  45fa0a:	89 3d 9c 60 56 00    	mov    DWORD PTR ds:0x56609c,edi
  45fa10:	a3 98 61 56 00       	mov    ds:0x566198,eax
  45fa15:	89 3d a0 60 56 00    	mov    DWORD PTR ds:0x5660a0,edi
  45fa1b:	33 d2                	xor    edx,edx
  45fa1d:	3b f7                	cmp    esi,edi
  45fa1f:	0f 94 c2             	sete   dl
  45fa22:	33 c9                	xor    ecx,ecx
  45fa24:	83 fe 01             	cmp    esi,0x1
  45fa27:	89 15 94 69 56 00    	mov    DWORD PTR ds:0x566994,edx
  45fa2d:	0f 94 c1             	sete   cl
  45fa30:	33 d2                	xor    edx,edx
  45fa32:	83 fe 02             	cmp    esi,0x2
  45fa35:	89 0d bc 68 56 00    	mov    DWORD PTR ds:0x5668bc,ecx
  45fa3b:	0f 94 c2             	sete   dl
  45fa3e:	33 c9                	xor    ecx,ecx
  45fa40:	83 fe 03             	cmp    esi,0x3
  45fa43:	89 15 c0 68 56 00    	mov    DWORD PTR ds:0x5668c0,edx
  45fa49:	0f 94 c1             	sete   cl
  45fa4c:	33 d2                	xor    edx,edx
  45fa4e:	83 fe 04             	cmp    esi,0x4
  45fa51:	89 0d b0 68 56 00    	mov    DWORD PTR ds:0x5668b0,ecx
  45fa57:	0f 94 c2             	sete   dl
  45fa5a:	33 c9                	xor    ecx,ecx
  45fa5c:	83 fe 05             	cmp    esi,0x5
  45fa5f:	89 15 b8 68 56 00    	mov    DWORD PTR ds:0x5668b8,edx
  45fa65:	0f 94 c1             	sete   cl
  45fa68:	33 d2                	xor    edx,edx
  45fa6a:	83 fe 06             	cmp    esi,0x6
  45fa6d:	89 0d a8 68 56 00    	mov    DWORD PTR ds:0x5668a8,ecx
  45fa73:	0f 94 c2             	sete   dl
  45fa76:	33 c9                	xor    ecx,ecx
  45fa78:	83 fe 07             	cmp    esi,0x7
  45fa7b:	0f 94 c1             	sete   cl
  45fa7e:	3b c7                	cmp    eax,edi
  45fa80:	89 15 ac 68 56 00    	mov    DWORD PTR ds:0x5668ac,edx
  45fa86:	89 0d a0 69 56 00    	mov    DWORD PTR ds:0x5669a0,ecx
  45fa8c:	0f 84 d6 00 00 00    	je     0x45fb68
  45fa92:	a1 48 2d 4d 00       	mov    eax,ds:0x4d2d48
  45fa97:	83 f8 01             	cmp    eax,0x1
  45fa9a:	75 07                	jne    0x45faa3
  45fa9c:	b8 0f 00 00 00       	mov    eax,0xf
  45faa1:	eb 0d                	jmp    0x45fab0
  45faa3:	83 e8 02             	sub    eax,0x2
  45faa6:	f7 d8                	neg    eax
  45faa8:	1b c0                	sbb    eax,eax
  45faaa:	83 e0 05             	and    eax,0x5
  45faad:	83 c0 14             	add    eax,0x14
  45fab0:	8b 0d 14 59 56 00    	mov    ecx,DWORD PTR ds:0x565914
  45fab6:	a3 44 59 56 00       	mov    ds:0x565944,eax
  45fabb:	83 f9 09             	cmp    ecx,0x9
  45fabe:	0f 85 8a 00 00 00    	jne    0x45fb4e
  45fac4:	8b 0d d0 aa 4d 00    	mov    ecx,DWORD PTR ds:0x4daad0
  45faca:	6a 01                	push   0x1
  45facc:	3b c8                	cmp    ecx,eax
  45face:	50                   	push   eax
  45facf:	57                   	push   edi
  45fad0:	73 2e                	jae    0x45fb00
  45fad2:	e8 5c 19 fa ff       	call   0x401433
  45fad7:	a1 b0 60 56 00       	mov    eax,ds:0x5660b0
  45fadc:	83 c4 0c             	add    esp,0xc
  45fadf:	3b c3                	cmp    eax,ebx
  45fae1:	74 5f                	je     0x45fb42
  45fae3:	57                   	push   edi
  45fae4:	57                   	push   edi
  45fae5:	50                   	push   eax
  45fae6:	e8 14 2f fa ff       	call   0x4029ff
  45faeb:	83 c4 0c             	add    esp,0xc
  45faee:	89 1d b0 60 56 00    	mov    DWORD PTR ds:0x5660b0,ebx
  45faf4:	c7 05 d0 69 56 00 01 	mov    DWORD PTR ds:0x5669d0,0x1
  45fafb:	00 00 00 
  45fafe:	eb 6e                	jmp    0x45fb6e
  45fb00:	e8 2e 19 fa ff       	call   0x401433
  45fb05:	a1 b0 60 56 00       	mov    eax,ds:0x5660b0
  45fb0a:	83 c4 0c             	add    esp,0xc
  45fb0d:	3b c3                	cmp    eax,ebx
  45fb0f:	75 31                	jne    0x45fb42
  45fb11:	6a 01                	push   0x1
  45fb13:	57                   	push   edi
  45fb14:	68 90 8e 57 00       	push   0x578e90
  45fb19:	6a 12                	push   0x12
  45fb1b:	89 1d d4 8e 57 00    	mov    DWORD PTR ds:0x578ed4,ebx
  45fb21:	c7 05 c4 8e 57 00 02 	mov    DWORD PTR ds:0x578ec4,0x2
  45fb28:	00 00 00 
  45fb2b:	c7 05 c8 8e 57 00 14 	mov    DWORD PTR ds:0x578ec8,0x14
  45fb32:	00 00 00 
  45fb35:	e8 31 22 fa ff       	call   0x401d6b
  45fb3a:	83 c4 10             	add    esp,0x10
  45fb3d:	a3 b0 60 56 00       	mov    ds:0x5660b0,eax
  45fb42:	c7 05 d0 69 56 00 01 	mov    DWORD PTR ds:0x5669d0,0x1
  45fb49:	00 00 00 
  45fb4c:	eb 20                	jmp    0x45fb6e
  45fb4e:	a1 b0 60 56 00       	mov    eax,ds:0x5660b0
  45fb53:	3b c3                	cmp    eax,ebx
  45fb55:	74 11                	je     0x45fb68
  45fb57:	57                   	push   edi
  45fb58:	57                   	push   edi
  45fb59:	50                   	push   eax
  45fb5a:	e8 a0 2e fa ff       	call   0x4029ff
  45fb5f:	83 c4 0c             	add    esp,0xc
  45fb62:	89 1d b0 60 56 00    	mov    DWORD PTR ds:0x5660b0,ebx
  45fb68:	89 3d d0 69 56 00    	mov    DWORD PTR ds:0x5669d0,edi
  45fb6e:	a1 e0 8d 57 00       	mov    eax,ds:0x578de0
  45fb73:	89 3d 34 6a 56 00    	mov    DWORD PTR ds:0x566a34,edi
  45fb79:	3b c7                	cmp    eax,edi
  45fb7b:	0f 84 91 00 00 00    	je     0x45fc12
  45fb81:	39 7c 24 14          	cmp    DWORD PTR [esp+0x14],edi
  45fb85:	0f 85 10 01 00 00    	jne    0x45fc9b
  45fb8b:	39                   	.byte 0x39
  45fb8c:	3d                   	.byte 0x3d
  45fb8d:	98                   	cwde
  45fb8e:	61                   	popa
  45fb8f:	56                   	push   esi
