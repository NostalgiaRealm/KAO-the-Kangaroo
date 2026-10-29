
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00482370 <.text+0x81370>:
  482370:	83 ec 20             	sub    esp,0x20
  482373:	53                   	push   ebx
  482374:	55                   	push   ebp
  482375:	56                   	push   esi
  482376:	8b 74 24 30          	mov    esi,DWORD PTR [esp+0x30]
  48237a:	33 db                	xor    ebx,ebx
  48237c:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  482382:	8b 8e 9c 00 00 00    	mov    ecx,DWORD PTR [esi+0x9c]
  482388:	42                   	inc    edx
  482389:	83 f9 ff             	cmp    ecx,0xffffffff
  48238c:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  482392:	8b c2                	mov    eax,edx
  482394:	75 2a                	jne    0x4823c0
  482396:	3b 46 50             	cmp    eax,DWORD PTR [esi+0x50]
  482399:	76 25                	jbe    0x4823c0
  48239b:	8b 0d 24 d1 58 00    	mov    ecx,DWORD PTR ds:0x58d124
  4823a1:	53                   	push   ebx
  4823a2:	53                   	push   ebx
  4823a3:	68 00 00 80 44       	push   0x44800000
  4823a8:	8d 46 28             	lea    eax,[esi+0x28]
  4823ab:	68 00 00 80 41       	push   0x41800000
  4823b0:	50                   	push   eax
  4823b1:	51                   	push   ecx
  4823b2:	e8 29 f3 f7 ff       	call   0x4016e0
  4823b7:	83 c4 18             	add    esp,0x18
  4823ba:	89 86 9c 00 00 00    	mov    DWORD PTR [esi+0x9c],eax
  4823c0:	8b 86 98 00 00 00    	mov    eax,DWORD PTR [esi+0x98]
  4823c6:	83 f8 ff             	cmp    eax,0xffffffff
  4823c9:	0f 84 7c 01 00 00    	je     0x48254b
  4823cf:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  4823d5:	89 4c 24 30          	mov    DWORD PTR [esp+0x30],ecx
  4823d9:	81 e1 01 00 00 80    	and    ecx,0x80000001
  4823df:	79 05                	jns    0x4823e6
  4823e1:	49                   	dec    ecx
  4823e2:	83 c9 fe             	or     ecx,0xfffffffe
  4823e5:	41                   	inc    ecx
  4823e6:	0f 85 5f 01 00 00    	jne    0x48254b
  4823ec:	8b 56 58             	mov    edx,DWORD PTR [esi+0x58]
  4823ef:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  4823f3:	db 44 24 30          	fild   DWORD PTR [esp+0x30]
  4823f7:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  4823fb:	8d 4c 24 20          	lea    ecx,[esp+0x20]
  4823ff:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  482403:	d9 c1                	fld    st(1)
  482405:	dc 0d f0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7af0
  48240b:	51                   	push   ecx
  48240c:	50                   	push   eax
  48240d:	d9 ff                	fcos
  48240f:	d9 c2                	fld    st(2)
  482411:	dc 0d e0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7ae0
  482417:	d9 fe                	fsin
  482419:	de c9                	fmulp  st(1),st
  48241b:	d8 c9                	fmul   st,st(1)
  48241d:	d8 46 28             	fadd   DWORD PTR [esi+0x28]
  482420:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  482424:	d9 c1                	fld    st(1)
  482426:	dc 0d d0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7ad0
  48242c:	d9 fe                	fsin
  48242e:	d9 c2                	fld    st(2)
  482430:	dc 0d c0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7ac0
  482436:	d9 fe                	fsin
  482438:	de c9                	fmulp  st(1),st
  48243a:	d8 c9                	fmul   st,st(1)
  48243c:	d8 46 2c             	fadd   DWORD PTR [esi+0x2c]
  48243f:	dc 05 b0 71 4c 00    	fadd   QWORD PTR ds:0x4c71b0
  482445:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  482449:	d9 c1                	fld    st(1)
  48244b:	dc 0d 38 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a38
  482451:	d9 ff                	fcos
  482453:	d9 ca                	fxch   st(2)
  482455:	dc 0d b0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7ab0
  48245b:	d9 ff                	fcos
  48245d:	de ca                	fmulp  st(2),st
  48245f:	d9 c9                	fxch   st(1)
  482461:	d8 c9                	fmul   st,st(1)
  482463:	d8 46 30             	fadd   DWORD PTR [esi+0x30]
  482466:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48246a:	dd d8                	fstp   st(0)
  48246c:	e8 c0 ec f7 ff       	call   0x401131
  482471:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  482474:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  482478:	83 c4 04             	add    esp,0x4
  48247b:	8b 42 44             	mov    eax,DWORD PTR [edx+0x44]
  48247e:	8b c8                	mov    ecx,eax
  482480:	8b d0                	mov    edx,eax
  482482:	81 e1 ff 00 00 00    	and    ecx,0xff
  482488:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  48248c:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  482490:	c1 ea 08             	shr    edx,0x8
  482493:	81 e2 ff 00 00 00    	and    edx,0xff
  482499:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  48249d:	d9 1c 24             	fstp   DWORD PTR [esp]
  4824a0:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  4824a4:	51                   	push   ecx
  4824a5:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  4824a9:	c1 e8 10             	shr    eax,0x10
  4824ac:	25 ff 00 00 00       	and    eax,0xff
  4824b1:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  4824b5:	d9 1c 24             	fstp   DWORD PTR [esp]
  4824b8:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  4824bc:	8b 86 98 00 00 00    	mov    eax,DWORD PTR [esi+0x98]
  4824c2:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  4824c6:	51                   	push   ecx
  4824c7:	d9 1c 24             	fstp   DWORD PTR [esp]
  4824ca:	50                   	push   eax
  4824cb:	e8 f0 ee f7 ff       	call   0x4013c0
  4824d0:	8b 4e 5c             	mov    ecx,DWORD PTR [esi+0x5c]
  4824d3:	8b 96 98 00 00 00    	mov    edx,DWORD PTR [esi+0x98]
  4824d9:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  4824dd:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
  4824e1:	df 6c 24 20          	fild   QWORD PTR [esp+0x20]
  4824e5:	83 c4 0c             	add    esp,0xc
  4824e8:	d9 1c 24             	fstp   DWORD PTR [esp]
  4824eb:	52                   	push   edx
  4824ec:	e8 30 f7 f7 ff       	call   0x401c21
  4824f1:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  4824f7:	d9 c0                	fld    st(0)
  4824f9:	dc 0d 38 79 4c 00    	fmul   QWORD PTR ds:0x4c7938
  4824ff:	d9 ff                	fcos
  482501:	8b 46 5c             	mov    eax,DWORD PTR [esi+0x5c]
  482504:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  482508:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  48250c:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  482512:	83 c4 04             	add    esp,0x4
  482515:	d9 c1                	fld    st(1)
  482517:	dc 0d e0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7ae0
  48251d:	d9 ff                	fcos
  48251f:	de c9                	fmulp  st(1),st
  482521:	d9 c9                	fxch   st(1)
  482523:	dc 0d 38 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a38
  482529:	d9 fe                	fsin
  48252b:	de c9                	fmulp  st(1),st
  48252d:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  482533:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  482539:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  48253d:	de c9                	fmulp  st(1),st
  48253f:	d9 1c 24             	fstp   DWORD PTR [esp]
  482542:	51                   	push   ecx
  482543:	e8 d9 f6 f7 ff       	call   0x401c21
  482548:	83 c4 08             	add    esp,0x8
  48254b:	8b 06                	mov    eax,DWORD PTR [esi]
  48254d:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  482550:	3b c1                	cmp    eax,ecx
  482552:	7d 31                	jge    0x482585
  482554:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  48255a:	8b 8e 90 00 00 00    	mov    ecx,DWORD PTR [esi+0x90]
  482560:	3b d1                	cmp    edx,ecx
  482562:	7e 21                	jle    0x482585
  482564:	8b 6e 14             	mov    ebp,DWORD PTR [esi+0x14]
  482567:	8d 14 40             	lea    edx,[eax+eax*2]
  48256a:	c1 e2 05             	shl    edx,0x5
  48256d:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  482570:	03 d5                	add    edx,ebp
  482572:	51                   	push   ecx
  482573:	52                   	push   edx
  482574:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  482577:	8b 06                	mov    eax,DWORD PTR [esi]
  482579:	83 c4 08             	add    esp,0x8
  48257c:	40                   	inc    eax
  48257d:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  482583:	89 06                	mov    DWORD PTR [esi],eax
  482585:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  48258b:	8b 06                	mov    eax,DWORD PTR [esi]
  48258d:	41                   	inc    ecx
  48258e:	3b c3                	cmp    eax,ebx
  482590:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  482596:	89 5c 24 10          	mov    DWORD PTR [esp+0x10],ebx
  48259a:	0f 86 b1 01 00 00    	jbe    0x482751
  4825a0:	57                   	push   edi
  4825a1:	33 ff                	xor    edi,edi
  4825a3:	eb 02                	jmp    0x4825a7
  4825a5:	33 db                	xor    ebx,ebx
  4825a7:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  4825aa:	8b c7                	mov    eax,edi
  4825ac:	03 c1                	add    eax,ecx
  4825ae:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4825b1:	d8 00                	fadd   DWORD PTR [eax]
  4825b3:	d9 18                	fstp   DWORD PTR [eax]
  4825b5:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4825b8:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  4825bb:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  4825be:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4825c1:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  4825c4:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  4825c7:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4825ca:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  4825cd:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  4825d0:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4825d3:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  4825d6:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  4825d9:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4825dc:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  4825df:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  4825e2:	8b 68 48             	mov    ebp,DWORD PTR [eax+0x48]
  4825e5:	45                   	inc    ebp
  4825e6:	89 68 48             	mov    DWORD PTR [eax+0x48],ebp
  4825e9:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4825ec:	03 c7                	add    eax,edi
  4825ee:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  4825f1:	8b 50 4c             	mov    edx,DWORD PTR [eax+0x4c]
  4825f4:	3b ca                	cmp    ecx,edx
  4825f6:	7e 0b                	jle    0x482603
  4825f8:	8d 56 1c             	lea    edx,[esi+0x1c]
  4825fb:	52                   	push   edx
  4825fc:	50                   	push   eax
  4825fd:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  482600:	83 c4 08             	add    esp,0x8
  482603:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  482606:	8d 0c 07             	lea    ecx,[edi+eax*1]
  482609:	8b d1                	mov    edx,ecx
  48260b:	8b 02                	mov    eax,DWORD PTR [edx]
  48260d:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  482611:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
  482614:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  482618:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  48261b:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  48261f:	8b 41 48             	mov    eax,DWORD PTR [ecx+0x48]
  482622:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  482626:	8b 46 5c             	mov    eax,DWORD PTR [esi+0x5c]
  482629:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  48262d:	83 f8 01             	cmp    eax,0x1
  482630:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  482633:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  482639:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48263f:	75 1f                	jne    0x482660
  482641:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  482647:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48264a:	89 5c 24 20          	mov    DWORD PTR [esp+0x20],ebx
  48264e:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  482652:	da 74 24 1c          	fidiv  DWORD PTR [esp+0x1c]
  482656:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48265c:	d9 c9                	fxch   st(1)
  48265e:	de c9                	fmulp  st(1),st
  482660:	d8 15 4c 77 4c 00    	fcom   DWORD PTR ds:0x4c774c
  482666:	df e0                	fnstsw ax
  482668:	f6 c4 41             	test   ah,0x41
  48266b:	75 0c                	jne    0x482679
  48266d:	dd d8                	fstp   st(0)
  48266f:	c7 44 24 34 00 00 7f 	mov    DWORD PTR [esp+0x34],0x437f0000
  482676:	43 
  482677:	eb 1b                	jmp    0x482694
  482679:	dc c0                	fadd   st(0),st
  48267b:	d9 54 24 34          	fst    DWORD PTR [esp+0x34]
  48267f:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  482685:	df e0                	fnstsw ax
  482687:	f6 c4 01             	test   ah,0x1
  48268a:	74 08                	je     0x482694
  48268c:	c7 44 24 34 00 00 00 	mov    DWORD PTR [esp+0x34],0x0
  482693:	00 
  482694:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  482697:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  48269d:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  4826a1:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  4826a4:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  4826aa:	de c1                	faddp  st(1),st
  4826ac:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  4826af:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  4826b2:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4826b5:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  4826b9:	89 18                	mov    DWORD PTR [eax],ebx
  4826bb:	89 58 04             	mov    DWORD PTR [eax+0x4],ebx
  4826be:	89 58 08             	mov    DWORD PTR [eax+0x8],ebx
  4826c1:	e8 00 f1 f7 ff       	call   0x4017c6
  4826c6:	dc 0d 28 79 4c 00    	fmul   QWORD PTR ds:0x4c7928
  4826cc:	e8 6f 09 03 00       	call   0x4b3040
  4826d1:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  4826d4:	8b 6c 24 24          	mov    ebp,DWORD PTR [esp+0x24]
  4826d8:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  4826dd:	8b 4c 0f 54          	mov    ecx,DWORD PTR [edi+ecx*1+0x54]
  4826e1:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  4826e5:	8d 51 0c             	lea    edx,[ecx+0xc]
  4826e8:	89 69 0c             	mov    DWORD PTR [ecx+0xc],ebp
  4826eb:	8b 6c 24 28          	mov    ebp,DWORD PTR [esp+0x28]
  4826ef:	89 6a 04             	mov    DWORD PTR [edx+0x4],ebp
  4826f2:	8b 6c 24 2c          	mov    ebp,DWORD PTR [esp+0x2c]
  4826f6:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  4826fa:	66 89 59 38          	mov    WORD PTR [ecx+0x38],bx
  4826fe:	0f 94 c0             	sete   al
  482701:	89 6a 08             	mov    DWORD PTR [edx+0x8],ebp
  482704:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  482707:	24 01                	and    al,0x1
  482709:	80 e2 ef             	and    dl,0xef
  48270c:	c0 e0 04             	shl    al,0x4
  48270f:	0a c2                	or     al,dl
  482711:	66 89 59 3a          	mov    WORD PTR [ecx+0x3a],bx
  482715:	0c 0c                	or     al,0xc
  482717:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  48271a:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48271d:	8b 5c 07 44          	mov    ebx,DWORD PTR [edi+eax*1+0x44]
  482721:	8d 2c 07             	lea    ebp,[edi+eax*1]
  482724:	81 e3 ff ff ff 00    	and    ebx,0xffffff
  48272a:	e8 11 09 03 00       	call   0x4b3040
  48272f:	8b 4d 54             	mov    ecx,DWORD PTR [ebp+0x54]
  482732:	83 c7 60             	add    edi,0x60
  482735:	c1 e0 18             	shl    eax,0x18
  482738:	0b d8                	or     ebx,eax
  48273a:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  48273e:	89 59 34             	mov    DWORD PTR [ecx+0x34],ebx
  482741:	8b 0e                	mov    ecx,DWORD PTR [esi]
  482743:	40                   	inc    eax
  482744:	3b c1                	cmp    eax,ecx
  482746:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  48274a:	0f 82 55 fe ff ff    	jb     0x4825a5
  482750:	5f                   	pop    edi
  482751:	5e                   	pop    esi
  482752:	5d                   	pop    ebp
  482753:	5b                   	pop    ebx
  482754:	83 c4 20             	add    esp,0x20
  482757:	c3                   	ret
  482758:	90                   	nop
  482759:	90                   	nop
  48275a:	90                   	nop
  48275b:	90                   	nop
  48275c:	90                   	nop
  48275d:	90                   	nop
  48275e:	90                   	nop
  48275f:	90                   	nop
  482760:	cc                   	int3
  482761:	cc                   	int3
  482762:	cc                   	int3
  482763:	cc                   	int3
  482764:	cc                   	int3
  482765:	cc                   	int3
  482766:	cc                   	int3
  482767:	cc                   	int3
  482768:	cc                   	int3
  482769:	cc                   	int3
  48276a:	cc                   	int3
  48276b:	cc                   	int3
  48276c:	cc                   	int3
  48276d:	cc                   	int3
  48276e:	cc                   	int3
  48276f:	cc                   	int3
  482770:	cc                   	int3
  482771:	cc                   	int3
  482772:	cc                   	int3
  482773:	cc                   	int3
  482774:	cc                   	int3
  482775:	cc                   	int3
  482776:	cc                   	int3
  482777:	cc                   	int3
  482778:	cc                   	int3
  482779:	cc                   	int3
  48277a:	cc                   	int3
  48277b:	cc                   	int3
  48277c:	cc                   	int3
  48277d:	cc                   	int3
  48277e:	cc                   	int3
  48277f:	cc                   	int3
  482780:	cc                   	int3
  482781:	cc                   	int3
  482782:	cc                   	int3
  482783:	cc                   	int3
  482784:	cc                   	int3
  482785:	cc                   	int3
  482786:	cc                   	int3
  482787:	cc                   	int3
  482788:	cc                   	int3
  482789:	cc                   	int3
  48278a:	cc                   	int3
  48278b:	cc                   	int3
  48278c:	cc                   	int3
  48278d:	cc                   	int3
  48278e:	cc                   	int3
  48278f:	cc                   	int3
  482790:	cc                   	int3
  482791:	cc                   	int3
  482792:	cc                   	int3
  482793:	cc                   	int3
  482794:	cc                   	int3
  482795:	cc                   	int3
  482796:	cc                   	int3
  482797:	cc                   	int3
  482798:	cc                   	int3
  482799:	cc                   	int3
  48279a:	cc                   	int3
  48279b:	cc                   	int3
  48279c:	cc                   	int3
  48279d:	cc                   	int3
  48279e:	cc                   	int3
  48279f:	cc                   	int3
  4827a0:	cc                   	int3
  4827a1:	cc                   	int3
  4827a2:	cc                   	int3
  4827a3:	cc                   	int3
  4827a4:	cc                   	int3
  4827a5:	cc                   	int3
  4827a6:	cc                   	int3
  4827a7:	cc                   	int3
  4827a8:	cc                   	int3
  4827a9:	cc                   	int3
  4827aa:	cc                   	int3
  4827ab:	cc                   	int3
  4827ac:	cc                   	int3
  4827ad:	cc                   	int3
  4827ae:	cc                   	int3
  4827af:	cc                   	int3
  4827b0:	cc                   	int3
  4827b1:	cc                   	int3
  4827b2:	cc                   	int3
  4827b3:	cc                   	int3
  4827b4:	cc                   	int3
  4827b5:	cc                   	int3
  4827b6:	cc                   	int3
  4827b7:	cc                   	int3
  4827b8:	cc                   	int3
  4827b9:	cc                   	int3
  4827ba:	cc                   	int3
  4827bb:	cc                   	int3
  4827bc:	cc                   	int3
  4827bd:	cc                   	int3
  4827be:	cc                   	int3
  4827bf:	cc                   	int3
  4827c0:	cc                   	int3
  4827c1:	cc                   	int3
  4827c2:	cc                   	int3
  4827c3:	cc                   	int3
  4827c4:	cc                   	int3
  4827c5:	cc                   	int3
  4827c6:	cc                   	int3
  4827c7:	cc                   	int3
  4827c8:	cc                   	int3
  4827c9:	cc                   	int3
  4827ca:	cc                   	int3
  4827cb:	cc                   	int3
  4827cc:	cc                   	int3
  4827cd:	cc                   	int3
  4827ce:	cc                   	int3
  4827cf:	cc                   	int3
  4827d0:	cc                   	int3
  4827d1:	cc                   	int3
  4827d2:	cc                   	int3
  4827d3:	cc                   	int3
  4827d4:	cc                   	int3
  4827d5:	cc                   	int3
  4827d6:	cc                   	int3
  4827d7:	cc                   	int3
  4827d8:	cc                   	int3
  4827d9:	cc                   	int3
  4827da:	cc                   	int3
  4827db:	cc                   	int3
  4827dc:	cc                   	int3
  4827dd:	cc                   	int3
  4827de:	cc                   	int3
  4827df:	cc                   	int3
  4827e0:	cc                   	int3
  4827e1:	cc                   	int3
  4827e2:	cc                   	int3
  4827e3:	cc                   	int3
  4827e4:	cc                   	int3
  4827e5:	cc                   	int3
  4827e6:	cc                   	int3
  4827e7:	cc                   	int3
  4827e8:	cc                   	int3
  4827e9:	cc                   	int3
  4827ea:	cc                   	int3
  4827eb:	cc                   	int3
  4827ec:	cc                   	int3
  4827ed:	cc                   	int3
  4827ee:	cc                   	int3
  4827ef:	cc                   	int3
  4827f0:	cc                   	int3
  4827f1:	cc                   	int3
  4827f2:	cc                   	int3
  4827f3:	cc                   	int3
  4827f4:	cc                   	int3
  4827f5:	cc                   	int3
  4827f6:	cc                   	int3
  4827f7:	cc                   	int3
  4827f8:	cc                   	int3
  4827f9:	cc                   	int3
  4827fa:	cc                   	int3
  4827fb:	cc                   	int3
  4827fc:	cc                   	int3
  4827fd:	cc                   	int3
  4827fe:	cc                   	int3
  4827ff:	cc                   	int3
  482800:	cc                   	int3
  482801:	cc                   	int3
  482802:	cc                   	int3
  482803:	cc                   	int3
  482804:	cc                   	int3
  482805:	cc                   	int3
  482806:	cc                   	int3
  482807:	cc                   	int3
  482808:	cc                   	int3
  482809:	cc                   	int3
  48280a:	cc                   	int3
  48280b:	cc                   	int3
  48280c:	cc                   	int3
  48280d:	cc                   	int3
  48280e:	cc                   	int3
  48280f:	cc                   	int3
  482810:	cc                   	int3
  482811:	cc                   	int3
  482812:	cc                   	int3
  482813:	cc                   	int3
  482814:	cc                   	int3
  482815:	cc                   	int3
  482816:	cc                   	int3
  482817:	cc                   	int3
  482818:	cc                   	int3
  482819:	cc                   	int3
  48281a:	cc                   	int3
  48281b:	cc                   	int3
  48281c:	cc                   	int3
  48281d:	cc                   	int3
  48281e:	cc                   	int3
  48281f:	cc                   	int3
  482820:	cc                   	int3
  482821:	cc                   	int3
  482822:	cc                   	int3
  482823:	cc                   	int3
  482824:	cc                   	int3
  482825:	cc                   	int3
  482826:	cc                   	int3
  482827:	cc                   	int3
  482828:	cc                   	int3
  482829:	cc                   	int3
  48282a:	cc                   	int3
  48282b:	cc                   	int3
  48282c:	cc                   	int3
  48282d:	cc                   	int3
  48282e:	cc                   	int3
  48282f:	cc                   	int3
  482830:	cc                   	int3
  482831:	cc                   	int3
  482832:	cc                   	int3
  482833:	cc                   	int3
  482834:	cc                   	int3
  482835:	cc                   	int3
  482836:	cc                   	int3
  482837:	cc                   	int3
  482838:	cc                   	int3
  482839:	cc                   	int3
  48283a:	cc                   	int3
  48283b:	cc                   	int3
  48283c:	cc                   	int3
  48283d:	cc                   	int3
  48283e:	cc                   	int3
  48283f:	cc                   	int3
  482840:	cc                   	int3
  482841:	cc                   	int3
  482842:	cc                   	int3
  482843:	cc                   	int3
  482844:	cc                   	int3
  482845:	cc                   	int3
  482846:	cc                   	int3
  482847:	cc                   	int3
  482848:	cc                   	int3
  482849:	cc                   	int3
  48284a:	cc                   	int3
  48284b:	cc                   	int3
  48284c:	cc                   	int3
  48284d:	cc                   	int3
  48284e:	cc                   	int3
  48284f:	cc                   	int3
  482850:	cc                   	int3
  482851:	cc                   	int3
  482852:	cc                   	int3
  482853:	cc                   	int3
  482854:	cc                   	int3
  482855:	cc                   	int3
  482856:	cc                   	int3
  482857:	cc                   	int3
  482858:	cc                   	int3
  482859:	cc                   	int3
  48285a:	cc                   	int3
  48285b:	cc                   	int3
  48285c:	cc                   	int3
  48285d:	cc                   	int3
  48285e:	cc                   	int3
  48285f:	cc                   	int3
