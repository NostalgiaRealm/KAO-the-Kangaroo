
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00483500 <.text+0x82500>:
  483500:	83 ec 0c             	sub    esp,0xc
  483503:	55                   	push   ebp
  483504:	56                   	push   esi
  483505:	8b 74 24 18          	mov    esi,DWORD PTR [esp+0x18]
  483509:	57                   	push   edi
  48350a:	8b 7c 24 20          	mov    edi,DWORD PTR [esp+0x20]
  48350e:	33 ed                	xor    ebp,ebp
  483510:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  483513:	8b 47 0c             	mov    eax,DWORD PTR [edi+0xc]
  483516:	89 06                	mov    DWORD PTR [esi],eax
  483518:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  48351b:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  48351e:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  483521:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  483524:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  483527:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  48352a:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  48352d:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  483530:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  483534:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  483537:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  48353a:	d9 54 24 14          	fst    DWORD PTR [esp+0x14]
  48353e:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  483542:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  483546:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  48354a:	de c1                	faddp  st(1),st
  48354c:	d9 c1                	fld    st(1)
  48354e:	d8 ca                	fmul   st,st(2)
  483550:	de c1                	faddp  st(1),st
  483552:	d9 fa                	fsqrt
  483554:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48355a:	df e0                	fnstsw ax
  48355c:	f6 c4 41             	test   ah,0x41
  48355f:	75 1e                	jne    0x48357f
  483561:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  483567:	d9 c0                	fld    st(0)
  483569:	de ca                	fmulp  st(2),st
  48356b:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48356f:	d8 c9                	fmul   st,st(1)
  483571:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  483575:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  483579:	d8 c9                	fmul   st,st(1)
  48357b:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  48357f:	dd d8                	fstp   st(0)
  483581:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  483587:	8d 46 0c             	lea    eax,[esi+0xc]
  48358a:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  48358d:	89 6e 1c             	mov    DWORD PTR [esi+0x1c],ebp
  483590:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  483593:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  483597:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48359b:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  4835a1:	8b 4c 24 0c          	mov    ecx,DWORD PTR [esp+0xc]
  4835a5:	89 08                	mov    DWORD PTR [eax],ecx
  4835a7:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  4835ab:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  4835af:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  4835b5:	8b 54 24 10          	mov    edx,DWORD PTR [esp+0x10]
  4835b9:	89 50 04             	mov    DWORD PTR [eax+0x4],edx
  4835bc:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4835c0:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]
  4835c4:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  4835c7:	d9 47 0c             	fld    DWORD PTR [edi+0xc]
  4835ca:	d8 67 18             	fsub   DWORD PTR [edi+0x18]
  4835cd:	d9 47 10             	fld    DWORD PTR [edi+0x10]
  4835d0:	d8 67 1c             	fsub   DWORD PTR [edi+0x1c]
  4835d3:	d9 47 14             	fld    DWORD PTR [edi+0x14]
  4835d6:	d8 67 20             	fsub   DWORD PTR [edi+0x20]
  4835d9:	d9 c0                	fld    st(0)
  4835db:	d8 c9                	fmul   st,st(1)
  4835dd:	d9 c2                	fld    st(2)
  4835df:	d8 cb                	fmul   st,st(3)
  4835e1:	de c1                	faddp  st(1),st
  4835e3:	d9 c3                	fld    st(3)
  4835e5:	d8 cc                	fmul   st,st(4)
  4835e7:	de c1                	faddp  st(1),st
  4835e9:	d9 fa                	fsqrt
  4835eb:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  4835ef:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  4835f3:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  4835f7:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4835fb:	de c1                	faddp  st(1),st
  4835fd:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  483601:	d8 4c 24 0c          	fmul   DWORD PTR [esp+0xc]
  483605:	de c1                	faddp  st(1),st
  483607:	d9 fa                	fsqrt
  483609:	de f9                	fdivp  st(1),st
  48360b:	e8 30 fa 02 00       	call   0x4b3040
  483610:	dd d8                	fstp   st(0)
  483612:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  483615:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  483618:	8b 57 44             	mov    edx,DWORD PTR [edi+0x44]
  48361b:	83 f8 ff             	cmp    eax,0xffffffff
  48361e:	dd d8                	fstp   st(0)
  483620:	dd d8                	fstp   st(0)
  483622:	89 56 44             	mov    DWORD PTR [esi+0x44],edx
  483625:	89 6e 40             	mov    DWORD PTR [esi+0x40],ebp
  483628:	c7 46 5c 01 00 00 00 	mov    DWORD PTR [esi+0x5c],0x1
  48362f:	75 26                	jne    0x483657
  483631:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  483638:	a1 50 cc 58 00       	mov    eax,ds:0x58cc50
  48363d:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  483640:	50                   	push   eax
  483641:	51                   	push   ecx
  483642:	e8 36 f3 f7 ff       	call   0x40297d
  483647:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  48364a:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  48364d:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  483650:	83 c4 08             	add    esp,0x8
  483653:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  483657:	5f                   	pop    edi
  483658:	5e                   	pop    esi
  483659:	5d                   	pop    ebp
  48365a:	83 c4 0c             	add    esp,0xc
  48365d:	c3                   	ret
  48365e:	90                   	nop
  48365f:	90                   	nop
  483660:	cc                   	int3
  483661:	cc                   	int3
  483662:	cc                   	int3
  483663:	cc                   	int3
  483664:	cc                   	int3
  483665:	cc                   	int3
  483666:	cc                   	int3
  483667:	cc                   	int3
  483668:	cc                   	int3
  483669:	cc                   	int3
  48366a:	cc                   	int3
  48366b:	cc                   	int3
  48366c:	cc                   	int3
  48366d:	cc                   	int3
  48366e:	cc                   	int3
  48366f:	cc                   	int3
  483670:	cc                   	int3
  483671:	cc                   	int3
  483672:	cc                   	int3
  483673:	cc                   	int3
  483674:	cc                   	int3
  483675:	cc                   	int3
  483676:	cc                   	int3
  483677:	cc                   	int3
  483678:	cc                   	int3
  483679:	cc                   	int3
  48367a:	cc                   	int3
  48367b:	cc                   	int3
  48367c:	cc                   	int3
  48367d:	cc                   	int3
  48367e:	cc                   	int3
  48367f:	cc                   	int3
  483680:	cc                   	int3
  483681:	cc                   	int3
  483682:	cc                   	int3
  483683:	cc                   	int3
  483684:	cc                   	int3
  483685:	cc                   	int3
  483686:	cc                   	int3
  483687:	cc                   	int3
  483688:	cc                   	int3
  483689:	cc                   	int3
  48368a:	cc                   	int3
  48368b:	cc                   	int3
  48368c:	cc                   	int3
  48368d:	cc                   	int3
  48368e:	cc                   	int3
  48368f:	cc                   	int3
  483690:	cc                   	int3
  483691:	cc                   	int3
  483692:	cc                   	int3
  483693:	cc                   	int3
  483694:	cc                   	int3
  483695:	cc                   	int3
  483696:	cc                   	int3
  483697:	cc                   	int3
  483698:	cc                   	int3
  483699:	cc                   	int3
  48369a:	cc                   	int3
  48369b:	cc                   	int3
  48369c:	cc                   	int3
  48369d:	cc                   	int3
  48369e:	cc                   	int3
  48369f:	cc                   	int3
  4836a0:	cc                   	int3
  4836a1:	cc                   	int3
  4836a2:	cc                   	int3
  4836a3:	cc                   	int3
  4836a4:	cc                   	int3
  4836a5:	cc                   	int3
  4836a6:	cc                   	int3
  4836a7:	cc                   	int3
  4836a8:	cc                   	int3
  4836a9:	cc                   	int3
  4836aa:	cc                   	int3
  4836ab:	cc                   	int3
  4836ac:	cc                   	int3
  4836ad:	cc                   	int3
  4836ae:	cc                   	int3
  4836af:	cc                   	int3
  4836b0:	cc                   	int3
  4836b1:	cc                   	int3
  4836b2:	cc                   	int3
  4836b3:	cc                   	int3
  4836b4:	cc                   	int3
  4836b5:	cc                   	int3
  4836b6:	cc                   	int3
  4836b7:	cc                   	int3
  4836b8:	cc                   	int3
  4836b9:	cc                   	int3
  4836ba:	cc                   	int3
  4836bb:	cc                   	int3
  4836bc:	cc                   	int3
  4836bd:	cc                   	int3
  4836be:	cc                   	int3
  4836bf:	cc                   	int3
  4836c0:	83 ec 44             	sub    esp,0x44
  4836c3:	56                   	push   esi
  4836c4:	8b 74 24 4c          	mov    esi,DWORD PTR [esp+0x4c]
  4836c8:	57                   	push   edi
  4836c9:	8b 06                	mov    eax,DWORD PTR [esi]
  4836cb:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  4836ce:	3b c1                	cmp    eax,ecx
  4836d0:	7d 37                	jge    0x483709
  4836d2:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  4836d8:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  4836de:	3b ca                	cmp    ecx,edx
  4836e0:	7e 27                	jle    0x483709
  4836e2:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  4836e5:	8d 04 40             	lea    eax,[eax+eax*2]
  4836e8:	c1 e0 05             	shl    eax,0x5
  4836eb:	8d 56 1c             	lea    edx,[esi+0x1c]
  4836ee:	03 c7                	add    eax,edi
  4836f0:	52                   	push   edx
  4836f1:	50                   	push   eax
  4836f2:	e8 2c d9 f7 ff       	call   0x401023
  4836f7:	8b 06                	mov    eax,DWORD PTR [esi]
  4836f9:	83 c4 08             	add    esp,0x8
  4836fc:	40                   	inc    eax
  4836fd:	c7 86 94 00 00 00 00 	mov    DWORD PTR [esi+0x94],0x0
  483704:	00 00 00 
  483707:	89 06                	mov    DWORD PTR [esi],eax
  483709:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  48370f:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  483715:	42                   	inc    edx
  483716:	41                   	inc    ecx
  483717:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  48371d:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  483723:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  483729:	8b 15 2c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d2c
  48372f:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
  483733:	a1 24 8d 57 00       	mov    eax,ds:0x578d24
  483738:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  48373c:	d8 05 28 7b 4c 00    	fadd   DWORD PTR ds:0x4c7b28
  483742:	89 4c 24 38          	mov    DWORD PTR [esp+0x38],ecx
  483746:	89 54 24 30          	mov    DWORD PTR [esp+0x30],edx
  48374a:	89 54 24 3c          	mov    DWORD PTR [esp+0x3c],edx
  48374e:	8b 16                	mov    edx,DWORD PTR [esi]
  483750:	85 d2                	test   edx,edx
  483752:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  483756:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48375a:	d8 05 74 77 4c 00    	fadd   DWORD PTR ds:0x4c7774
  483760:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  483764:	89 44 24 34          	mov    DWORD PTR [esp+0x34],eax
  483768:	c7 44 24 1c 00 ff 7f 	mov    DWORD PTR [esp+0x1c],0x477fff00
  48376f:	47 
  483770:	c7 44 24 20 00 ff 7f 	mov    DWORD PTR [esp+0x20],0x477fff00
  483777:	47 
  483778:	c7 44 24 24 00 ff 7f 	mov    DWORD PTR [esp+0x24],0x477fff00
  48377f:	47 
  483780:	c7 44 24 10 00 ff 7f 	mov    DWORD PTR [esp+0x10],0xc77fff00
  483787:	c7 
  483788:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  48378c:	c7 44 24 14 00 ff 7f 	mov    DWORD PTR [esp+0x14],0xc77fff00
  483793:	c7 
  483794:	c7 44 24 18 00 ff 7f 	mov    DWORD PTR [esp+0x18],0xc77fff00
  48379b:	c7 
  48379c:	0f 86 90 00 00 00    	jbe    0x483832
  4837a2:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  4837a5:	8b fa                	mov    edi,edx
  4837a7:	8b 41 5c             	mov    eax,DWORD PTR [ecx+0x5c]
  4837aa:	85 c0                	test   eax,eax
  4837ac:	74 7a                	je     0x483828
  4837ae:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  4837b2:	d8 19                	fcomp  DWORD PTR [ecx]
  4837b4:	df e0                	fnstsw ax
  4837b6:	f6 c4 41             	test   ah,0x41
  4837b9:	75 06                	jne    0x4837c1
  4837bb:	8b 01                	mov    eax,DWORD PTR [ecx]
  4837bd:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  4837c1:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  4837c5:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  4837c8:	df e0                	fnstsw ax
  4837ca:	f6 c4 41             	test   ah,0x41
  4837cd:	75 07                	jne    0x4837d6
  4837cf:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  4837d2:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  4837d6:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  4837da:	d8 59 08             	fcomp  DWORD PTR [ecx+0x8]
  4837dd:	df e0                	fnstsw ax
  4837df:	f6 c4 41             	test   ah,0x41
  4837e2:	75 07                	jne    0x4837eb
  4837e4:	8b 41 08             	mov    eax,DWORD PTR [ecx+0x8]
  4837e7:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  4837eb:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  4837ef:	d8 19                	fcomp  DWORD PTR [ecx]
  4837f1:	df e0                	fnstsw ax
  4837f3:	f6 c4 01             	test   ah,0x1
  4837f6:	74 06                	je     0x4837fe
  4837f8:	8b 01                	mov    eax,DWORD PTR [ecx]
  4837fa:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  4837fe:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  483802:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  483805:	df e0                	fnstsw ax
  483807:	f6 c4 01             	test   ah,0x1
  48380a:	74 07                	je     0x483813
  48380c:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  48380f:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  483813:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  483817:	d8 59 08             	fcomp  DWORD PTR [ecx+0x8]
  48381a:	df e0                	fnstsw ax
  48381c:	f6 c4 01             	test   ah,0x1
  48381f:	74 07                	je     0x483828
  483821:	8b 41 08             	mov    eax,DWORD PTR [ecx+0x8]
  483824:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  483828:	83 c1 60             	add    ecx,0x60
  48382b:	4f                   	dec    edi
  48382c:	0f 85 75 ff ff ff    	jne    0x4837a7
  483832:	8d 0c 52             	lea    ecx,[edx+edx*2]
  483835:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  483838:	c1 e1 05             	shl    ecx,0x5
  48383b:	db 44 11 e8          	fild   DWORD PTR [ecx+edx*1-0x18]
  48383f:	8d 04 11             	lea    eax,[ecx+edx*1]
  483842:	da 70 ec             	fidiv  DWORD PTR [eax-0x14]
  483845:	d9 54 24 08          	fst    DWORD PTR [esp+0x8]
  483849:	dc 1d b0 77 4c 00    	fcomp  QWORD PTR ds:0x4c77b0
  48384f:	df e0                	fnstsw ax
  483851:	f6 c4 01             	test   ah,0x1
  483854:	74 2b                	je     0x483881
  483856:	8d 44 24 10          	lea    eax,[esp+0x10]
  48385a:	68 00 00 20 42       	push   0x42200000
  48385f:	8d 4c 24 20          	lea    ecx,[esp+0x20]
  483863:	50                   	push   eax
  483864:	51                   	push   ecx
  483865:	e8 02 f3 f7 ff       	call   0x402b6c
  48386a:	8d 54 24 1c          	lea    edx,[esp+0x1c]
  48386e:	68 00 00 8c 42       	push   0x428c0000
  483873:	8d 44 24 2c          	lea    eax,[esp+0x2c]
  483877:	52                   	push   edx
  483878:	50                   	push   eax
  483879:	e8 ee f2 f7 ff       	call   0x402b6c
  48387e:	83 c4 18             	add    esp,0x18
  483881:	8d 4c 24 28          	lea    ecx,[esp+0x28]
  483885:	68 00 00 40 42       	push   0x42400000
  48388a:	8d 54 24 14          	lea    edx,[esp+0x14]
  48388e:	51                   	push   ecx
  48388f:	8d 44 24 24          	lea    eax,[esp+0x24]
  483893:	52                   	push   edx
  483894:	50                   	push   eax
  483895:	e8 96 d9 f7 ff       	call   0x401230
  48389a:	83 c4 10             	add    esp,0x10
  48389d:	85 c0                	test   eax,eax
  48389f:	75 20                	jne    0x4838c1
  4838a1:	8d 4c 24 34          	lea    ecx,[esp+0x34]
  4838a5:	68 00 00 20 42       	push   0x42200000
  4838aa:	8d 54 24 14          	lea    edx,[esp+0x14]
  4838ae:	51                   	push   ecx
  4838af:	8d 44 24 24          	lea    eax,[esp+0x24]
  4838b3:	52                   	push   edx
  4838b4:	50                   	push   eax
  4838b5:	e8 76 d9 f7 ff       	call   0x401230
  4838ba:	83 c4 10             	add    esp,0x10
  4838bd:	85 c0                	test   eax,eax
  4838bf:	74 2b                	je     0x4838ec
  4838c1:	83 7e 64 01          	cmp    DWORD PTR [esi+0x64],0x1
  4838c5:	74 25                	je     0x4838ec
  4838c7:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  4838cb:	dc 1d b0 77 4c 00    	fcomp  QWORD PTR ds:0x4c77b0
  4838d1:	df e0                	fnstsw ax
  4838d3:	f6 c4 01             	test   ah,0x1
  4838d6:	74 14                	je     0x4838ec
  4838d8:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  4838df:	6a 00                	push   0x0
  4838e1:	6a 14                	push   0x14
  4838e3:	51                   	push   ecx
  4838e4:	e8 4a db f7 ff       	call   0x401433
  4838e9:	83 c4 0c             	add    esp,0xc
  4838ec:	8b 06                	mov    eax,DWORD PTR [esi]
  4838ee:	55                   	push   ebp
  4838ef:	33 ed                	xor    ebp,ebp
  4838f1:	85 c0                	test   eax,eax
  4838f3:	0f 86 50 01 00 00    	jbe    0x483a49
  4838f9:	53                   	push   ebx
  4838fa:	33 ff                	xor    edi,edi
  4838fc:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4838ff:	03 c7                	add    eax,edi
  483901:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  483904:	d8 00                	fadd   DWORD PTR [eax]
  483906:	d9 18                	fstp   DWORD PTR [eax]
  483908:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48390b:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  48390e:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  483911:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  483914:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  483917:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  48391a:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48391d:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  483920:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  483923:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  483926:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  483929:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  48392c:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48392f:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  483932:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  483935:	8b 58 48             	mov    ebx,DWORD PTR [eax+0x48]
  483938:	43                   	inc    ebx
  483939:	89 58 48             	mov    DWORD PTR [eax+0x48],ebx
  48393c:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48393f:	8b 4c 3a 48          	mov    ecx,DWORD PTR [edx+edi*1+0x48]
  483943:	8d 04 3a             	lea    eax,[edx+edi*1]
  483946:	8b 54 3a 4c          	mov    edx,DWORD PTR [edx+edi*1+0x4c]
  48394a:	3b ca                	cmp    ecx,edx
  48394c:	7c 1a                	jl     0x483968
  48394e:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  483954:	8b 4e 5c             	mov    ecx,DWORD PTR [esi+0x5c]
  483957:	3b d1                	cmp    edx,ecx
  483959:	73 34                	jae    0x48398f
  48395b:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  48395e:	51                   	push   ecx
  48395f:	50                   	push   eax
  483960:	e8 be d6 f7 ff       	call   0x401023
  483965:	83 c4 08             	add    esp,0x8
  483968:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48396b:	d9 44 3a 40          	fld    DWORD PTR [edx+edi*1+0x40]
  48396f:	dc 1d 30 72 4c 00    	fcomp  QWORD PTR ds:0x4c7230
  483975:	8d 4c 3a 40          	lea    ecx,[edx+edi*1+0x40]
  483979:	df e0                	fnstsw ax
  48397b:	f6 c4 41             	test   ah,0x41
  48397e:	0f 85 07 01 00 00    	jne    0x483a8b
  483984:	c7 01 00 00 80 3f    	mov    DWORD PTR [ecx],0x3f800000
  48398a:	e9 06 01 00 00       	jmp    0x483a95
  48398f:	c7 40 5c 00 00 00 00 	mov    DWORD PTR [eax+0x5c],0x0
  483996:	c7 44 24 58 00 00 00 	mov    DWORD PTR [esp+0x58],0x0
  48399d:	00 
  48399e:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  4839a1:	8b 4c 3a 48          	mov    ecx,DWORD PTR [edx+edi*1+0x48]
  4839a5:	8d 04 3a             	lea    eax,[edx+edi*1]
  4839a8:	83 c1 20             	add    ecx,0x20
  4839ab:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  4839ae:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  4839b2:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  4839b6:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  4839b9:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  4839bc:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  4839bf:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  4839c3:	8d 1c 3a             	lea    ebx,[edx+edi*1]
  4839c6:	e8 75 f6 02 00       	call   0x4b3040
  4839cb:	8b 4b 44             	mov    ecx,DWORD PTR [ebx+0x44]
  4839ce:	8b 53 54             	mov    edx,DWORD PTR [ebx+0x54]
  4839d1:	c1 e0 18             	shl    eax,0x18
  4839d4:	81 e1 ff ff ff 00    	and    ecx,0xffffff
  4839da:	8b 5c 24 48          	mov    ebx,DWORD PTR [esp+0x48]
  4839de:	0b c1                	or     eax,ecx
  4839e0:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  4839e3:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4839e6:	8b d5                	mov    edx,ebp
  4839e8:	83 e2 01             	and    edx,0x1
  4839eb:	8d 0c 38             	lea    ecx,[eax+edi*1]
  4839ee:	8d 44 12 ff          	lea    eax,[edx+edx*1-0x1]
  4839f2:	0f af 41 48          	imul   eax,DWORD PTR [ecx+0x48]
  4839f6:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  4839f9:	83 e0 3f             	and    eax,0x3f
  4839fc:	c1 e0 0a             	shl    eax,0xa
  4839ff:	8d 51 0c             	lea    edx,[ecx+0xc]
  483a02:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  483a06:	89 1a                	mov    DWORD PTR [edx],ebx
  483a08:	8b 5c 24 4c          	mov    ebx,DWORD PTR [esp+0x4c]
  483a0c:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  483a0f:	8b 5c 24 50          	mov    ebx,DWORD PTR [esp+0x50]
  483a13:	89 5a 08             	mov    DWORD PTR [edx+0x8],ebx
  483a16:	33 d2                	xor    edx,edx
  483a18:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  483a1d:	66 89 51 38          	mov    WORD PTR [ecx+0x38],dx
  483a21:	0f 94 c0             	sete   al
  483a24:	66 89 51 3a          	mov    WORD PTR [ecx+0x3a],dx
  483a28:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  483a2b:	24 01                	and    al,0x1
  483a2d:	80 e2 ef             	and    dl,0xef
  483a30:	c0 e0 04             	shl    al,0x4
  483a33:	0a c2                	or     al,dl
  483a35:	83 c7 60             	add    edi,0x60
  483a38:	0c 0c                	or     al,0xc
  483a3a:	45                   	inc    ebp
  483a3b:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  483a3e:	8b 06                	mov    eax,DWORD PTR [esi]
  483a40:	3b e8                	cmp    ebp,eax
  483a42:	0f 82 b4 fe ff ff    	jb     0x4838fc
  483a48:	5b                   	pop    ebx
  483a49:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  483a4d:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  483a53:	8b 86 9c 00 00 00    	mov    eax,DWORD PTR [esi+0x9c]
  483a59:	6a 00                	push   0x0
  483a5b:	51                   	push   ecx
  483a5c:	d9 1c 24             	fstp   DWORD PTR [esp]
  483a5f:	50                   	push   eax
  483a60:	e8 34 dd f7 ff       	call   0x401799
  483a65:	d9 44 24 60          	fld    DWORD PTR [esp+0x60]
  483a69:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  483a6f:	83 c4 0c             	add    esp,0xc
  483a72:	5d                   	pop    ebp
  483a73:	df e0                	fnstsw ax
  483a75:	f6 c4 40             	test   ah,0x40
  483a78:	74 0b                	je     0x483a85
  483a7a:	6a 01                	push   0x1
  483a7c:	56                   	push   esi
  483a7d:	e8 8d da f7 ff       	call   0x40150f
  483a82:	83 c4 08             	add    esp,0x8
  483a85:	5f                   	pop    edi
  483a86:	5e                   	pop    esi
  483a87:	83 c4 44             	add    esp,0x44
  483a8a:	c3                   	ret
  483a8b:	d9 01                	fld    DWORD PTR [ecx]
  483a8d:	dc 05 70 74 4c 00    	fadd   QWORD PTR ds:0x4c7470
  483a93:	d9 19                	fstp   DWORD PTR [ecx]
  483a95:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  483a98:	03 c7                	add    eax,edi
  483a9a:	8b c8                	mov    ecx,eax
  483a9c:	db 40 48             	fild   DWORD PTR [eax+0x48]
  483a9f:	8b 11                	mov    edx,DWORD PTR [ecx]
  483aa1:	89 54 24 48          	mov    DWORD PTR [esp+0x48],edx
  483aa5:	da 70 4c             	fidiv  DWORD PTR [eax+0x4c]
  483aa8:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  483aab:	89 54 24 4c          	mov    DWORD PTR [esp+0x4c],edx
  483aaf:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  483ab2:	89 4c 24 50          	mov    DWORD PTR [esp+0x50],ecx
  483ab6:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  483abc:	d8 48 40             	fmul   DWORD PTR [eax+0x40]
  483abf:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  483ac5:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  483ac9:	e9 d0 fe ff ff       	jmp    0x48399e
  483ace:	90                   	nop
  483acf:	90                   	nop
  483ad0:	cc                   	int3
  483ad1:	cc                   	int3
  483ad2:	cc                   	int3
  483ad3:	cc                   	int3
  483ad4:	cc                   	int3
  483ad5:	cc                   	int3
  483ad6:	cc                   	int3
  483ad7:	cc                   	int3
  483ad8:	cc                   	int3
  483ad9:	cc                   	int3
  483ada:	cc                   	int3
  483adb:	cc                   	int3
  483adc:	cc                   	int3
  483add:	cc                   	int3
  483ade:	cc                   	int3
  483adf:	cc                   	int3
  483ae0:	cc                   	int3
  483ae1:	cc                   	int3
  483ae2:	cc                   	int3
  483ae3:	cc                   	int3
  483ae4:	cc                   	int3
  483ae5:	cc                   	int3
  483ae6:	cc                   	int3
  483ae7:	cc                   	int3
  483ae8:	cc                   	int3
  483ae9:	cc                   	int3
  483aea:	cc                   	int3
  483aeb:	cc                   	int3
  483aec:	cc                   	int3
  483aed:	cc                   	int3
  483aee:	cc                   	int3
  483aef:	cc                   	int3
  483af0:	cc                   	int3
  483af1:	cc                   	int3
  483af2:	cc                   	int3
  483af3:	cc                   	int3
  483af4:	cc                   	int3
  483af5:	cc                   	int3
  483af6:	cc                   	int3
  483af7:	cc                   	int3
  483af8:	cc                   	int3
  483af9:	cc                   	int3
  483afa:	cc                   	int3
  483afb:	cc                   	int3
  483afc:	cc                   	int3
  483afd:	cc                   	int3
  483afe:	cc                   	int3
  483aff:	cc                   	int3
  483b00:	cc                   	int3
  483b01:	cc                   	int3
  483b02:	cc                   	int3
  483b03:	cc                   	int3
  483b04:	cc                   	int3
  483b05:	cc                   	int3
  483b06:	cc                   	int3
  483b07:	cc                   	int3
  483b08:	cc                   	int3
  483b09:	cc                   	int3
  483b0a:	cc                   	int3
  483b0b:	cc                   	int3
  483b0c:	cc                   	int3
  483b0d:	cc                   	int3
  483b0e:	cc                   	int3
  483b0f:	cc                   	int3
  483b10:	cc                   	int3
  483b11:	cc                   	int3
  483b12:	cc                   	int3
  483b13:	cc                   	int3
  483b14:	cc                   	int3
  483b15:	cc                   	int3
  483b16:	cc                   	int3
  483b17:	cc                   	int3
  483b18:	cc                   	int3
  483b19:	cc                   	int3
  483b1a:	cc                   	int3
  483b1b:	cc                   	int3
  483b1c:	cc                   	int3
  483b1d:	cc                   	int3
  483b1e:	cc                   	int3
  483b1f:	cc                   	int3
  483b20:	cc                   	int3
  483b21:	cc                   	int3
  483b22:	cc                   	int3
  483b23:	cc                   	int3
  483b24:	cc                   	int3
  483b25:	cc                   	int3
  483b26:	cc                   	int3
  483b27:	cc                   	int3
  483b28:	cc                   	int3
  483b29:	cc                   	int3
  483b2a:	cc                   	int3
  483b2b:	cc                   	int3
  483b2c:	cc                   	int3
  483b2d:	cc                   	int3
  483b2e:	cc                   	int3
  483b2f:	cc                   	int3
  483b30:	cc                   	int3
  483b31:	cc                   	int3
  483b32:	cc                   	int3
  483b33:	cc                   	int3
  483b34:	cc                   	int3
  483b35:	cc                   	int3
  483b36:	cc                   	int3
  483b37:	cc                   	int3
  483b38:	cc                   	int3
  483b39:	cc                   	int3
  483b3a:	cc                   	int3
  483b3b:	cc                   	int3
  483b3c:	cc                   	int3
  483b3d:	cc                   	int3
  483b3e:	cc                   	int3
  483b3f:	cc                   	int3
  483b40:	cc                   	int3
  483b41:	cc                   	int3
  483b42:	cc                   	int3
  483b43:	cc                   	int3
  483b44:	cc                   	int3
  483b45:	cc                   	int3
  483b46:	cc                   	int3
  483b47:	cc                   	int3
  483b48:	cc                   	int3
  483b49:	cc                   	int3
  483b4a:	cc                   	int3
  483b4b:	cc                   	int3
  483b4c:	cc                   	int3
  483b4d:	cc                   	int3
  483b4e:	cc                   	int3
  483b4f:	cc                   	int3
  483b50:	cc                   	int3
  483b51:	cc                   	int3
  483b52:	cc                   	int3
  483b53:	cc                   	int3
  483b54:	cc                   	int3
  483b55:	cc                   	int3
  483b56:	cc                   	int3
  483b57:	cc                   	int3
  483b58:	cc                   	int3
  483b59:	cc                   	int3
  483b5a:	cc                   	int3
  483b5b:	cc                   	int3
  483b5c:	cc                   	int3
  483b5d:	cc                   	int3
  483b5e:	cc                   	int3
  483b5f:	cc                   	int3
  483b60:	cc                   	int3
  483b61:	cc                   	int3
  483b62:	cc                   	int3
  483b63:	cc                   	int3
  483b64:	cc                   	int3
  483b65:	cc                   	int3
  483b66:	cc                   	int3
  483b67:	cc                   	int3
  483b68:	cc                   	int3
  483b69:	cc                   	int3
  483b6a:	cc                   	int3
  483b6b:	cc                   	int3
  483b6c:	cc                   	int3
  483b6d:	cc                   	int3
  483b6e:	cc                   	int3
  483b6f:	cc                   	int3
  483b70:	cc                   	int3
  483b71:	cc                   	int3
  483b72:	cc                   	int3
  483b73:	cc                   	int3
  483b74:	cc                   	int3
  483b75:	cc                   	int3
  483b76:	cc                   	int3
  483b77:	cc                   	int3
  483b78:	cc                   	int3
  483b79:	cc                   	int3
  483b7a:	cc                   	int3
  483b7b:	cc                   	int3
  483b7c:	cc                   	int3
  483b7d:	cc                   	int3
  483b7e:	cc                   	int3
  483b7f:	cc                   	int3
  483b80:	cc                   	int3
  483b81:	cc                   	int3
  483b82:	cc                   	int3
  483b83:	cc                   	int3
  483b84:	cc                   	int3
  483b85:	cc                   	int3
  483b86:	cc                   	int3
  483b87:	cc                   	int3
  483b88:	cc                   	int3
  483b89:	cc                   	int3
  483b8a:	cc                   	int3
  483b8b:	cc                   	int3
  483b8c:	cc                   	int3
  483b8d:	cc                   	int3
  483b8e:	cc                   	int3
  483b8f:	cc                   	int3
  483b90:	cc                   	int3
  483b91:	cc                   	int3
  483b92:	cc                   	int3
  483b93:	cc                   	int3
  483b94:	cc                   	int3
  483b95:	cc                   	int3
  483b96:	cc                   	int3
  483b97:	cc                   	int3
  483b98:	cc                   	int3
  483b99:	cc                   	int3
  483b9a:	cc                   	int3
  483b9b:	cc                   	int3
  483b9c:	cc                   	int3
  483b9d:	cc                   	int3
  483b9e:	cc                   	int3
  483b9f:	cc                   	int3
  483ba0:	cc                   	int3
  483ba1:	cc                   	int3
  483ba2:	cc                   	int3
  483ba3:	cc                   	int3
  483ba4:	cc                   	int3
  483ba5:	cc                   	int3
  483ba6:	cc                   	int3
  483ba7:	cc                   	int3
  483ba8:	cc                   	int3
  483ba9:	cc                   	int3
  483baa:	cc                   	int3
  483bab:	cc                   	int3
  483bac:	cc                   	int3
  483bad:	cc                   	int3
  483bae:	cc                   	int3
  483baf:	cc                   	int3
  483bb0:	cc                   	int3
  483bb1:	cc                   	int3
  483bb2:	cc                   	int3
  483bb3:	cc                   	int3
  483bb4:	cc                   	int3
  483bb5:	cc                   	int3
  483bb6:	cc                   	int3
  483bb7:	cc                   	int3
  483bb8:	cc                   	int3
  483bb9:	cc                   	int3
  483bba:	cc                   	int3
  483bbb:	cc                   	int3
  483bbc:	cc                   	int3
  483bbd:	cc                   	int3
  483bbe:	cc                   	int3
  483bbf:	cc                   	int3
  483bc0:	cc                   	int3
  483bc1:	cc                   	int3
  483bc2:	cc                   	int3
  483bc3:	cc                   	int3
  483bc4:	cc                   	int3
  483bc5:	cc                   	int3
  483bc6:	cc                   	int3
  483bc7:	cc                   	int3
  483bc8:	cc                   	int3
  483bc9:	cc                   	int3
  483bca:	cc                   	int3
  483bcb:	cc                   	int3
  483bcc:	cc                   	int3
  483bcd:	cc                   	int3
  483bce:	cc                   	int3
  483bcf:	cc                   	int3
  483bd0:	cc                   	int3
  483bd1:	cc                   	int3
  483bd2:	cc                   	int3
  483bd3:	cc                   	int3
  483bd4:	cc                   	int3
  483bd5:	cc                   	int3
  483bd6:	cc                   	int3
  483bd7:	cc                   	int3
  483bd8:	cc                   	int3
  483bd9:	cc                   	int3
  483bda:	cc                   	int3
  483bdb:	cc                   	int3
  483bdc:	cc                   	int3
  483bdd:	cc                   	int3
  483bde:	cc                   	int3
  483bdf:	cc                   	int3
  483be0:	83 ec 30             	sub    esp,0x30
  483be3:	33 c0                	xor    eax,eax
  483be5:	b9 c0 d5 58 00       	mov    ecx,0x58d5c0
  483bea:	53                   	push   ebx
  483beb:	55                   	push   ebp
  483bec:	56                   	push   esi
  483bed:	57                   	push   edi
  483bee:	83 39 00             	cmp    DWORD PTR [ecx],0x0
  483bf1:	0f 84 24 02 00 00    	je     0x483e1b
  483bf7:	81 c1 e0 00 00 00    	add    ecx,0xe0
  483bfd:	40                   	inc    eax
  483bfe:	81 f9 c0 95 5a 00    	cmp    ecx,0x5a95c0
  483c04:	7c e8                	jl     0x483bee
  483c06:	68 24 df 4d 00       	push   0x4ddf24
  483c0b:	e8 d4 e5 f7 ff       	call   0x4021e4
  483c10:	83 c4 04             	add    esp,0x4
  483c13:	83 cd ff             	or     ebp,0xffffffff
  483c16:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  483c1a:	d8 64 24 5c          	fsub   DWORD PTR [esp+0x5c]
  483c1e:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  483c25:	c7 44 24 7c 14 00 00 	mov    DWORD PTR [esp+0x7c],0x14
  483c2c:	00 
  483c2d:	2b dd                	sub    ebx,ebp
  483c2f:	c1 e3 05             	shl    ebx,0x5
  483c32:	d9 54 24 10          	fst    DWORD PTR [esp+0x10]
  483c36:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  483c3a:	d8 64 24 60          	fsub   DWORD PTR [esp+0x60]
  483c3e:	c7 83 38 d6 58 00 03 	mov    DWORD PTR [ebx+0x58d638],0x3
  483c45:	00 00 00 
  483c48:	d9 54 24 14          	fst    DWORD PTR [esp+0x14]
  483c4c:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  483c50:	d8 64 24 64          	fsub   DWORD PTR [esp+0x64]
  483c54:	d9 54 24 18          	fst    DWORD PTR [esp+0x18]
  483c58:	d9 c0                	fld    st(0)
  483c5a:	d8 c9                	fmul   st,st(1)
  483c5c:	d9 c2                	fld    st(2)
  483c5e:	d8 cb                	fmul   st,st(3)
  483c60:	de c1                	faddp  st(1),st
  483c62:	d9 c3                	fld    st(3)
  483c64:	d8 cc                	fmul   st,st(4)
  483c66:	de c1                	faddp  st(1),st
  483c68:	d9 fa                	fsqrt
  483c6a:	dc 0d 18 7b 4c 00    	fmul   QWORD PTR ds:0x4c7b18
  483c70:	e8 cb f3 02 00       	call   0x4b3040
  483c75:	dd d8                	fstp   st(0)
  483c77:	dd d8                	fstp   st(0)
  483c79:	83 f8 10             	cmp    eax,0x10
  483c7c:	89 44 24 78          	mov    DWORD PTR [esp+0x78],eax
  483c80:	dd d8                	fstp   st(0)
  483c82:	76 09                	jbe    0x483c8d
  483c84:	b8 10 00 00 00       	mov    eax,0x10
  483c89:	89 44 24 78          	mov    DWORD PTR [esp+0x78],eax
  483c8d:	6a 00                	push   0x0
  483c8f:	6a 00                	push   0x0
  483c91:	6a 00                	push   0x0
  483c93:	50                   	push   eax
  483c94:	68 23 10 40 00       	push   0x401023
  483c99:	68 43 1d 40 00       	push   0x401d43
  483c9e:	83 ec 68             	sub    esp,0x68
  483ca1:	b9 1a 00 00 00       	mov    ecx,0x1a
  483ca6:	8b fc                	mov    edi,esp
  483ca8:	8d b4 24 c4 00 00 00 	lea    esi,[esp+0xc4]
  483caf:	6a 01                	push   0x1
  483cb1:	8d 93 a8 d5 58 00    	lea    edx,[ebx+0x58d5a8]
  483cb7:	50                   	push   eax
  483cb8:	52                   	push   edx
  483cb9:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  483cbb:	e8 14 d7 f7 ff       	call   0x4013d4
  483cc0:	8b 93 10 d6 58 00    	mov    edx,DWORD PTR [ebx+0x58d610]
  483cc6:	8d 84 24 b4 00 00 00 	lea    eax,[esp+0xb4]
  483ccd:	8d 8c 24 c0 00 00 00 	lea    ecx,[esp+0xc0]
  483cd4:	50                   	push   eax
  483cd5:	51                   	push   ecx
  483cd6:	52                   	push   edx
  483cd7:	c7 84 24 cc 00 00 00 	mov    DWORD PTR [esp+0xcc],0xc7800880
  483cde:	80 08 80 c7 
  483ce2:	c7 84 24 d0 00 00 00 	mov    DWORD PTR [esp+0xd0],0xc7800880
  483ce9:	80 08 80 c7 
  483ced:	c7 84 24 d4 00 00 00 	mov    DWORD PTR [esp+0xd4],0xc7800880
  483cf4:	80 08 80 c7 
  483cf8:	c7 84 24 c0 00 00 00 	mov    DWORD PTR [esp+0xc0],0x47800880
  483cff:	80 08 80 47 
  483d03:	c7 84 24 c4 00 00 00 	mov    DWORD PTR [esp+0xc4],0x47800880
  483d0a:	80 08 80 47 
  483d0e:	c7 84 24 c8 00 00 00 	mov    DWORD PTR [esp+0xc8],0x47800880
  483d15:	80 08 80 47 
  483d19:	e8 dc d3 f7 ff       	call   0x4010fa
  483d1e:	d9 84 24 f4 00 00 00 	fld    DWORD PTR [esp+0xf4]
  483d25:	d8 84 24 e8 00 00 00 	fadd   DWORD PTR [esp+0xe8]
  483d2c:	d9 84 24 f8 00 00 00 	fld    DWORD PTR [esp+0xf8]
  483d33:	d8 84 24 ec 00 00 00 	fadd   DWORD PTR [esp+0xec]
  483d3a:	8b 8c 24 ac 00 00 00 	mov    ecx,DWORD PTR [esp+0xac]
  483d41:	8b 94 24 b0 00 00 00 	mov    edx,DWORD PTR [esp+0xb0]
  483d48:	81 c4 98 00 00 00    	add    esp,0x98
  483d4e:	89 54 24 4c          	mov    DWORD PTR [esp+0x4c],edx
  483d52:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  483d56:	89 4c 24 48          	mov    DWORD PTR [esp+0x48],ecx
  483d5a:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  483d5e:	d9 44 24 64          	fld    DWORD PTR [esp+0x64]
  483d62:	d8 44 24 58          	fadd   DWORD PTR [esp+0x58]
  483d66:	6a 00                	push   0x0
  483d68:	6a 00                	push   0x0
  483d6a:	51                   	push   ecx
  483d6b:	89 44 24 50          	mov    DWORD PTR [esp+0x50],eax
  483d6f:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  483d73:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  483d79:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  483d7d:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  483d81:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  483d87:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  483d8b:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  483d8f:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  483d95:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  483d99:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  483d9d:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  483da1:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  483da5:	d9 c0                	fld    st(0)
  483da7:	d8 c9                	fmul   st,st(1)
  483da9:	d9 c2                	fld    st(2)
  483dab:	d8 cb                	fmul   st,st(3)
  483dad:	de c1                	faddp  st(1),st
  483daf:	d9 c3                	fld    st(3)
  483db1:	d8 cc                	fmul   st,st(4)
  483db3:	de c1                	faddp  st(1),st
  483db5:	d9 fa                	fsqrt
  483db7:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  483dbd:	dd db                	fstp   st(3)
  483dbf:	dd d8                	fstp   st(0)
  483dc1:	dd d8                	fstp   st(0)
  483dc3:	d9 1c 24             	fstp   DWORD PTR [esp]
  483dc6:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  483dca:	d8 4c 24 58          	fmul   DWORD PTR [esp+0x58]
  483dce:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  483dd2:	d8 4c 24 54          	fmul   DWORD PTR [esp+0x54]
  483dd6:	de c1                	faddp  st(1),st
  483dd8:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  483ddc:	d8 4c 24 50          	fmul   DWORD PTR [esp+0x50]
  483de0:	de c1                	faddp  st(1),st
  483de2:	51                   	push   ecx
  483de3:	8d 44 24 2c          	lea    eax,[esp+0x2c]
  483de7:	d9 fa                	fsqrt
  483de9:	dc 0d 70 74 4c 00    	fmul   QWORD PTR ds:0x4c7470
  483def:	d9 1c 24             	fstp   DWORD PTR [esp]
  483df2:	50                   	push   eax
  483df3:	6a 01                	push   0x1
  483df5:	68 14 e1 4d 00       	push   0x4de114
  483dfa:	e8 e7 eb f7 ff       	call   0x4029e6
  483dff:	83 c4 08             	add    esp,0x8
  483e02:	50                   	push   eax
  483e03:	e8 d8 d8 f7 ff       	call   0x4016e0
  483e08:	83 c4 18             	add    esp,0x18
  483e0b:	89 83 44 d6 58 00    	mov    DWORD PTR [ebx+0x58d644],eax
  483e11:	8b c5                	mov    eax,ebp
  483e13:	5f                   	pop    edi
  483e14:	5e                   	pop    esi
  483e15:	5d                   	pop    ebp
  483e16:	5b                   	pop    ebx
  483e17:	83 c4 30             	add    esp,0x30
  483e1a:	c3                   	ret
  483e1b:	8d 0c c5 00 00 00 00 	lea    ecx,[eax*8+0x0]
  483e22:	2b c8                	sub    ecx,eax
  483e24:	c1 e1 05             	shl    ecx,0x5
  483e27:	c7 81 c0 d5 58 00 01 	mov    DWORD PTR [ecx+0x58d5c0],0x1
  483e2e:	00 00 00 
  483e31:	89 81 34 d6 58 00    	mov    DWORD PTR [ecx+0x58d634],eax
  483e37:	3b 05 7c b2 5a 00    	cmp    eax,DWORD PTR ds:0x5ab27c
  483e3d:	7e 05                	jle    0x483e44
  483e3f:	a3 7c b2 5a 00       	mov    ds:0x5ab27c,eax
  483e44:	66 0f be 0d b0 95 5a 	movsx  cx,BYTE PTR ds:0x5a95b0
  483e4b:	00 
  483e4c:	66                   	data16
  483e4d:	89                   	.byte 0x89
  483e4e:	0c 45                	or     al,0x45
