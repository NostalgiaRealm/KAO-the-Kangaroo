
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00485400 <.text+0x84400>:
  485400:	83 ec 0c             	sub    esp,0xc
  485403:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  485407:	53                   	push   ebx
  485408:	56                   	push   esi
  485409:	8b 74 24 18          	mov    esi,DWORD PTR [esp+0x18]
  48540d:	57                   	push   edi
  48540e:	33 ff                	xor    edi,edi
  485410:	89 7e 48             	mov    DWORD PTR [esi+0x48],edi
  485413:	89 7e 4c             	mov    DWORD PTR [esi+0x4c],edi
  485416:	8b 48 34             	mov    ecx,DWORD PTR [eax+0x34]
  485419:	8b 50 40             	mov    edx,DWORD PTR [eax+0x40]
  48541c:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  485420:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  485424:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  485428:	89 54 24 0c          	mov    DWORD PTR [esp+0xc],edx
  48542c:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  485430:	8b 50 38             	mov    edx,DWORD PTR [eax+0x38]
  485433:	da 74 24 0c          	fidiv  DWORD PTR [esp+0xc]
  485437:	89 54 24 0c          	mov    DWORD PTR [esp+0xc],edx
  48543b:	8b 50 3c             	mov    edx,DWORD PTR [eax+0x3c]
  48543e:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  485442:	dc 05 08 71 4c 00    	fadd   QWORD PTR ds:0x4c7108
  485448:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  48544c:	89 54 24 0c          	mov    DWORD PTR [esp+0xc],edx
  485450:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  485454:	8b d6                	mov    edx,esi
  485456:	dc 0d 98 70 4c 00    	fmul   QWORD PTR ds:0x4c7098
  48545c:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  485460:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  485464:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  485468:	8b c8                	mov    ecx,eax
  48546a:	de f9                	fdivp  st(1),st
  48546c:	8b 19                	mov    ebx,DWORD PTR [ecx]
  48546e:	89 1a                	mov    DWORD PTR [edx],ebx
  485470:	8b 59 04             	mov    ebx,DWORD PTR [ecx+0x4]
  485473:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  485476:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  485479:	c7 46 44 80 80 80 00 	mov    DWORD PTR [esi+0x44],0x808080
  485480:	89 4a 08             	mov    DWORD PTR [edx+0x8],ecx
  485483:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  485486:	8b 56 04             	mov    edx,DWORD PTR [esi+0x4]
  485489:	83 f9 ff             	cmp    ecx,0xffffffff
  48548c:	89 56 04             	mov    DWORD PTR [esi+0x4],edx
  48548f:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  485493:	de c1                	faddp  st(1),st
  485495:	dc 0d 08 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a08
  48549b:	d9 c1                	fld    st(1)
  48549d:	d8 0d ec 74 4c 00    	fmul   DWORD PTR ds:0x4c74ec
  4854a3:	d9 c1                	fld    st(1)
  4854a5:	d9 fe                	fsin
  4854a7:	d9 c1                	fld    st(1)
  4854a9:	de c9                	fmulp  st(1),st
  4854ab:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  4854af:	d9 c9                	fxch   st(1)
  4854b1:	d9 ff                	fcos
  4854b3:	d9 c9                	fxch   st(1)
  4854b5:	de c9                	fmulp  st(1),st
  4854b7:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  4854bb:	d8 06                	fadd   DWORD PTR [esi]
  4854bd:	d9 1e                	fstp   DWORD PTR [esi]
  4854bf:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  4854c2:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  4854c5:	d8 0d 18 71 4c 00    	fmul   DWORD PTR ds:0x4c7118
  4854cb:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  4854ce:	75 27                	jne    0x4854f7
  4854d0:	bb 01 00 00 00       	mov    ebx,0x1
  4854d5:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  4854d8:	8b 0d 64 cc 58 00    	mov    ecx,DWORD PTR ds:0x58cc64
  4854de:	8b 50 4c             	mov    edx,DWORD PTR [eax+0x4c]
  4854e1:	51                   	push   ecx
  4854e2:	52                   	push   edx
  4854e3:	e8 95 d4 f7 ff       	call   0x40297d
  4854e8:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  4854eb:	89 78 34             	mov    DWORD PTR [eax+0x34],edi
  4854ee:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  4854f1:	83 c4 08             	add    esp,0x8
  4854f4:	88 58 3e             	mov    BYTE PTR [eax+0x3e],bl
  4854f7:	5f                   	pop    edi
  4854f8:	5e                   	pop    esi
  4854f9:	5b                   	pop    ebx
  4854fa:	83 c4 0c             	add    esp,0xc
  4854fd:	c3                   	ret
  4854fe:	90                   	nop
  4854ff:	90                   	nop
  485500:	cc                   	int3
  485501:	cc                   	int3
  485502:	cc                   	int3
  485503:	cc                   	int3
  485504:	cc                   	int3
  485505:	cc                   	int3
  485506:	cc                   	int3
  485507:	cc                   	int3
  485508:	cc                   	int3
  485509:	cc                   	int3
  48550a:	cc                   	int3
  48550b:	cc                   	int3
  48550c:	cc                   	int3
  48550d:	cc                   	int3
  48550e:	cc                   	int3
  48550f:	cc                   	int3
  485510:	cc                   	int3
  485511:	cc                   	int3
  485512:	cc                   	int3
  485513:	cc                   	int3
  485514:	cc                   	int3
  485515:	cc                   	int3
  485516:	cc                   	int3
  485517:	cc                   	int3
  485518:	cc                   	int3
  485519:	cc                   	int3
  48551a:	cc                   	int3
  48551b:	cc                   	int3
  48551c:	cc                   	int3
  48551d:	cc                   	int3
  48551e:	cc                   	int3
  48551f:	cc                   	int3
  485520:	cc                   	int3
  485521:	cc                   	int3
  485522:	cc                   	int3
  485523:	cc                   	int3
  485524:	cc                   	int3
  485525:	cc                   	int3
  485526:	cc                   	int3
  485527:	cc                   	int3
  485528:	cc                   	int3
  485529:	cc                   	int3
  48552a:	cc                   	int3
  48552b:	cc                   	int3
  48552c:	cc                   	int3
  48552d:	cc                   	int3
  48552e:	cc                   	int3
  48552f:	cc                   	int3
  485530:	cc                   	int3
  485531:	cc                   	int3
  485532:	cc                   	int3
  485533:	cc                   	int3
  485534:	cc                   	int3
  485535:	cc                   	int3
  485536:	cc                   	int3
  485537:	cc                   	int3
  485538:	cc                   	int3
  485539:	cc                   	int3
  48553a:	cc                   	int3
  48553b:	cc                   	int3
  48553c:	cc                   	int3
  48553d:	cc                   	int3
  48553e:	cc                   	int3
  48553f:	cc                   	int3
  485540:	83 ec 10             	sub    esp,0x10
  485543:	56                   	push   esi
  485544:	8b 74 24 18          	mov    esi,DWORD PTR [esp+0x18]
  485548:	33 c9                	xor    ecx,ecx
  48554a:	8b 06                	mov    eax,DWORD PTR [esi]
  48554c:	89 4c 24 04          	mov    DWORD PTR [esp+0x4],ecx
  485550:	3b c1                	cmp    eax,ecx
  485552:	0f 86 e1 00 00 00    	jbe    0x485639
  485558:	53                   	push   ebx
  485559:	55                   	push   ebp
  48555a:	57                   	push   edi
  48555b:	33 ff                	xor    edi,edi
  48555d:	eb 02                	jmp    0x485561
  48555f:	33 c9                	xor    ecx,ecx
  485561:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  485567:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48556a:	03 c7                	add    eax,edi
  48556c:	da b6 84 00 00 00    	fidiv  DWORD PTR [esi+0x84]
  485572:	8b e8                	mov    ebp,eax
  485574:	8b 55 00             	mov    edx,DWORD PTR [ebp+0x0]
  485577:	8b 5d 04             	mov    ebx,DWORD PTR [ebp+0x4]
  48557a:	8b 6d 08             	mov    ebp,DWORD PTR [ebp+0x8]
  48557d:	89 6c 24 1c          	mov    DWORD PTR [esp+0x1c],ebp
  485581:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  485587:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48558d:	d9 40 3c             	fld    DWORD PTR [eax+0x3c]
  485590:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  485593:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  485596:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  485599:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48559c:	8b 44 38 54          	mov    eax,DWORD PTR [eax+edi*1+0x54]
  4855a0:	89 08                	mov    DWORD PTR [eax],ecx
  4855a2:	89 48 04             	mov    DWORD PTR [eax+0x4],ecx
  4855a5:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  4855a8:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4855ab:	8b 44 38 54          	mov    eax,DWORD PTR [eax+edi*1+0x54]
  4855af:	8d 68 0c             	lea    ebp,[eax+0xc]
  4855b2:	66 89 48 38          	mov    WORD PTR [eax+0x38],cx
  4855b6:	66 89 48 3a          	mov    WORD PTR [eax+0x3a],cx
  4855ba:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  4855be:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  4855c1:	89 55 00             	mov    DWORD PTR [ebp+0x0],edx
  4855c4:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  4855c8:	80 c9 1c             	or     cl,0x1c
  4855cb:	89 5d 04             	mov    DWORD PTR [ebp+0x4],ebx
  4855ce:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  4855d1:	89 55 08             	mov    DWORD PTR [ebp+0x8],edx
  4855d4:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4855d7:	8b 5c 38 44          	mov    ebx,DWORD PTR [eax+edi*1+0x44]
  4855db:	8d 2c 38             	lea    ebp,[eax+edi*1]
  4855de:	81 e3 ff ff ff 00    	and    ebx,0xffffff
  4855e4:	e8 57 da 02 00       	call   0x4b3040
  4855e9:	8b 4d 54             	mov    ecx,DWORD PTR [ebp+0x54]
  4855ec:	c1 e0 18             	shl    eax,0x18
  4855ef:	0b d8                	or     ebx,eax
  4855f1:	89 59 34             	mov    DWORD PTR [ecx+0x34],ebx
  4855f4:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  4855fa:	8b 06                	mov    eax,DWORD PTR [esi]
  4855fc:	8b 5c 24 10          	mov    ebx,DWORD PTR [esp+0x10]
  485600:	8b 8e 84 00 00 00    	mov    ecx,DWORD PTR [esi+0x84]
  485606:	89 56 50             	mov    DWORD PTR [esi+0x50],edx
  485609:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48560c:	89 46 58             	mov    DWORD PTR [esi+0x58],eax
  48560f:	8d 46 1c             	lea    eax,[esi+0x1c]
  485612:	03 d7                	add    edx,edi
  485614:	50                   	push   eax
  485615:	52                   	push   edx
  485616:	89 5e 54             	mov    DWORD PTR [esi+0x54],ebx
  485619:	89 4e 5c             	mov    DWORD PTR [esi+0x5c],ecx
  48561c:	e8 65 d4 f7 ff       	call   0x402a86
  485621:	8b 06                	mov    eax,DWORD PTR [esi]
  485623:	83 c4 08             	add    esp,0x8
  485626:	43                   	inc    ebx
  485627:	83 c7 60             	add    edi,0x60
  48562a:	3b d8                	cmp    ebx,eax
  48562c:	89 5c 24 10          	mov    DWORD PTR [esp+0x10],ebx
  485630:	0f 82 29 ff ff ff    	jb     0x48555f
  485636:	5f                   	pop    edi
  485637:	5d                   	pop    ebp
  485638:	5b                   	pop    ebx
  485639:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  48563f:	8b 8e 84 00 00 00    	mov    ecx,DWORD PTR [esi+0x84]
  485645:	83 c2 05             	add    edx,0x5
  485648:	8b c2                	mov    eax,edx
  48564a:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  485650:	3b c1                	cmp    eax,ecx
  485652:	7c 0b                	jl     0x48565f
  485654:	6a 01                	push   0x1
  485656:	56                   	push   esi
  485657:	e8 b3 be f7 ff       	call   0x40150f
  48565c:	83 c4 08             	add    esp,0x8
  48565f:	5e                   	pop    esi
  485660:	83 c4 10             	add    esp,0x10
  485663:	c3                   	ret
  485664:	90                   	nop
  485665:	90                   	nop
  485666:	90                   	nop
  485667:	90                   	nop
  485668:	90                   	nop
  485669:	90                   	nop
  48566a:	90                   	nop
  48566b:	90                   	nop
  48566c:	90                   	nop
  48566d:	90                   	nop
  48566e:	90                   	nop
  48566f:	90                   	nop
  485670:	cc                   	int3
  485671:	cc                   	int3
  485672:	cc                   	int3
  485673:	cc                   	int3
  485674:	cc                   	int3
  485675:	cc                   	int3
  485676:	cc                   	int3
  485677:	cc                   	int3
  485678:	cc                   	int3
  485679:	cc                   	int3
  48567a:	cc                   	int3
  48567b:	cc                   	int3
  48567c:	cc                   	int3
  48567d:	cc                   	int3
  48567e:	cc                   	int3
  48567f:	cc                   	int3
  485680:	cc                   	int3
  485681:	cc                   	int3
  485682:	cc                   	int3
  485683:	cc                   	int3
  485684:	cc                   	int3
  485685:	cc                   	int3
  485686:	cc                   	int3
  485687:	cc                   	int3
  485688:	cc                   	int3
  485689:	cc                   	int3
  48568a:	cc                   	int3
  48568b:	cc                   	int3
  48568c:	cc                   	int3
  48568d:	cc                   	int3
  48568e:	cc                   	int3
  48568f:	cc                   	int3
  485690:	cc                   	int3
  485691:	cc                   	int3
  485692:	cc                   	int3
  485693:	cc                   	int3
  485694:	cc                   	int3
  485695:	cc                   	int3
  485696:	cc                   	int3
  485697:	cc                   	int3
  485698:	cc                   	int3
  485699:	cc                   	int3
  48569a:	cc                   	int3
  48569b:	cc                   	int3
  48569c:	cc                   	int3
  48569d:	cc                   	int3
  48569e:	cc                   	int3
  48569f:	cc                   	int3
  4856a0:	cc                   	int3
  4856a1:	cc                   	int3
  4856a2:	cc                   	int3
  4856a3:	cc                   	int3
  4856a4:	cc                   	int3
  4856a5:	cc                   	int3
  4856a6:	cc                   	int3
  4856a7:	cc                   	int3
  4856a8:	cc                   	int3
  4856a9:	cc                   	int3
  4856aa:	cc                   	int3
  4856ab:	cc                   	int3
  4856ac:	cc                   	int3
  4856ad:	cc                   	int3
  4856ae:	cc                   	int3
  4856af:	cc                   	int3
  4856b0:	cc                   	int3
  4856b1:	cc                   	int3
  4856b2:	cc                   	int3
  4856b3:	cc                   	int3
  4856b4:	cc                   	int3
  4856b5:	cc                   	int3
  4856b6:	cc                   	int3
  4856b7:	cc                   	int3
  4856b8:	cc                   	int3
  4856b9:	cc                   	int3
  4856ba:	cc                   	int3
  4856bb:	cc                   	int3
  4856bc:	cc                   	int3
  4856bd:	cc                   	int3
  4856be:	cc                   	int3
  4856bf:	cc                   	int3
