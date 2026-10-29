
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047c200 <.text+0x7b200>:
  47c200:	55                   	push   ebp
  47c201:	56                   	push   esi
  47c202:	8b 74 24 0c          	mov    esi,DWORD PTR [esp+0xc]
  47c206:	57                   	push   edi
  47c207:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
  47c20b:	33 ed                	xor    ebp,ebp
  47c20d:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  47c210:	8b 07                	mov    eax,DWORD PTR [edi]
  47c212:	89 06                	mov    DWORD PTR [esi],eax
  47c214:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  47c217:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  47c21a:	8b 57 08             	mov    edx,DWORD PTR [edi+0x8]
  47c21d:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  47c220:	e8 a1 55 f8 ff       	call   0x4017c6
  47c225:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  47c22b:	dc 2d 20 74 4c 00    	fsubr  QWORD PTR ds:0x4c7420
  47c231:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  47c234:	e8 8d 55 f8 ff       	call   0x4017c6
  47c239:	dc 0d b0 74 4c 00    	fmul   QWORD PTR ds:0x4c74b0
  47c23f:	dc 05 20 74 4c 00    	fadd   QWORD PTR ds:0x4c7420
  47c245:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  47c248:	e8 79 55 f8 ff       	call   0x4017c6
  47c24d:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  47c253:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  47c256:	c7 46 1c ae 47 61 be 	mov    DWORD PTR [esi+0x1c],0xbe6147ae
  47c25d:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  47c260:	dc 2d 20 74 4c 00    	fsubr  QWORD PTR ds:0x4c7420
  47c266:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  47c269:	e8 58 55 f8 ff       	call   0x4017c6
  47c26e:	dc 0d 78 79 4c 00    	fmul   QWORD PTR ds:0x4c7978
  47c274:	dc 05 08 71 4c 00    	fadd   QWORD PTR ds:0x4c7108
  47c27a:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  47c27d:	e8 44 55 f8 ff       	call   0x4017c6
  47c282:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  47c288:	e8 b3 6d 03 00       	call   0x4b3040
  47c28d:	2b c5                	sub    eax,ebp
  47c28f:	74 1b                	je     0x47c2ac
  47c291:	48                   	dec    eax
  47c292:	74 11                	je     0x47c2a5
  47c294:	48                   	dec    eax
  47c295:	74 0e                	je     0x47c2a5
  47c297:	e8 2a 55 f8 ff       	call   0x4017c6
  47c29c:	dd d8                	fstp   st(0)
  47c29e:	e8 23 55 f8 ff       	call   0x4017c6
  47c2a3:	dd d8                	fstp   st(0)
  47c2a5:	e8 1c 55 f8 ff       	call   0x4017c6
  47c2aa:	dd d8                	fstp   st(0)
  47c2ac:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  47c2af:	83 c8 ff             	or     eax,0xffffffff
  47c2b2:	3b c8                	cmp    ecx,eax
  47c2b4:	89 46 44             	mov    DWORD PTR [esi+0x44],eax
  47c2b7:	75 57                	jne    0x47c310
  47c2b9:	e8 08 55 f8 ff       	call   0x4017c6
  47c2be:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  47c2c4:	e8 77 6d 03 00       	call   0x4b3040
  47c2c9:	83 f8 03             	cmp    eax,0x3
  47c2cc:	77 1c                	ja     0x47c2ea
  47c2ce:	ff 24 85 14 c3 47 00 	jmp    DWORD PTR [eax*4+0x47c314]
  47c2d5:	a1 d0 fd 57 00       	mov    eax,ds:0x57fdd0
  47c2da:	eb 13                	jmp    0x47c2ef
  47c2dc:	a1 e8 fd 57 00       	mov    eax,ds:0x57fde8
  47c2e1:	eb 0c                	jmp    0x47c2ef
  47c2e3:	a1 f0 fd 57 00       	mov    eax,ds:0x57fdf0
  47c2e8:	eb 05                	jmp    0x47c2ef
  47c2ea:	a1 c8 fd 57 00       	mov    eax,ds:0x57fdc8
  47c2ef:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47c2f6:	50                   	push   eax
  47c2f7:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  47c2fa:	50                   	push   eax
  47c2fb:	e8 7d 66 f8 ff       	call   0x40297d
  47c300:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47c303:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  47c306:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  47c309:	83 c4 08             	add    esp,0x8
  47c30c:	c6 41 3e 01          	mov    BYTE PTR [ecx+0x3e],0x1
  47c310:	5f                   	pop    edi
  47c311:	5e                   	pop    esi
  47c312:	5d                   	pop    ebp
  47c313:	c3                   	ret
  47c314:	ea c2 47 00 d5 c2 47 	jmp    0x47c2:0xd50047c2
  47c31b:	00 dc                	add    ah,bl
  47c31d:	c2 47 00             	ret    0x47
  47c320:	e3 c2                	jecxz  0x47c2e4
  47c322:	47                   	inc    edi
  47c323:	00 90 90 90 90 90    	add    BYTE PTR [eax-0x6f6f6f70],dl
  47c329:	90                   	nop
  47c32a:	90                   	nop
  47c32b:	90                   	nop
  47c32c:	90                   	nop
  47c32d:	90                   	nop
  47c32e:	90                   	nop
  47c32f:	90                   	nop
  47c330:	cc                   	int3
  47c331:	cc                   	int3
  47c332:	cc                   	int3
  47c333:	cc                   	int3
  47c334:	cc                   	int3
  47c335:	cc                   	int3
  47c336:	cc                   	int3
  47c337:	cc                   	int3
  47c338:	cc                   	int3
  47c339:	cc                   	int3
  47c33a:	cc                   	int3
  47c33b:	cc                   	int3
  47c33c:	cc                   	int3
  47c33d:	cc                   	int3
  47c33e:	cc                   	int3
  47c33f:	cc                   	int3
  47c340:	cc                   	int3
  47c341:	cc                   	int3
  47c342:	cc                   	int3
  47c343:	cc                   	int3
  47c344:	cc                   	int3
  47c345:	cc                   	int3
  47c346:	cc                   	int3
  47c347:	cc                   	int3
  47c348:	cc                   	int3
  47c349:	cc                   	int3
  47c34a:	cc                   	int3
  47c34b:	cc                   	int3
  47c34c:	cc                   	int3
  47c34d:	cc                   	int3
  47c34e:	cc                   	int3
  47c34f:	cc                   	int3
  47c350:	cc                   	int3
  47c351:	cc                   	int3
  47c352:	cc                   	int3
  47c353:	cc                   	int3
  47c354:	cc                   	int3
  47c355:	cc                   	int3
  47c356:	cc                   	int3
  47c357:	cc                   	int3
  47c358:	cc                   	int3
  47c359:	cc                   	int3
  47c35a:	cc                   	int3
  47c35b:	cc                   	int3
  47c35c:	cc                   	int3
  47c35d:	cc                   	int3
  47c35e:	cc                   	int3
  47c35f:	cc                   	int3
  47c360:	cc                   	int3
  47c361:	cc                   	int3
  47c362:	cc                   	int3
  47c363:	cc                   	int3
  47c364:	cc                   	int3
  47c365:	cc                   	int3
  47c366:	cc                   	int3
  47c367:	cc                   	int3
  47c368:	cc                   	int3
  47c369:	cc                   	int3
  47c36a:	cc                   	int3
  47c36b:	cc                   	int3
  47c36c:	cc                   	int3
  47c36d:	cc                   	int3
  47c36e:	cc                   	int3
  47c36f:	cc                   	int3
  47c370:	cc                   	int3
  47c371:	cc                   	int3
  47c372:	cc                   	int3
  47c373:	cc                   	int3
  47c374:	cc                   	int3
  47c375:	cc                   	int3
  47c376:	cc                   	int3
  47c377:	cc                   	int3
  47c378:	cc                   	int3
  47c379:	cc                   	int3
  47c37a:	cc                   	int3
  47c37b:	cc                   	int3
  47c37c:	cc                   	int3
  47c37d:	cc                   	int3
  47c37e:	cc                   	int3
  47c37f:	cc                   	int3
  47c380:	83 ec 0c             	sub    esp,0xc
  47c383:	55                   	push   ebp
  47c384:	56                   	push   esi
  47c385:	8b 74 24 18          	mov    esi,DWORD PTR [esp+0x18]
  47c389:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  47c38f:	8d 46 1c             	lea    eax,[esi+0x1c]
  47c392:	50                   	push   eax
  47c393:	51                   	push   ecx
  47c394:	e8 98 4d f8 ff       	call   0x401131
  47c399:	8b 96 98 00 00 00    	mov    edx,DWORD PTR [esi+0x98]
  47c39f:	68 00 00 80 42       	push   0x42800000
  47c3a4:	68 00 00 80 42       	push   0x42800000
  47c3a9:	68 00 00 ff 43       	push   0x43ff0000
  47c3ae:	52                   	push   edx
  47c3af:	e8 0c 50 f8 ff       	call   0x4013c0
  47c3b4:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  47c3ba:	8b 8e 84 00 00 00    	mov    ecx,DWORD PTR [esi+0x84]
  47c3c0:	83 c4 18             	add    esp,0x18
  47c3c3:	42                   	inc    edx
  47c3c4:	8b c2                	mov    eax,edx
  47c3c6:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  47c3cc:	3b c1                	cmp    eax,ecx
  47c3ce:	7c 11                	jl     0x47c3e1
  47c3d0:	6a 01                	push   0x1
  47c3d2:	56                   	push   esi
  47c3d3:	e8 37 51 f8 ff       	call   0x40150f
  47c3d8:	83 c4 08             	add    esp,0x8
  47c3db:	5e                   	pop    esi
  47c3dc:	5d                   	pop    ebp
  47c3dd:	83 c4 0c             	add    esp,0xc
  47c3e0:	c3                   	ret
  47c3e1:	8b 06                	mov    eax,DWORD PTR [esi]
  47c3e3:	33 ed                	xor    ebp,ebp
  47c3e5:	3b c5                	cmp    eax,ebp
  47c3e7:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  47c3eb:	0f 86 3a 01 00 00    	jbe    0x47c52b
  47c3f1:	53                   	push   ebx
  47c3f2:	57                   	push   edi
  47c3f3:	33 ff                	xor    edi,edi
  47c3f5:	eb 02                	jmp    0x47c3f9
  47c3f7:	33 ed                	xor    ebp,ebp
  47c3f9:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47c3fc:	8b c7                	mov    eax,edi
  47c3fe:	03 c2                	add    eax,edx
  47c400:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47c403:	d8 00                	fadd   DWORD PTR [eax]
  47c405:	d9 18                	fstp   DWORD PTR [eax]
  47c407:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47c40a:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47c40d:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47c410:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47c413:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47c416:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47c419:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47c41c:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47c41f:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47c422:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47c425:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47c428:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47c42b:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47c42e:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47c431:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47c434:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  47c437:	41                   	inc    ecx
  47c438:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  47c43b:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47c43e:	db 44 07 48          	fild   DWORD PTR [edi+eax*1+0x48]
  47c442:	8d 0c 07             	lea    ecx,[edi+eax*1]
  47c445:	8b c1                	mov    eax,ecx
  47c447:	da b6 84 00 00 00    	fidiv  DWORD PTR [esi+0x84]
  47c44d:	8b 10                	mov    edx,DWORD PTR [eax]
  47c44f:	8b 58 04             	mov    ebx,DWORD PTR [eax+0x4]
  47c452:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47c455:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  47c459:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47c45f:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c465:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  47c46b:	df e0                	fnstsw ax
  47c46d:	f6 c4 01             	test   ah,0x1
  47c470:	74 08                	je     0x47c47a
  47c472:	dd d8                	fstp   st(0)
  47c474:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  47c47a:	d9 c0                	fld    st(0)
  47c47c:	dc 0d 88 79 4c 00    	fmul   QWORD PTR ds:0x4c7988
  47c482:	d8 49 3c             	fmul   DWORD PTR [ecx+0x3c]
  47c485:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  47c488:	dc 0d e0 74 4c 00    	fmul   QWORD PTR ds:0x4c74e0
  47c48e:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  47c491:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  47c494:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47c497:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  47c49b:	89 28                	mov    DWORD PTR [eax],ebp
  47c49d:	89 68 04             	mov    DWORD PTR [eax+0x4],ebp
  47c4a0:	89 68 08             	mov    DWORD PTR [eax+0x8],ebp
  47c4a3:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47c4a6:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  47c4ac:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  47c4b0:	83 e1 3f             	and    ecx,0x3f
  47c4b3:	c1 e1 0a             	shl    ecx,0xa
  47c4b6:	8d 68 0c             	lea    ebp,[eax+0xc]
  47c4b9:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  47c4bd:	89 55 00             	mov    DWORD PTR [ebp+0x0],edx
  47c4c0:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  47c4c4:	89 5d 04             	mov    DWORD PTR [ebp+0x4],ebx
  47c4c7:	89 55 08             	mov    DWORD PTR [ebp+0x8],edx
  47c4ca:	33 d2                	xor    edx,edx
  47c4cc:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  47c4d2:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  47c4d6:	0f 94 c1             	sete   cl
  47c4d9:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  47c4dd:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  47c4e0:	80 e1 01             	and    cl,0x1
  47c4e3:	80 e2 ef             	and    dl,0xef
  47c4e6:	c0 e1 04             	shl    cl,0x4
  47c4e9:	0a ca                	or     cl,dl
  47c4eb:	80 c9 0c             	or     cl,0xc
  47c4ee:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  47c4f1:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47c4f4:	8b 6c 07 44          	mov    ebp,DWORD PTR [edi+eax*1+0x44]
  47c4f8:	8d 1c 07             	lea    ebx,[edi+eax*1]
  47c4fb:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  47c501:	e8 3a 6b 03 00       	call   0x4b3040
  47c506:	8b 4b 54             	mov    ecx,DWORD PTR [ebx+0x54]
  47c509:	83 c7 60             	add    edi,0x60
  47c50c:	c1 e0 18             	shl    eax,0x18
  47c50f:	0b e8                	or     ebp,eax
  47c511:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  47c515:	89 69 34             	mov    DWORD PTR [ecx+0x34],ebp
  47c518:	8b 0e                	mov    ecx,DWORD PTR [esi]
  47c51a:	40                   	inc    eax
  47c51b:	3b c1                	cmp    eax,ecx
  47c51d:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  47c521:	0f 82 d0 fe ff ff    	jb     0x47c3f7
  47c527:	5f                   	pop    edi
  47c528:	33 ed                	xor    ebp,ebp
  47c52a:	5b                   	pop    ebx
  47c52b:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  47c531:	83 f9 0f             	cmp    ecx,0xf
  47c534:	7d 22                	jge    0x47c558
  47c536:	b8 0f 00 00 00       	mov    eax,0xf
  47c53b:	51                   	push   ecx
  47c53c:	2b c1                	sub    eax,ecx
  47c53e:	8d 14 40             	lea    edx,[eax+eax*2]
  47c541:	8b 86 98 00 00 00    	mov    eax,DWORD PTR [esi+0x98]
  47c547:	c1 e2 04             	shl    edx,0x4
  47c54a:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  47c54e:	db 44 24 1c          	fild   DWORD PTR [esp+0x1c]
  47c552:	d9 1c 24             	fstp   DWORD PTR [esp]
  47c555:	50                   	push   eax
  47c556:	eb 08                	jmp    0x47c560
  47c558:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  47c55e:	55                   	push   ebp
  47c55f:	51                   	push   ecx
  47c560:	e8 bc 56 f8 ff       	call   0x401c21
  47c565:	8b 86 88 00 00 00    	mov    eax,DWORD PTR [esi+0x88]
  47c56b:	83 c4 08             	add    esp,0x8
  47c56e:	83 f8 05             	cmp    eax,0x5
  47c571:	75 2f                	jne    0x47c5a2
  47c573:	83 7e 64 63          	cmp    DWORD PTR [esi+0x64],0x63
  47c577:	75 29                	jne    0x47c5a2
  47c579:	55                   	push   ebp
  47c57a:	55                   	push   ebp
  47c57b:	68 00 00 00 45       	push   0x45000000
  47c580:	68 00 00 80 44       	push   0x44800000
  47c585:	68 24 8d 57 00       	push   0x578d24
  47c58a:	6a 01                	push   0x1
  47c58c:	68 f8 df 4d 00       	push   0x4ddff8
  47c591:	e8 50 64 f8 ff       	call   0x4029e6
  47c596:	83 c4 08             	add    esp,0x8
  47c599:	50                   	push   eax
  47c59a:	e8 41 51 f8 ff       	call   0x4016e0
  47c59f:	83 c4 18             	add    esp,0x18
  47c5a2:	5e                   	pop    esi
  47c5a3:	5d                   	pop    ebp
  47c5a4:	83 c4 0c             	add    esp,0xc
  47c5a7:	c3                   	ret
  47c5a8:	90                   	nop
  47c5a9:	90                   	nop
  47c5aa:	90                   	nop
  47c5ab:	90                   	nop
  47c5ac:	90                   	nop
  47c5ad:	90                   	nop
  47c5ae:	90                   	nop
  47c5af:	90                   	nop
  47c5b0:	cc                   	int3
  47c5b1:	cc                   	int3
  47c5b2:	cc                   	int3
  47c5b3:	cc                   	int3
  47c5b4:	cc                   	int3
  47c5b5:	cc                   	int3
  47c5b6:	cc                   	int3
  47c5b7:	cc                   	int3
  47c5b8:	cc                   	int3
  47c5b9:	cc                   	int3
  47c5ba:	cc                   	int3
  47c5bb:	cc                   	int3
  47c5bc:	cc                   	int3
  47c5bd:	cc                   	int3
  47c5be:	cc                   	int3
  47c5bf:	cc                   	int3
  47c5c0:	cc                   	int3
  47c5c1:	cc                   	int3
  47c5c2:	cc                   	int3
  47c5c3:	cc                   	int3
  47c5c4:	cc                   	int3
  47c5c5:	cc                   	int3
  47c5c6:	cc                   	int3
  47c5c7:	cc                   	int3
  47c5c8:	cc                   	int3
  47c5c9:	cc                   	int3
  47c5ca:	cc                   	int3
  47c5cb:	cc                   	int3
  47c5cc:	cc                   	int3
  47c5cd:	cc                   	int3
  47c5ce:	cc                   	int3
  47c5cf:	cc                   	int3
  47c5d0:	cc                   	int3
  47c5d1:	cc                   	int3
  47c5d2:	cc                   	int3
  47c5d3:	cc                   	int3
  47c5d4:	cc                   	int3
  47c5d5:	cc                   	int3
  47c5d6:	cc                   	int3
  47c5d7:	cc                   	int3
  47c5d8:	cc                   	int3
  47c5d9:	cc                   	int3
  47c5da:	cc                   	int3
  47c5db:	cc                   	int3
  47c5dc:	cc                   	int3
  47c5dd:	cc                   	int3
  47c5de:	cc                   	int3
  47c5df:	cc                   	int3
  47c5e0:	cc                   	int3
  47c5e1:	cc                   	int3
  47c5e2:	cc                   	int3
  47c5e3:	cc                   	int3
  47c5e4:	cc                   	int3
  47c5e5:	cc                   	int3
  47c5e6:	cc                   	int3
  47c5e7:	cc                   	int3
  47c5e8:	cc                   	int3
  47c5e9:	cc                   	int3
  47c5ea:	cc                   	int3
  47c5eb:	cc                   	int3
  47c5ec:	cc                   	int3
  47c5ed:	cc                   	int3
  47c5ee:	cc                   	int3
  47c5ef:	cc                   	int3
  47c5f0:	cc                   	int3
  47c5f1:	cc                   	int3
  47c5f2:	cc                   	int3
  47c5f3:	cc                   	int3
  47c5f4:	cc                   	int3
  47c5f5:	cc                   	int3
  47c5f6:	cc                   	int3
  47c5f7:	cc                   	int3
  47c5f8:	cc                   	int3
  47c5f9:	cc                   	int3
  47c5fa:	cc                   	int3
  47c5fb:	cc                   	int3
  47c5fc:	cc                   	int3
  47c5fd:	cc                   	int3
  47c5fe:	cc                   	int3
  47c5ff:	cc                   	int3
  47c600:	cc                   	int3
  47c601:	cc                   	int3
  47c602:	cc                   	int3
  47c603:	cc                   	int3
  47c604:	cc                   	int3
  47c605:	cc                   	int3
  47c606:	cc                   	int3
  47c607:	cc                   	int3
  47c608:	cc                   	int3
  47c609:	cc                   	int3
  47c60a:	cc                   	int3
  47c60b:	cc                   	int3
  47c60c:	cc                   	int3
  47c60d:	cc                   	int3
  47c60e:	cc                   	int3
  47c60f:	cc                   	int3
  47c610:	cc                   	int3
  47c611:	cc                   	int3
  47c612:	cc                   	int3
  47c613:	cc                   	int3
  47c614:	cc                   	int3
  47c615:	cc                   	int3
  47c616:	cc                   	int3
  47c617:	cc                   	int3
  47c618:	cc                   	int3
  47c619:	cc                   	int3
  47c61a:	cc                   	int3
  47c61b:	cc                   	int3
  47c61c:	cc                   	int3
  47c61d:	cc                   	int3
  47c61e:	cc                   	int3
  47c61f:	cc                   	int3
  47c620:	cc                   	int3
  47c621:	cc                   	int3
  47c622:	cc                   	int3
  47c623:	cc                   	int3
  47c624:	cc                   	int3
  47c625:	cc                   	int3
  47c626:	cc                   	int3
  47c627:	cc                   	int3
  47c628:	cc                   	int3
  47c629:	cc                   	int3
  47c62a:	cc                   	int3
  47c62b:	cc                   	int3
  47c62c:	cc                   	int3
  47c62d:	cc                   	int3
  47c62e:	cc                   	int3
  47c62f:	cc                   	int3
  47c630:	cc                   	int3
  47c631:	cc                   	int3
  47c632:	cc                   	int3
  47c633:	cc                   	int3
  47c634:	cc                   	int3
  47c635:	cc                   	int3
  47c636:	cc                   	int3
  47c637:	cc                   	int3
  47c638:	cc                   	int3
  47c639:	cc                   	int3
  47c63a:	cc                   	int3
  47c63b:	cc                   	int3
  47c63c:	cc                   	int3
  47c63d:	cc                   	int3
  47c63e:	cc                   	int3
  47c63f:	cc                   	int3
