
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047a390 <.text+0x79390>:
  47a390:	83 ec 28             	sub    esp,0x28
  47a393:	53                   	push   ebx
  47a394:	55                   	push   ebp
  47a395:	56                   	push   esi
  47a396:	57                   	push   edi
  47a397:	e8 2a 74 f8 ff       	call   0x4017c6
  47a39c:	dc 0d b0 71 4c 00    	fmul   QWORD PTR ds:0x4c71b0
  47a3a2:	e8 99 8c 03 00       	call   0x4b3040
  47a3a7:	8b 74 24 3c          	mov    esi,DWORD PTR [esp+0x3c]
  47a3ab:	33 db                	xor    ebx,ebx
  47a3ad:	89 46 48             	mov    DWORD PTR [esi+0x48],eax
  47a3b0:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47a3b3:	83 f8 ff             	cmp    eax,0xffffffff
  47a3b6:	89 5e 40             	mov    DWORD PTR [esi+0x40],ebx
  47a3b9:	0f 85 98 00 00 00    	jne    0x47a457
  47a3bf:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  47a3c3:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  47a3c6:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  47a3c9:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a3cd:	e8 f4 73 f8 ff       	call   0x4017c6
  47a3d2:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a3d6:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  47a3d9:	d9 1e                	fstp   DWORD PTR [esi]
  47a3db:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  47a3de:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  47a3e1:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a3e5:	e8 dc 73 f8 ff       	call   0x4017c6
  47a3ea:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a3ee:	8b ce                	mov    ecx,esi
  47a3f0:	53                   	push   ebx
  47a3f1:	6a 01                	push   0x1
  47a3f3:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  47a3f6:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47a3f9:	8b 47 1c             	mov    eax,DWORD PTR [edi+0x1c]
  47a3fc:	89 46 04             	mov    DWORD PTR [esi+0x4],eax
  47a3ff:	8b 11                	mov    edx,DWORD PTR [ecx]
  47a401:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  47a405:	8d 54 24 24          	lea    edx,[esp+0x24]
  47a409:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  47a40c:	52                   	push   edx
  47a40d:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  47a411:	8d 44 24 1c          	lea    eax,[esp+0x1c]
  47a415:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  47a418:	50                   	push   eax
  47a419:	89 4c 24 28          	mov    DWORD PTR [esp+0x28],ecx
  47a41d:	e8 da 6f f8 ff       	call   0x4013fc
  47a422:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  47a425:	83 c4 10             	add    esp,0x10
  47a428:	85 c0                	test   eax,eax
  47a42a:	74 16                	je     0x47a442
  47a42c:	d8 64 24 14          	fsub   DWORD PTR [esp+0x14]
  47a430:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a434:	e8 8d 73 f8 ff       	call   0x4017c6
  47a439:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a43d:	d8 6f 1c             	fsubr  DWORD PTR [edi+0x1c]
  47a440:	eb 27                	jmp    0x47a469
  47a442:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  47a445:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a449:	e8 78 73 f8 ff       	call   0x4017c6
  47a44e:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a452:	d8 6f 1c             	fsubr  DWORD PTR [edi+0x1c]
  47a455:	eb 12                	jmp    0x47a469
  47a457:	e8 6a 73 f8 ff       	call   0x4017c6
  47a45c:	dc 0d b0 71 4c 00    	fmul   QWORD PTR ds:0x4c71b0
  47a462:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  47a466:	d8 47 1c             	fadd   DWORD PTR [edi+0x1c]
  47a469:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  47a46c:	c7 46 10 00 00 28 c0 	mov    DWORD PTR [esi+0x10],0xc0280000
  47a473:	89 5e 0c             	mov    DWORD PTR [esi+0xc],ebx
  47a476:	89 5e 14             	mov    DWORD PTR [esi+0x14],ebx
  47a479:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  47a47c:	d8 0d 9c 74 4c 00    	fmul   DWORD PTR ds:0x4c749c
  47a482:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  47a485:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  47a488:	d8 0d 9c 74 4c 00    	fmul   DWORD PTR ds:0x4c749c
  47a48e:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  47a491:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  47a494:	d8 0d 9c 74 4c 00    	fmul   DWORD PTR ds:0x4c749c
  47a49a:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  47a49d:	e8 24 73 f8 ff       	call   0x4017c6
  47a4a2:	dc 0d d8 78 4c 00    	fmul   QWORD PTR ds:0x4c78d8
  47a4a8:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  47a4ab:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  47a4ae:	dc 25 10 74 4c 00    	fsub   QWORD PTR ds:0x4c7410
  47a4b4:	d9 5e 1c             	fstp   DWORD PTR [esi+0x1c]
  47a4b7:	e8 0a 73 f8 ff       	call   0x4017c6
  47a4bc:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  47a4c2:	d8 05 74 72 4c 00    	fadd   DWORD PTR ds:0x4c7274
  47a4c8:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  47a4cb:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  47a4ce:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  47a4d1:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a4d5:	e8 ec 72 f8 ff       	call   0x4017c6
  47a4da:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a4de:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  47a4e1:	d9 1e                	fstp   DWORD PTR [esi]
  47a4e3:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  47a4e6:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  47a4e9:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47a4ed:	e8 d4 72 f8 ff       	call   0x4017c6
  47a4f2:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  47a4f6:	8b ce                	mov    ecx,esi
  47a4f8:	53                   	push   ebx
  47a4f9:	6a 01                	push   0x1
  47a4fb:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  47a4fe:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47a501:	8b 11                	mov    edx,DWORD PTR [ecx]
  47a503:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  47a507:	8b d6                	mov    edx,esi
  47a509:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  47a50c:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  47a510:	8d 46 30             	lea    eax,[esi+0x30]
  47a513:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  47a516:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  47a51a:	8b 0a                	mov    ecx,DWORD PTR [edx]
  47a51c:	89 08                	mov    DWORD PTR [eax],ecx
  47a51e:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  47a521:	89 48 04             	mov    DWORD PTR [eax+0x4],ecx
  47a524:	8d 4c 24 18          	lea    ecx,[esp+0x18]
  47a528:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  47a52b:	89 50 08             	mov    DWORD PTR [eax+0x8],edx
  47a52e:	8d 44 24 24          	lea    eax,[esp+0x24]
  47a532:	50                   	push   eax
  47a533:	51                   	push   ecx
  47a534:	e8 c3 6e f8 ff       	call   0x4013fc
  47a539:	83 c4 10             	add    esp,0x10
  47a53c:	85 c0                	test   eax,eax
  47a53e:	74 09                	je     0x47a549
  47a540:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  47a544:	89 56 34             	mov    DWORD PTR [esi+0x34],edx
  47a547:	eb 06                	jmp    0x47a54f
  47a549:	8b 47 10             	mov    eax,DWORD PTR [edi+0x10]
  47a54c:	89 46 34             	mov    DWORD PTR [esi+0x34],eax
  47a54f:	8d 6f 5c             	lea    ebp,[edi+0x5c]
  47a552:	8d 5f 50             	lea    ebx,[edi+0x50]
  47a555:	56                   	push   esi
  47a556:	55                   	push   ebp
  47a557:	53                   	push   ebx
  47a558:	e8 a8 83 f8 ff       	call   0x402905
  47a55d:	8d 46 30             	lea    eax,[esi+0x30]
  47a560:	50                   	push   eax
  47a561:	55                   	push   ebp
  47a562:	53                   	push   ebx
  47a563:	e8 9d 83 f8 ff       	call   0x402905
  47a568:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  47a56b:	55                   	push   ebp
  47a56c:	53                   	push   ebx
  47a56d:	51                   	push   ecx
  47a56e:	e8 87 6b f8 ff       	call   0x4010fa
  47a573:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47a576:	83 c4 24             	add    esp,0x24
  47a579:	83 f8 ff             	cmp    eax,0xffffffff
  47a57c:	75 45                	jne    0x47a5c3
  47a57e:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47a585:	8b 15 f8 cb 58 00    	mov    edx,DWORD PTR ds:0x58cbf8
  47a58b:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  47a58e:	52                   	push   edx
  47a58f:	50                   	push   eax
  47a590:	e8 e8 83 f8 ff       	call   0x40297d
  47a595:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47a598:	c7 40 34 00 00 00 00 	mov    DWORD PTR [eax+0x34],0x0
  47a59f:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  47a5a2:	83 c4 08             	add    esp,0x8
  47a5a5:	c6 41 3e 01          	mov    BYTE PTR [ecx+0x3e],0x1
  47a5a9:	d9 46 3c             	fld    DWORD PTR [esi+0x3c]
  47a5ac:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  47a5b2:	8b 76 54             	mov    esi,DWORD PTR [esi+0x54]
  47a5b5:	d9 54 24 40          	fst    DWORD PTR [esp+0x40]
  47a5b9:	8b 54 24 40          	mov    edx,DWORD PTR [esp+0x40]
  47a5bd:	d9 5e 1c             	fstp   DWORD PTR [esi+0x1c]
  47a5c0:	89 56 20             	mov    DWORD PTR [esi+0x20],edx
  47a5c3:	5f                   	pop    edi
  47a5c4:	5e                   	pop    esi
  47a5c5:	5d                   	pop    ebp
  47a5c6:	5b                   	pop    ebx
  47a5c7:	83 c4 28             	add    esp,0x28
  47a5ca:	c3                   	ret
  47a5cb:	90                   	nop
  47a5cc:	90                   	nop
  47a5cd:	90                   	nop
  47a5ce:	90                   	nop
  47a5cf:	90                   	nop
  47a5d0:	cc                   	int3
  47a5d1:	cc                   	int3
  47a5d2:	cc                   	int3
  47a5d3:	cc                   	int3
  47a5d4:	cc                   	int3
  47a5d5:	cc                   	int3
  47a5d6:	cc                   	int3
  47a5d7:	cc                   	int3
  47a5d8:	cc                   	int3
  47a5d9:	cc                   	int3
  47a5da:	cc                   	int3
  47a5db:	cc                   	int3
  47a5dc:	cc                   	int3
  47a5dd:	cc                   	int3
  47a5de:	cc                   	int3
  47a5df:	cc                   	int3
  47a5e0:	cc                   	int3
  47a5e1:	cc                   	int3
  47a5e2:	cc                   	int3
  47a5e3:	cc                   	int3
  47a5e4:	cc                   	int3
  47a5e5:	cc                   	int3
  47a5e6:	cc                   	int3
  47a5e7:	cc                   	int3
  47a5e8:	cc                   	int3
  47a5e9:	cc                   	int3
  47a5ea:	cc                   	int3
  47a5eb:	cc                   	int3
  47a5ec:	cc                   	int3
  47a5ed:	cc                   	int3
  47a5ee:	cc                   	int3
  47a5ef:	cc                   	int3
  47a5f0:	cc                   	int3
  47a5f1:	cc                   	int3
  47a5f2:	cc                   	int3
  47a5f3:	cc                   	int3
  47a5f4:	cc                   	int3
  47a5f5:	cc                   	int3
  47a5f6:	cc                   	int3
  47a5f7:	cc                   	int3
  47a5f8:	cc                   	int3
  47a5f9:	cc                   	int3
  47a5fa:	cc                   	int3
  47a5fb:	cc                   	int3
  47a5fc:	cc                   	int3
  47a5fd:	cc                   	int3
  47a5fe:	cc                   	int3
  47a5ff:	cc                   	int3
  47a600:	cc                   	int3
  47a601:	cc                   	int3
  47a602:	cc                   	int3
  47a603:	cc                   	int3
  47a604:	cc                   	int3
  47a605:	cc                   	int3
  47a606:	cc                   	int3
  47a607:	cc                   	int3
  47a608:	cc                   	int3
  47a609:	cc                   	int3
  47a60a:	cc                   	int3
  47a60b:	cc                   	int3
  47a60c:	cc                   	int3
  47a60d:	cc                   	int3
  47a60e:	cc                   	int3
  47a60f:	cc                   	int3
  47a610:	cc                   	int3
  47a611:	cc                   	int3
  47a612:	cc                   	int3
  47a613:	cc                   	int3
  47a614:	cc                   	int3
  47a615:	cc                   	int3
  47a616:	cc                   	int3
  47a617:	cc                   	int3
  47a618:	cc                   	int3
  47a619:	cc                   	int3
  47a61a:	cc                   	int3
  47a61b:	cc                   	int3
  47a61c:	cc                   	int3
  47a61d:	cc                   	int3
  47a61e:	cc                   	int3
  47a61f:	cc                   	int3
  47a620:	cc                   	int3
  47a621:	cc                   	int3
  47a622:	cc                   	int3
  47a623:	cc                   	int3
  47a624:	cc                   	int3
  47a625:	cc                   	int3
  47a626:	cc                   	int3
  47a627:	cc                   	int3
  47a628:	cc                   	int3
  47a629:	cc                   	int3
  47a62a:	cc                   	int3
  47a62b:	cc                   	int3
  47a62c:	cc                   	int3
  47a62d:	cc                   	int3
  47a62e:	cc                   	int3
  47a62f:	cc                   	int3
  47a630:	cc                   	int3
  47a631:	cc                   	int3
  47a632:	cc                   	int3
  47a633:	cc                   	int3
  47a634:	cc                   	int3
  47a635:	cc                   	int3
  47a636:	cc                   	int3
  47a637:	cc                   	int3
  47a638:	cc                   	int3
  47a639:	cc                   	int3
  47a63a:	cc                   	int3
  47a63b:	cc                   	int3
  47a63c:	cc                   	int3
  47a63d:	cc                   	int3
  47a63e:	cc                   	int3
  47a63f:	cc                   	int3
  47a640:	cc                   	int3
  47a641:	cc                   	int3
  47a642:	cc                   	int3
  47a643:	cc                   	int3
  47a644:	cc                   	int3
  47a645:	cc                   	int3
  47a646:	cc                   	int3
  47a647:	cc                   	int3
  47a648:	cc                   	int3
  47a649:	cc                   	int3
  47a64a:	cc                   	int3
  47a64b:	cc                   	int3
  47a64c:	cc                   	int3
  47a64d:	cc                   	int3
  47a64e:	cc                   	int3
  47a64f:	cc                   	int3
  47a650:	cc                   	int3
  47a651:	cc                   	int3
  47a652:	cc                   	int3
  47a653:	cc                   	int3
  47a654:	cc                   	int3
  47a655:	cc                   	int3
  47a656:	cc                   	int3
  47a657:	cc                   	int3
  47a658:	cc                   	int3
  47a659:	cc                   	int3
  47a65a:	cc                   	int3
  47a65b:	cc                   	int3
  47a65c:	cc                   	int3
  47a65d:	cc                   	int3
  47a65e:	cc                   	int3
  47a65f:	cc                   	int3
  47a660:	83 ec 0c             	sub    esp,0xc
  47a663:	53                   	push   ebx
  47a664:	57                   	push   edi
  47a665:	8b 7c 24 18          	mov    edi,DWORD PTR [esp+0x18]
  47a669:	8b 07                	mov    eax,DWORD PTR [edi]
  47a66b:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  47a66e:	3b c1                	cmp    eax,ecx
  47a670:	7d 23                	jge    0x47a695
  47a672:	8b 5f 14             	mov    ebx,DWORD PTR [edi+0x14]
  47a675:	8d 14 40             	lea    edx,[eax+eax*2]
  47a678:	c1 e2 05             	shl    edx,0x5
  47a67b:	8d 4f 1c             	lea    ecx,[edi+0x1c]
  47a67e:	03 d3                	add    edx,ebx
  47a680:	51                   	push   ecx
  47a681:	52                   	push   edx
  47a682:	e8 01 87 f8 ff       	call   0x402d88
  47a687:	a1 a8 d5 58 00       	mov    eax,ds:0x58d5a8
  47a68c:	83 c4 08             	add    esp,0x8
  47a68f:	40                   	inc    eax
  47a690:	a3 a8 d5 58 00       	mov    ds:0x58d5a8,eax
  47a695:	8b 07                	mov    eax,DWORD PTR [edi]
  47a697:	33 db                	xor    ebx,ebx
  47a699:	85 c0                	test   eax,eax
  47a69b:	0f 86 8a 01 00 00    	jbe    0x47a82b
  47a6a1:	55                   	push   ebp
  47a6a2:	33 ed                	xor    ebp,ebp
  47a6a4:	56                   	push   esi
  47a6a5:	89 6c 24 20          	mov    DWORD PTR [esp+0x20],ebp
  47a6a9:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47a6ac:	8b f5                	mov    esi,ebp
  47a6ae:	03 f2                	add    esi,edx
  47a6b0:	d9 06                	fld    DWORD PTR [esi]
  47a6b2:	d8 46 0c             	fadd   DWORD PTR [esi+0xc]
  47a6b5:	d9 1e                	fstp   DWORD PTR [esi]
  47a6b7:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  47a6ba:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  47a6bd:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  47a6c0:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  47a6c3:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  47a6c6:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47a6c9:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  47a6cc:	d8 46 18             	fadd   DWORD PTR [esi+0x18]
  47a6cf:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  47a6d2:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  47a6d5:	d8 46 1c             	fadd   DWORD PTR [esi+0x1c]
  47a6d8:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  47a6db:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  47a6de:	d8 46 20             	fadd   DWORD PTR [esi+0x20]
  47a6e1:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  47a6e4:	8b 47 14             	mov    eax,DWORD PTR [edi+0x14]
  47a6e7:	8b 4c 28 48          	mov    ecx,DWORD PTR [eax+ebp*1+0x48]
  47a6eb:	8d 44 28 48          	lea    eax,[eax+ebp*1+0x48]
  47a6ef:	41                   	inc    ecx
  47a6f0:	89 08                	mov    DWORD PTR [eax],ecx
  47a6f2:	8b 47 58             	mov    eax,DWORD PTR [edi+0x58]
  47a6f5:	40                   	inc    eax
  47a6f6:	89 47 58             	mov    DWORD PTR [edi+0x58],eax
  47a6f9:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  47a6fc:	d8 5e 34             	fcomp  DWORD PTR [esi+0x34]
  47a6ff:	df e0                	fnstsw ax
  47a701:	f6 c4 41             	test   ah,0x41
  47a704:	74 12                	je     0x47a718
  47a706:	8d 4f 1c             	lea    ecx,[edi+0x1c]
  47a709:	51                   	push   ecx
  47a70a:	56                   	push   esi
  47a70b:	e8 78 86 f8 ff       	call   0x402d88
  47a710:	83 c4 08             	add    esp,0x8
  47a713:	e9 ff 00 00 00       	jmp    0x47a817
  47a718:	8b d6                	mov    edx,esi
  47a71a:	8b 02                	mov    eax,DWORD PTR [edx]
  47a71c:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  47a720:	8b 46 48             	mov    eax,DWORD PTR [esi+0x48]
  47a723:	8b 6a 04             	mov    ebp,DWORD PTR [edx+0x4]
  47a726:	83 e0 7f             	and    eax,0x7f
  47a729:	c1 e0 04             	shl    eax,0x4
  47a72c:	8b 4a 08             	mov    ecx,DWORD PTR [edx+0x8]
  47a72f:	d9 04 85 e8 ab 58 00 	fld    DWORD PTR [eax*4+0x58abe8]
  47a736:	d8 0d 14 71 4c 00    	fmul   DWORD PTR ds:0x4c7114
  47a73c:	f6 c3 01             	test   bl,0x1
  47a73f:	89 4c 24 18          	mov    DWORD PTR [esp+0x18],ecx
  47a743:	74 0a                	je     0x47a74f
  47a745:	d8 44 24 10          	fadd   DWORD PTR [esp+0x10]
  47a749:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  47a74d:	eb 08                	jmp    0x47a757
  47a74f:	d8 44 24 18          	fadd   DWORD PTR [esp+0x18]
  47a753:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  47a757:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47a75a:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  47a75e:	f6 44 10 48 03       	test   BYTE PTR [eax+edx*1+0x48],0x3
  47a763:	75 6b                	jne    0x47a7d0
  47a765:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  47a768:	d8 66 34             	fsub   DWORD PTR [esi+0x34]
  47a76b:	d8 15 ec 74 4c 00    	fcom   DWORD PTR ds:0x4c74ec
  47a771:	df e0                	fnstsw ax
  47a773:	f6 c4 41             	test   ah,0x41
  47a776:	75 12                	jne    0x47a78a
  47a778:	dd d8                	fstp   st(0)
  47a77a:	d9 46 40             	fld    DWORD PTR [esi+0x40]
  47a77d:	d8 0d c4 75 4c 00    	fmul   DWORD PTR ds:0x4c75c4
  47a783:	e8 b8 88 03 00       	call   0x4b3040
  47a788:	eb 11                	jmp    0x47a79b
  47a78a:	dc 0d e8 78 4c 00    	fmul   QWORD PTR ds:0x4c78e8
  47a790:	dc 0d c0 71 4c 00    	fmul   QWORD PTR ds:0x4c71c0
  47a796:	e8 a5 88 03 00       	call   0x4b3040
  47a79b:	d9 46 40             	fld    DWORD PTR [esi+0x40]
  47a79e:	dc 1d 70 70 4c 00    	fcomp  QWORD PTR ds:0x4c7070
  47a7a4:	8b c8                	mov    ecx,eax
  47a7a6:	df e0                	fnstsw ax
  47a7a8:	f6 c4 01             	test   ah,0x1
  47a7ab:	74 0e                	je     0x47a7bb
  47a7ad:	d9 46 40             	fld    DWORD PTR [esi+0x40]
  47a7b0:	dc 05 70 74 4c 00    	fadd   QWORD PTR ds:0x4c7470
  47a7b6:	d9 5e 40             	fstp   DWORD PTR [esi+0x40]
  47a7b9:	eb 07                	jmp    0x47a7c2
  47a7bb:	c7 46 40 00 00 80 3f 	mov    DWORD PTR [esi+0x40],0x3f800000
  47a7c2:	8b 47 60             	mov    eax,DWORD PTR [edi+0x60]
  47a7c5:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  47a7c8:	c1 e1 18             	shl    ecx,0x18
  47a7cb:	0b c8                	or     ecx,eax
  47a7cd:	89 4a 34             	mov    DWORD PTR [edx+0x34],ecx
  47a7d0:	8b 54 24 10          	mov    edx,DWORD PTR [esp+0x10]
  47a7d4:	33 c0                	xor    eax,eax
  47a7d6:	8a 66 48             	mov    ah,BYTE PTR [esi+0x48]
  47a7d9:	8b 76 54             	mov    esi,DWORD PTR [esi+0x54]
  47a7dc:	8d 4e 0c             	lea    ecx,[esi+0xc]
  47a7df:	66 89 46 3c          	mov    WORD PTR [esi+0x3c],ax
  47a7e3:	89 11                	mov    DWORD PTR [ecx],edx
  47a7e5:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  47a7e9:	89 69 04             	mov    DWORD PTR [ecx+0x4],ebp
  47a7ec:	8b 6c 24 20          	mov    ebp,DWORD PTR [esp+0x20]
  47a7f0:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  47a7f3:	33 c9                	xor    ecx,ecx
  47a7f5:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  47a7fa:	66 89 4e 38          	mov    WORD PTR [esi+0x38],cx
  47a7fe:	0f 94 c0             	sete   al
  47a801:	66 89 4e 3a          	mov    WORD PTR [esi+0x3a],cx
  47a805:	8a 4e 3f             	mov    cl,BYTE PTR [esi+0x3f]
  47a808:	24 01                	and    al,0x1
  47a80a:	80 e1 ef             	and    cl,0xef
  47a80d:	c0 e0 04             	shl    al,0x4
  47a810:	0a c1                	or     al,cl
  47a812:	0c 0c                	or     al,0xc
  47a814:	88 46 3f             	mov    BYTE PTR [esi+0x3f],al
  47a817:	8b 07                	mov    eax,DWORD PTR [edi]
  47a819:	43                   	inc    ebx
  47a81a:	83 c5 60             	add    ebp,0x60
  47a81d:	3b d8                	cmp    ebx,eax
  47a81f:	89 6c 24 20          	mov    DWORD PTR [esp+0x20],ebp
  47a823:	0f 82 80 fe ff ff    	jb     0x47a6a9
  47a829:	5e                   	pop    esi
  47a82a:	5d                   	pop    ebp
  47a82b:	5f                   	pop    edi
  47a82c:	5b                   	pop    ebx
  47a82d:	83 c4 0c             	add    esp,0xc
  47a830:	c3                   	ret
  47a831:	90                   	nop
  47a832:	90                   	nop
  47a833:	90                   	nop
  47a834:	90                   	nop
  47a835:	90                   	nop
  47a836:	90                   	nop
  47a837:	90                   	nop
  47a838:	90                   	nop
  47a839:	90                   	nop
  47a83a:	90                   	nop
  47a83b:	90                   	nop
  47a83c:	90                   	nop
  47a83d:	90                   	nop
  47a83e:	90                   	nop
  47a83f:	90                   	nop
  47a840:	cc                   	int3
  47a841:	cc                   	int3
  47a842:	cc                   	int3
  47a843:	cc                   	int3
  47a844:	cc                   	int3
  47a845:	cc                   	int3
  47a846:	cc                   	int3
  47a847:	cc                   	int3
  47a848:	cc                   	int3
  47a849:	cc                   	int3
  47a84a:	cc                   	int3
  47a84b:	cc                   	int3
  47a84c:	cc                   	int3
  47a84d:	cc                   	int3
  47a84e:	cc                   	int3
  47a84f:	cc                   	int3
  47a850:	cc                   	int3
  47a851:	cc                   	int3
  47a852:	cc                   	int3
  47a853:	cc                   	int3
  47a854:	cc                   	int3
  47a855:	cc                   	int3
  47a856:	cc                   	int3
  47a857:	cc                   	int3
  47a858:	cc                   	int3
  47a859:	cc                   	int3
  47a85a:	cc                   	int3
  47a85b:	cc                   	int3
  47a85c:	cc                   	int3
  47a85d:	cc                   	int3
  47a85e:	cc                   	int3
  47a85f:	cc                   	int3
  47a860:	cc                   	int3
  47a861:	cc                   	int3
  47a862:	cc                   	int3
  47a863:	cc                   	int3
  47a864:	cc                   	int3
  47a865:	cc                   	int3
  47a866:	cc                   	int3
  47a867:	cc                   	int3
  47a868:	cc                   	int3
  47a869:	cc                   	int3
  47a86a:	cc                   	int3
  47a86b:	cc                   	int3
  47a86c:	cc                   	int3
  47a86d:	cc                   	int3
  47a86e:	cc                   	int3
  47a86f:	cc                   	int3
  47a870:	cc                   	int3
  47a871:	cc                   	int3
  47a872:	cc                   	int3
  47a873:	cc                   	int3
  47a874:	cc                   	int3
  47a875:	cc                   	int3
  47a876:	cc                   	int3
  47a877:	cc                   	int3
  47a878:	cc                   	int3
  47a879:	cc                   	int3
  47a87a:	cc                   	int3
  47a87b:	cc                   	int3
  47a87c:	cc                   	int3
  47a87d:	cc                   	int3
  47a87e:	cc                   	int3
  47a87f:	cc                   	int3
  47a880:	cc                   	int3
  47a881:	cc                   	int3
  47a882:	cc                   	int3
  47a883:	cc                   	int3
  47a884:	cc                   	int3
  47a885:	cc                   	int3
  47a886:	cc                   	int3
  47a887:	cc                   	int3
  47a888:	cc                   	int3
  47a889:	cc                   	int3
  47a88a:	cc                   	int3
  47a88b:	cc                   	int3
  47a88c:	cc                   	int3
  47a88d:	cc                   	int3
  47a88e:	cc                   	int3
  47a88f:	cc                   	int3
  47a890:	cc                   	int3
  47a891:	cc                   	int3
  47a892:	cc                   	int3
  47a893:	cc                   	int3
  47a894:	cc                   	int3
  47a895:	cc                   	int3
  47a896:	cc                   	int3
  47a897:	cc                   	int3
  47a898:	cc                   	int3
  47a899:	cc                   	int3
  47a89a:	cc                   	int3
  47a89b:	cc                   	int3
  47a89c:	cc                   	int3
  47a89d:	cc                   	int3
  47a89e:	cc                   	int3
  47a89f:	cc                   	int3
  47a8a0:	cc                   	int3
  47a8a1:	cc                   	int3
  47a8a2:	cc                   	int3
  47a8a3:	cc                   	int3
  47a8a4:	cc                   	int3
  47a8a5:	cc                   	int3
  47a8a6:	cc                   	int3
  47a8a7:	cc                   	int3
  47a8a8:	cc                   	int3
  47a8a9:	cc                   	int3
  47a8aa:	cc                   	int3
  47a8ab:	cc                   	int3
  47a8ac:	cc                   	int3
  47a8ad:	cc                   	int3
  47a8ae:	cc                   	int3
  47a8af:	cc                   	int3
  47a8b0:	cc                   	int3
  47a8b1:	cc                   	int3
  47a8b2:	cc                   	int3
  47a8b3:	cc                   	int3
  47a8b4:	cc                   	int3
  47a8b5:	cc                   	int3
  47a8b6:	cc                   	int3
  47a8b7:	cc                   	int3
  47a8b8:	cc                   	int3
  47a8b9:	cc                   	int3
  47a8ba:	cc                   	int3
  47a8bb:	cc                   	int3
  47a8bc:	cc                   	int3
  47a8bd:	cc                   	int3
  47a8be:	cc                   	int3
  47a8bf:	cc                   	int3
