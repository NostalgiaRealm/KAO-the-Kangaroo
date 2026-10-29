
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048f380 <.text+0x8e380>:
  48f380:	83 ec 50             	sub    esp,0x50
  48f383:	53                   	push   ebx
  48f384:	55                   	push   ebp
  48f385:	56                   	push   esi
  48f386:	8b 74 24 60          	mov    esi,DWORD PTR [esp+0x60]
  48f38a:	57                   	push   edi
  48f38b:	33 ff                	xor    edi,edi
  48f38d:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  48f393:	8b 06                	mov    eax,DWORD PTR [esi]
  48f395:	41                   	inc    ecx
  48f396:	3b c7                	cmp    eax,edi
  48f398:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  48f39e:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  48f3a2:	0f 86 05 04 00 00    	jbe    0x48f7ad
  48f3a8:	8b 6e 14             	mov    ebp,DWORD PTR [esi+0x14]
  48f3ab:	8b df                	mov    ebx,edi
  48f3ad:	03 dd                	add    ebx,ebp
  48f3af:	d9 43 0c             	fld    DWORD PTR [ebx+0xc]
  48f3b2:	d8 03                	fadd   DWORD PTR [ebx]
  48f3b4:	8d 43 0c             	lea    eax,[ebx+0xc]
  48f3b7:	8d 4b 18             	lea    ecx,[ebx+0x18]
  48f3ba:	51                   	push   ecx
  48f3bb:	50                   	push   eax
  48f3bc:	50                   	push   eax
  48f3bd:	d9 1b                	fstp   DWORD PTR [ebx]
  48f3bf:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  48f3c2:	d8 43 04             	fadd   DWORD PTR [ebx+0x4]
  48f3c5:	d9 5b 04             	fstp   DWORD PTR [ebx+0x4]
  48f3c8:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  48f3cb:	d8 43 08             	fadd   DWORD PTR [ebx+0x8]
  48f3ce:	d9 5b 08             	fstp   DWORD PTR [ebx+0x8]
  48f3d1:	e8 a6 31 f7 ff       	call   0x40257c
  48f3d6:	8b 43 48             	mov    eax,DWORD PTR [ebx+0x48]
  48f3d9:	83 c4 0c             	add    esp,0xc
  48f3dc:	40                   	inc    eax
  48f3dd:	89 43 48             	mov    DWORD PTR [ebx+0x48],eax
  48f3e0:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  48f3e6:	81 e2 01 00 00 80    	and    edx,0x80000001
  48f3ec:	79 05                	jns    0x48f3f3
  48f3ee:	4a                   	dec    edx
  48f3ef:	83 ca fe             	or     edx,0xfffffffe
  48f3f2:	42                   	inc    edx
  48f3f3:	74 7f                	je     0x48f474
  48f3f5:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f3f8:	8b c7                	mov    eax,edi
  48f3fa:	03 c1                	add    eax,ecx
  48f3fc:	6a 00                	push   0x0
  48f3fe:	6a 01                	push   0x1
  48f400:	8b 08                	mov    ecx,DWORD PTR [eax]
  48f402:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
  48f406:	8d 4c 24 4c          	lea    ecx,[esp+0x4c]
  48f40a:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  48f40d:	51                   	push   ecx
  48f40e:	89 54 24 3c          	mov    DWORD PTR [esp+0x3c],edx
  48f412:	8d 54 24 38          	lea    edx,[esp+0x38]
  48f416:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  48f41a:	d8 05 34 71 4c 00    	fadd   DWORD PTR ds:0x4c7134
  48f420:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48f423:	52                   	push   edx
  48f424:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  48f428:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  48f42c:	e8 cb 1f f7 ff       	call   0x4013fc
  48f431:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48f434:	83 c4 10             	add    esp,0x10
  48f437:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48f43b:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48f441:	8d 0c 07             	lea    ecx,[edi+eax*1]
  48f444:	d8 59 04             	fcomp  DWORD PTR [ecx+0x4]
  48f447:	df e0                	fnstsw ax
  48f449:	f6 c4 01             	test   ah,0x1
  48f44c:	0f 85 71 01 00 00    	jne    0x48f5c3
  48f452:	d9 41 10             	fld    DWORD PTR [ecx+0x10]
  48f455:	dc 0d f8 75 4c 00    	fmul   QWORD PTR ds:0x4c75f8
  48f45b:	d9 59 10             	fstp   DWORD PTR [ecx+0x10]
  48f45e:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48f462:	dc 05 58 7d 4c 00    	fadd   QWORD PTR ds:0x4c7d58
  48f468:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f46b:	d9 5c 0f 04          	fstp   DWORD PTR [edi+ecx*1+0x4]
  48f46f:	e9 4f 01 00 00       	jmp    0x48f5c3
  48f474:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48f477:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48f47d:	8d 0c 17             	lea    ecx,[edi+edx*1]
  48f480:	8d 41 0c             	lea    eax,[ecx+0xc]
  48f483:	8b 51 0c             	mov    edx,DWORD PTR [ecx+0xc]
  48f486:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  48f48a:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  48f48d:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  48f491:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48f494:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  48f498:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48f49c:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  48f4a0:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48f4a4:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  48f4a8:	de c1                	faddp  st(1),st
  48f4aa:	d9 fa                	fsqrt
  48f4ac:	d9 54 24 64          	fst    DWORD PTR [esp+0x64]
  48f4b0:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  48f4b6:	df e0                	fnstsw ax
  48f4b8:	f6 c4 41             	test   ah,0x41
  48f4bb:	75 2e                	jne    0x48f4eb
  48f4bd:	dd d8                	fstp   st(0)
  48f4bf:	d9 05 7c 70 4c 00    	fld    DWORD PTR ds:0x4c707c
  48f4c5:	d8 74 24 64          	fdiv   DWORD PTR [esp+0x64]
  48f4c9:	d9 5c 24 64          	fstp   DWORD PTR [esp+0x64]
  48f4cd:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48f4d1:	d8 4c 24 64          	fmul   DWORD PTR [esp+0x64]
  48f4d5:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  48f4d9:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48f4df:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48f4e3:	d8 4c 24 64          	fmul   DWORD PTR [esp+0x64]
  48f4e7:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48f4eb:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48f4ef:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  48f4f5:	6a 01                	push   0x1
  48f4f7:	68 00 00 80 41       	push   0x41800000
  48f4fc:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48f500:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  48f506:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48f50a:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  48f50e:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  48f514:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  48f518:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48f51c:	d8 01                	fadd   DWORD PTR [ecx]
  48f51e:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48f522:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48f526:	d8 41 04             	fadd   DWORD PTR [ecx+0x4]
  48f529:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48f52d:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  48f531:	d8 41 08             	fadd   DWORD PTR [ecx+0x8]
  48f534:	8d 4c 24 1c          	lea    ecx,[esp+0x1c]
  48f538:	51                   	push   ecx
  48f539:	6a 01                	push   0x1
  48f53b:	6a 00                	push   0x0
  48f53d:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48f541:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  48f545:	dc 05 a8 79 4c 00    	fadd   QWORD PTR ds:0x4c79a8
  48f54b:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  48f54f:	e8 ca 24 f7 ff       	call   0x401a1e
  48f554:	83 c4 14             	add    esp,0x14
  48f557:	85 c0                	test   eax,eax
  48f559:	74 68                	je     0x48f5c3
  48f55b:	6a 02                	push   0x2
  48f55d:	8d 54 24 18          	lea    edx,[esp+0x18]
  48f561:	68 00 00 80 40       	push   0x40800000
  48f566:	52                   	push   edx
  48f567:	6a 01                	push   0x1
  48f569:	6a 00                	push   0x0
  48f56b:	e8 ae 24 f7 ff       	call   0x401a1e
  48f570:	83 c4 14             	add    esp,0x14
  48f573:	85 c0                	test   eax,eax
  48f575:	74 4c                	je     0x48f5c3
  48f577:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48f57a:	d9 44 07 14          	fld    DWORD PTR [edi+eax*1+0x14]
  48f57e:	dc 0d 48 7d 4c 00    	fmul   QWORD PTR ds:0x4c7d48
  48f584:	8d 44 07 14          	lea    eax,[edi+eax*1+0x14]
  48f588:	d9 18                	fstp   DWORD PTR [eax]
  48f58a:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f58d:	d9 44 0f 0c          	fld    DWORD PTR [edi+ecx*1+0xc]
  48f591:	dc 0d 48 7d 4c 00    	fmul   QWORD PTR ds:0x4c7d48
  48f597:	8d 44 0f 0c          	lea    eax,[edi+ecx*1+0xc]
  48f59b:	d9 18                	fstp   DWORD PTR [eax]
  48f59d:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48f5a0:	d9 44 17 20          	fld    DWORD PTR [edi+edx*1+0x20]
  48f5a4:	dc 0d c0 77 4c 00    	fmul   QWORD PTR ds:0x4c77c0
  48f5aa:	8d 44 17 20          	lea    eax,[edi+edx*1+0x20]
  48f5ae:	d9 18                	fstp   DWORD PTR [eax]
  48f5b0:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48f5b3:	d9 44 07 18          	fld    DWORD PTR [edi+eax*1+0x18]
  48f5b7:	dc 0d c0 77 4c 00    	fmul   QWORD PTR ds:0x4c77c0
  48f5bd:	8d 44 07 18          	lea    eax,[edi+eax*1+0x18]
  48f5c1:	d9 18                	fstp   DWORD PTR [eax]
  48f5c3:	8b 15 28 8d 57 00    	mov    edx,DWORD PTR ds:0x578d28
  48f5c9:	8b 0d 24 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d24
  48f5cf:	a1 2c 8d 57 00       	mov    eax,ds:0x578d2c
  48f5d4:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  48f5d8:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48f5dc:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48f5e2:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  48f5e6:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f5e9:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  48f5ed:	8d 04 0f             	lea    eax,[edi+ecx*1]
  48f5f0:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  48f5f4:	d9 40 3c             	fld    DWORD PTR [eax+0x3c]
  48f5f7:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48f5fb:	d8 20                	fsub   DWORD PTR [eax]
  48f5fd:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48f601:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48f605:	d8 60 04             	fsub   DWORD PTR [eax+0x4]
  48f608:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  48f60c:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48f610:	d8 60 08             	fsub   DWORD PTR [eax+0x8]
  48f613:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  48f617:	d8 05 34 71 4c 00    	fadd   DWORD PTR ds:0x4c7134
  48f61d:	d9 c0                	fld    st(0)
  48f61f:	d8 c9                	fmul   st,st(1)
  48f621:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  48f625:	d8 4c 24 28          	fmul   DWORD PTR [esp+0x28]
  48f629:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  48f62d:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  48f631:	de c1                	faddp  st(1),st
  48f633:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48f637:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  48f63b:	de c1                	faddp  st(1),st
  48f63d:	de d9                	fcompp
  48f63f:	df e0                	fnstsw ax
  48f641:	f6 c4 41             	test   ah,0x41
  48f644:	dd d8                	fstp   st(0)
  48f646:	74 2a                	je     0x48f672
  48f648:	8b 46 58             	mov    eax,DWORD PTR [esi+0x58]
  48f64b:	85 c0                	test   eax,eax
  48f64d:	74 23                	je     0x48f672
  48f64f:	66 8b 15 1e 8d 57 00 	mov    dx,WORD PTR ds:0x578d1e
  48f656:	6a 00                	push   0x0
  48f658:	6a 14                	push   0x14
  48f65a:	52                   	push   edx
  48f65b:	e8 d3 1d f7 ff       	call   0x401433
  48f660:	83 c4 0c             	add    esp,0xc
  48f663:	85 c0                	test   eax,eax
  48f665:	74 0b                	je     0x48f672
  48f667:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48f66a:	03 c7                	add    eax,edi
  48f66c:	8b 48 4c             	mov    ecx,DWORD PTR [eax+0x4c]
  48f66f:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  48f672:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48f675:	8d 0c 17             	lea    ecx,[edi+edx*1]
  48f678:	8d 41 0c             	lea    eax,[ecx+0xc]
  48f67b:	8b 51 0c             	mov    edx,DWORD PTR [ecx+0xc]
  48f67e:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  48f682:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  48f685:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  48f689:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48f68c:	c7 44 24 18 00 00 00 	mov    DWORD PTR [esp+0x18],0x0
  48f693:	00 
  48f694:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  48f698:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48f69c:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  48f6a0:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  48f6a4:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  48f6a8:	de c1                	faddp  st(1),st
  48f6aa:	d9 fa                	fsqrt
  48f6ac:	dc 15 70 70 4c 00    	fcom   QWORD PTR ds:0x4c7070
  48f6b2:	df e0                	fnstsw ax
  48f6b4:	f6 c4 41             	test   ah,0x41
  48f6b7:	0f 85 e3 00 00 00    	jne    0x48f7a0
  48f6bd:	dc 15 50 73 4c 00    	fcom   QWORD PTR ds:0x4c7350
  48f6c3:	8b d1                	mov    edx,ecx
  48f6c5:	8b 1a                	mov    ebx,DWORD PTR [edx]
  48f6c7:	8b 6a 04             	mov    ebp,DWORD PTR [edx+0x4]
  48f6ca:	8b 42 08             	mov    eax,DWORD PTR [edx+0x8]
  48f6cd:	89 44 24 40          	mov    DWORD PTR [esp+0x40],eax
  48f6d1:	df e0                	fnstsw ax
  48f6d3:	f6 c4 41             	test   ah,0x41
  48f6d6:	75 0a                	jne    0x48f6e2
  48f6d8:	dd d8                	fstp   st(0)
  48f6da:	d9 05 ac 73 4c 00    	fld    DWORD PTR ds:0x4c73ac
  48f6e0:	eb 0e                	jmp    0x48f6f0
  48f6e2:	dc c0                	fadd   st(0),st
  48f6e4:	dc 25 70 71 4c 00    	fsub   QWORD PTR ds:0x4c7170
  48f6ea:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48f6f0:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  48f6f3:	b9 00 00 40 42       	mov    ecx,0x42400000
  48f6f8:	d9 c0                	fld    st(0)
  48f6fa:	89 48 1c             	mov    DWORD PTR [eax+0x1c],ecx
  48f6fd:	89 48 20             	mov    DWORD PTR [eax+0x20],ecx
  48f700:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f703:	dc 0d b8 79 4c 00    	fmul   QWORD PTR ds:0x4c79b8
  48f709:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  48f70d:	33 c9                	xor    ecx,ecx
  48f70f:	89 08                	mov    DWORD PTR [eax],ecx
  48f711:	89 48 04             	mov    DWORD PTR [eax+0x4],ecx
  48f714:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  48f717:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  48f71d:	c1 e2 0c             	shl    edx,0xc
  48f720:	89 54 24 64          	mov    DWORD PTR [esp+0x64],edx
  48f724:	da 4c 24 64          	fimul  DWORD PTR [esp+0x64]
  48f728:	e8 13 39 02 00       	call   0x4b3040
  48f72d:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f730:	8b 4c 0f 54          	mov    ecx,DWORD PTR [edi+ecx*1+0x54]
  48f734:	8d 51 0c             	lea    edx,[ecx+0xc]
  48f737:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  48f73b:	89 1a                	mov    DWORD PTR [edx],ebx
  48f73d:	8b 5c 24 40          	mov    ebx,DWORD PTR [esp+0x40]
  48f741:	89 6a 04             	mov    DWORD PTR [edx+0x4],ebp
  48f744:	89 5a 08             	mov    DWORD PTR [edx+0x8],ebx
  48f747:	33 d2                	xor    edx,edx
  48f749:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  48f74e:	66 89 51 38          	mov    WORD PTR [ecx+0x38],dx
  48f752:	0f 94 c0             	sete   al
  48f755:	66 89 51 3a          	mov    WORD PTR [ecx+0x3a],dx
  48f759:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  48f75c:	24 01                	and    al,0x1
  48f75e:	80 e2 ef             	and    dl,0xef
  48f761:	c0 e0 04             	shl    al,0x4
  48f764:	0a c2                	or     al,dl
  48f766:	0c 0c                	or     al,0xc
  48f768:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  48f76b:	e8 d0 38 02 00       	call   0x4b3040
  48f770:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48f773:	83 c7 60             	add    edi,0x60
  48f776:	c1 e0 18             	shl    eax,0x18
  48f779:	8b 54 0f f4          	mov    edx,DWORD PTR [edi+ecx*1-0xc]
  48f77d:	0d 90 90 90 00       	or     eax,0x909090
  48f782:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  48f785:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  48f789:	8b 0e                	mov    ecx,DWORD PTR [esi]
  48f78b:	40                   	inc    eax
  48f78c:	3b c1                	cmp    eax,ecx
  48f78e:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  48f792:	0f 82 10 fc ff ff    	jb     0x48f3a8
  48f798:	5f                   	pop    edi
  48f799:	5e                   	pop    esi
  48f79a:	5d                   	pop    ebp
  48f79b:	5b                   	pop    ebx
  48f79c:	83 c4 50             	add    esp,0x50
  48f79f:	c3                   	ret
  48f7a0:	6a 01                	push   0x1
  48f7a2:	56                   	push   esi
  48f7a3:	dd d8                	fstp   st(0)
  48f7a5:	e8 65 1d f7 ff       	call   0x40150f
  48f7aa:	83 c4 08             	add    esp,0x8
  48f7ad:	5f                   	pop    edi
  48f7ae:	5e                   	pop    esi
  48f7af:	5d                   	pop    ebp
  48f7b0:	5b                   	pop    ebx
  48f7b1:	83 c4 50             	add    esp,0x50
  48f7b4:	c3                   	ret
  48f7b5:	90                   	nop
  48f7b6:	90                   	nop
  48f7b7:	90                   	nop
  48f7b8:	90                   	nop
  48f7b9:	90                   	nop
  48f7ba:	90                   	nop
  48f7bb:	90                   	nop
  48f7bc:	90                   	nop
  48f7bd:	90                   	nop
  48f7be:	90                   	nop
  48f7bf:	90                   	nop
  48f7c0:	cc                   	int3
  48f7c1:	cc                   	int3
  48f7c2:	cc                   	int3
  48f7c3:	cc                   	int3
  48f7c4:	cc                   	int3
  48f7c5:	cc                   	int3
  48f7c6:	cc                   	int3
  48f7c7:	cc                   	int3
  48f7c8:	cc                   	int3
  48f7c9:	cc                   	int3
  48f7ca:	cc                   	int3
  48f7cb:	cc                   	int3
  48f7cc:	cc                   	int3
  48f7cd:	cc                   	int3
  48f7ce:	cc                   	int3
  48f7cf:	cc                   	int3
  48f7d0:	cc                   	int3
  48f7d1:	cc                   	int3
  48f7d2:	cc                   	int3
  48f7d3:	cc                   	int3
  48f7d4:	cc                   	int3
  48f7d5:	cc                   	int3
  48f7d6:	cc                   	int3
  48f7d7:	cc                   	int3
  48f7d8:	cc                   	int3
  48f7d9:	cc                   	int3
  48f7da:	cc                   	int3
  48f7db:	cc                   	int3
  48f7dc:	cc                   	int3
  48f7dd:	cc                   	int3
  48f7de:	cc                   	int3
  48f7df:	cc                   	int3
  48f7e0:	cc                   	int3
  48f7e1:	cc                   	int3
  48f7e2:	cc                   	int3
  48f7e3:	cc                   	int3
  48f7e4:	cc                   	int3
  48f7e5:	cc                   	int3
  48f7e6:	cc                   	int3
  48f7e7:	cc                   	int3
  48f7e8:	cc                   	int3
  48f7e9:	cc                   	int3
  48f7ea:	cc                   	int3
  48f7eb:	cc                   	int3
  48f7ec:	cc                   	int3
  48f7ed:	cc                   	int3
  48f7ee:	cc                   	int3
  48f7ef:	cc                   	int3
  48f7f0:	cc                   	int3
  48f7f1:	cc                   	int3
  48f7f2:	cc                   	int3
  48f7f3:	cc                   	int3
  48f7f4:	cc                   	int3
  48f7f5:	cc                   	int3
  48f7f6:	cc                   	int3
  48f7f7:	cc                   	int3
  48f7f8:	cc                   	int3
  48f7f9:	cc                   	int3
  48f7fa:	cc                   	int3
  48f7fb:	cc                   	int3
  48f7fc:	cc                   	int3
  48f7fd:	cc                   	int3
  48f7fe:	cc                   	int3
  48f7ff:	cc                   	int3
  48f800:	cc                   	int3
  48f801:	cc                   	int3
  48f802:	cc                   	int3
  48f803:	cc                   	int3
  48f804:	cc                   	int3
  48f805:	cc                   	int3
  48f806:	cc                   	int3
  48f807:	cc                   	int3
  48f808:	cc                   	int3
  48f809:	cc                   	int3
  48f80a:	cc                   	int3
  48f80b:	cc                   	int3
  48f80c:	cc                   	int3
  48f80d:	cc                   	int3
  48f80e:	cc                   	int3
  48f80f:	cc                   	int3
  48f810:	cc                   	int3
  48f811:	cc                   	int3
  48f812:	cc                   	int3
  48f813:	cc                   	int3
  48f814:	cc                   	int3
  48f815:	cc                   	int3
  48f816:	cc                   	int3
  48f817:	cc                   	int3
  48f818:	cc                   	int3
  48f819:	cc                   	int3
  48f81a:	cc                   	int3
  48f81b:	cc                   	int3
  48f81c:	cc                   	int3
  48f81d:	cc                   	int3
  48f81e:	cc                   	int3
  48f81f:	cc                   	int3
  48f820:	cc                   	int3
  48f821:	cc                   	int3
  48f822:	cc                   	int3
  48f823:	cc                   	int3
  48f824:	cc                   	int3
  48f825:	cc                   	int3
  48f826:	cc                   	int3
  48f827:	cc                   	int3
  48f828:	cc                   	int3
  48f829:	cc                   	int3
  48f82a:	cc                   	int3
  48f82b:	cc                   	int3
  48f82c:	cc                   	int3
  48f82d:	cc                   	int3
  48f82e:	cc                   	int3
  48f82f:	cc                   	int3
  48f830:	cc                   	int3
  48f831:	cc                   	int3
  48f832:	cc                   	int3
  48f833:	cc                   	int3
  48f834:	cc                   	int3
  48f835:	cc                   	int3
  48f836:	cc                   	int3
  48f837:	cc                   	int3
  48f838:	cc                   	int3
  48f839:	cc                   	int3
  48f83a:	cc                   	int3
  48f83b:	cc                   	int3
  48f83c:	cc                   	int3
  48f83d:	cc                   	int3
  48f83e:	cc                   	int3
  48f83f:	cc                   	int3
  48f840:	cc                   	int3
  48f841:	cc                   	int3
  48f842:	cc                   	int3
  48f843:	cc                   	int3
  48f844:	cc                   	int3
  48f845:	cc                   	int3
  48f846:	cc                   	int3
  48f847:	cc                   	int3
  48f848:	cc                   	int3
  48f849:	cc                   	int3
  48f84a:	cc                   	int3
  48f84b:	cc                   	int3
  48f84c:	cc                   	int3
  48f84d:	cc                   	int3
  48f84e:	cc                   	int3
  48f84f:	cc                   	int3
  48f850:	cc                   	int3
  48f851:	cc                   	int3
  48f852:	cc                   	int3
  48f853:	cc                   	int3
  48f854:	cc                   	int3
  48f855:	cc                   	int3
  48f856:	cc                   	int3
  48f857:	cc                   	int3
  48f858:	cc                   	int3
  48f859:	cc                   	int3
  48f85a:	cc                   	int3
  48f85b:	cc                   	int3
  48f85c:	cc                   	int3
  48f85d:	cc                   	int3
  48f85e:	cc                   	int3
  48f85f:	cc                   	int3
  48f860:	cc                   	int3
  48f861:	cc                   	int3
  48f862:	cc                   	int3
  48f863:	cc                   	int3
  48f864:	cc                   	int3
  48f865:	cc                   	int3
  48f866:	cc                   	int3
  48f867:	cc                   	int3
  48f868:	cc                   	int3
  48f869:	cc                   	int3
  48f86a:	cc                   	int3
  48f86b:	cc                   	int3
  48f86c:	cc                   	int3
  48f86d:	cc                   	int3
  48f86e:	cc                   	int3
  48f86f:	cc                   	int3
  48f870:	cc                   	int3
  48f871:	cc                   	int3
  48f872:	cc                   	int3
  48f873:	cc                   	int3
  48f874:	cc                   	int3
  48f875:	cc                   	int3
  48f876:	cc                   	int3
  48f877:	cc                   	int3
  48f878:	cc                   	int3
  48f879:	cc                   	int3
  48f87a:	cc                   	int3
  48f87b:	cc                   	int3
  48f87c:	cc                   	int3
  48f87d:	cc                   	int3
  48f87e:	cc                   	int3
  48f87f:	cc                   	int3
  48f880:	cc                   	int3
  48f881:	cc                   	int3
  48f882:	cc                   	int3
  48f883:	cc                   	int3
  48f884:	cc                   	int3
  48f885:	cc                   	int3
  48f886:	cc                   	int3
  48f887:	cc                   	int3
  48f888:	cc                   	int3
  48f889:	cc                   	int3
  48f88a:	cc                   	int3
  48f88b:	cc                   	int3
  48f88c:	cc                   	int3
  48f88d:	cc                   	int3
  48f88e:	cc                   	int3
  48f88f:	cc                   	int3
  48f890:	cc                   	int3
  48f891:	cc                   	int3
  48f892:	cc                   	int3
  48f893:	cc                   	int3
  48f894:	cc                   	int3
  48f895:	cc                   	int3
  48f896:	cc                   	int3
  48f897:	cc                   	int3
  48f898:	cc                   	int3
  48f899:	cc                   	int3
  48f89a:	cc                   	int3
  48f89b:	cc                   	int3
  48f89c:	cc                   	int3
  48f89d:	cc                   	int3
  48f89e:	cc                   	int3
  48f89f:	cc                   	int3
  48f8a0:	cc                   	int3
  48f8a1:	cc                   	int3
  48f8a2:	cc                   	int3
  48f8a3:	cc                   	int3
  48f8a4:	cc                   	int3
  48f8a5:	cc                   	int3
  48f8a6:	cc                   	int3
  48f8a7:	cc                   	int3
  48f8a8:	cc                   	int3
  48f8a9:	cc                   	int3
  48f8aa:	cc                   	int3
  48f8ab:	cc                   	int3
  48f8ac:	cc                   	int3
  48f8ad:	cc                   	int3
  48f8ae:	cc                   	int3
  48f8af:	cc                   	int3
  48f8b0:	cc                   	int3
  48f8b1:	cc                   	int3
  48f8b2:	cc                   	int3
  48f8b3:	cc                   	int3
  48f8b4:	cc                   	int3
  48f8b5:	cc                   	int3
  48f8b6:	cc                   	int3
  48f8b7:	cc                   	int3
  48f8b8:	cc                   	int3
  48f8b9:	cc                   	int3
  48f8ba:	cc                   	int3
  48f8bb:	cc                   	int3
  48f8bc:	cc                   	int3
  48f8bd:	cc                   	int3
  48f8be:	cc                   	int3
  48f8bf:	cc                   	int3
  48f8c0:	cc                   	int3
  48f8c1:	cc                   	int3
  48f8c2:	cc                   	int3
  48f8c3:	cc                   	int3
  48f8c4:	cc                   	int3
  48f8c5:	cc                   	int3
  48f8c6:	cc                   	int3
  48f8c7:	cc                   	int3
  48f8c8:	cc                   	int3
  48f8c9:	cc                   	int3
  48f8ca:	cc                   	int3
  48f8cb:	cc                   	int3
  48f8cc:	cc                   	int3
  48f8cd:	cc                   	int3
  48f8ce:	cc                   	int3
  48f8cf:	cc                   	int3
