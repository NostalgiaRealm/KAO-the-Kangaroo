
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

100051f0 <.text+0x41f0>:
100051f0:	55                   	push   ebp
100051f1:	8b ec                	mov    ebp,esp
100051f3:	83 ec 34             	sub    esp,0x34
100051f6:	a1 68 e1 0d 10       	mov    eax,ds:0x100de168
100051fb:	53                   	push   ebx
100051fc:	33 db                	xor    ebx,ebx
100051fe:	56                   	push   esi
100051ff:	3b c3                	cmp    eax,ebx
10005201:	0f 85 3f 02 00 00    	jne    0x10005446
10005207:	8b 4d 0c             	mov    ecx,DWORD PTR [ebp+0xc]
1000520a:	3b cb                	cmp    ecx,ebx
1000520c:	7d 0e                	jge    0x1000521c
1000520e:	f7 d9                	neg    ecx
10005210:	c7 45 f0 05 00 00 00 	mov    DWORD PTR [ebp-0x10],0x5
10005217:	89 4d 0c             	mov    DWORD PTR [ebp+0xc],ecx
1000521a:	eb 07                	jmp    0x10005223
1000521c:	c7 45 f0 06 00 00 00 	mov    DWORD PTR [ebp-0x10],0x6
10005223:	3b cb                	cmp    ecx,ebx
10005225:	0f 8e c3 01 00 00    	jle    0x100053ee
1000522b:	8b 45 08             	mov    eax,DWORD PTR [ebp+0x8]
1000522e:	57                   	push   edi
1000522f:	ba 94 e1 0d 10       	mov    edx,0x100de194
10005234:	bf 90 e1 0d 10       	mov    edi,0x100de190
10005239:	8b f2                	mov    esi,edx
1000523b:	2b f8                	sub    edi,eax
1000523d:	8d 48 18             	lea    ecx,[eax+0x18]
10005240:	2b f0                	sub    esi,eax
10005242:	8b 45 0c             	mov    eax,DWORD PTR [ebp+0xc]
10005245:	89 75 ec             	mov    DWORD PTR [ebp-0x14],esi
10005248:	89 45 f4             	mov    DWORD PTR [ebp-0xc],eax
1000524b:	eb 03                	jmp    0x10005250
1000524d:	8b 75 ec             	mov    esi,DWORD PTR [ebp-0x14]
10005250:	8b 41 e8             	mov    eax,DWORD PTR [ecx-0x18]
10005253:	89 42 fc             	mov    DWORD PTR [edx-0x4],eax
10005256:	8b 41 ec             	mov    eax,DWORD PTR [ecx-0x14]
10005259:	89 02                	mov    DWORD PTR [edx],eax
1000525b:	d9 41 f4             	fld    DWORD PTR [ecx-0xc]
1000525e:	dc 0d 60 80 01 10    	fmul   QWORD PTR ds:0x10018060
10005264:	d8 05 40 e1 0d 10    	fadd   DWORD PTR ds:0x100de140
1000526a:	d9 52 04             	fst    DWORD PTR [edx+0x4]
1000526d:	d9 5a 08             	fstp   DWORD PTR [edx+0x8]
10005270:	8b 41 f8             	mov    eax,DWORD PTR [ecx-0x8]
10005273:	89 04 0f             	mov    DWORD PTR [edi+ecx*1],eax
10005276:	8b 41 fc             	mov    eax,DWORD PTR [ecx-0x4]
10005279:	89 04 0e             	mov    DWORD PTR [esi+ecx*1],eax
1000527c:	8b 41 f0             	mov    eax,DWORD PTR [ecx-0x10]
1000527f:	89 45 fc             	mov    DWORD PTR [ebp-0x4],eax
10005282:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
10005287:	3b c3                	cmp    eax,ebx
10005289:	74 4d                	je     0x100052d8
1000528b:	d9 45 fc             	fld    DWORD PTR [ebp-0x4]
1000528e:	d8 1d 94 e9 0d 10    	fcomp  DWORD PTR ds:0x100de994
10005294:	df e0                	fnstsw ax
10005296:	f6 c4 01             	test   ah,0x1
10005299:	75 3d                	jne    0x100052d8
1000529b:	d9 45 fc             	fld    DWORD PTR [ebp-0x4]
1000529e:	d8 1d 68 e4 01 10    	fcomp  DWORD PTR ds:0x1001e468
100052a4:	df e0                	fnstsw ax
100052a6:	f6 c4 41             	test   ah,0x41
100052a9:	75 04                	jne    0x100052af
100052ab:	33 f6                	xor    esi,esi
100052ad:	eb 2e                	jmp    0x100052dd
100052af:	d9 45 fc             	fld    DWORD PTR [ebp-0x4]
100052b2:	d8 25 94 e9 0d 10    	fsub   DWORD PTR ds:0x100de994
100052b8:	d8 0d 90 e9 0d 10    	fmul   DWORD PTR ds:0x100de990
100052be:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
100052c1:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
100052c4:	db 1d b8 ee 0d 10    	fistp  DWORD PTR ds:0x100deeb8
100052ca:	a1 b8 ee 0d 10       	mov    eax,ds:0x100deeb8
100052cf:	be ff 00 00 00       	mov    esi,0xff
100052d4:	2b f0                	sub    esi,eax
100052d6:	eb 05                	jmp    0x100052dd
100052d8:	be ff 00 00 00       	mov    esi,0xff
100052dd:	a1 58 e1 0d 10       	mov    eax,ds:0x100de158
100052e2:	89 75 f8             	mov    DWORD PTR [ebp-0x8],esi
100052e5:	83 f8 01             	cmp    eax,0x1
100052e8:	8b 01                	mov    eax,DWORD PTR [ecx]
100052ea:	0f 85 de 00 00 00    	jne    0x100053ce
100052f0:	8b d8                	mov    ebx,eax
100052f2:	c1 eb 18             	shr    ebx,0x18
100052f5:	89 5d 08             	mov    DWORD PTR [ebp+0x8],ebx
100052f8:	83 fe 40             	cmp    esi,0x40
100052fb:	db 45 08             	fild   DWORD PTR [ebp+0x8]
100052fe:	dc 0d 50 80 01 10    	fmul   QWORD PTR ds:0x10018050
10005304:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
10005307:	7d 0f                	jge    0x10005318
10005309:	db 45 f8             	fild   DWORD PTR [ebp-0x8]
1000530c:	dc 0d 70 80 01 10    	fmul   QWORD PTR ds:0x10018070
10005312:	d8 4d 08             	fmul   DWORD PTR [ebp+0x8]
10005315:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
10005318:	c1 e8 10             	shr    eax,0x10
1000531b:	25 ff 00 00 00       	and    eax,0xff
10005320:	33 db                	xor    ebx,ebx
10005322:	89 45 dc             	mov    DWORD PTR [ebp-0x24],eax
10005325:	89 5d e0             	mov    DWORD PTR [ebp-0x20],ebx
10005328:	df 6d dc             	fild   QWORD PTR [ebp-0x24]
1000532b:	d8 4d 08             	fmul   DWORD PTR [ebp+0x8]
1000532e:	d9 5d f8             	fstp   DWORD PTR [ebp-0x8]
10005331:	d9 45 f8             	fld    DWORD PTR [ebp-0x8]
10005334:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
1000533a:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
10005340:	a0 c8 ee 0d 10       	mov    al,ds:0x100deec8
10005345:	89 5d d8             	mov    DWORD PTR [ebp-0x28],ebx
10005348:	88 45 e8             	mov    BYTE PTR [ebp-0x18],al
1000534b:	8b 01                	mov    eax,DWORD PTR [ecx]
1000534d:	c1 e8 08             	shr    eax,0x8
10005350:	25 ff 00 00 00       	and    eax,0xff
10005355:	89 45 d4             	mov    DWORD PTR [ebp-0x2c],eax
10005358:	df 6d d4             	fild   QWORD PTR [ebp-0x2c]
1000535b:	d8 4d 08             	fmul   DWORD PTR [ebp+0x8]
1000535e:	d9 5d f8             	fstp   DWORD PTR [ebp-0x8]
10005361:	d9 45 f8             	fld    DWORD PTR [ebp-0x8]
10005364:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
1000536a:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
10005370:	a0 c8 ee 0d 10       	mov    al,ds:0x100deec8
10005375:	89 5d d0             	mov    DWORD PTR [ebp-0x30],ebx
10005378:	88 45 e4             	mov    BYTE PTR [ebp-0x1c],al
1000537b:	8b 01                	mov    eax,DWORD PTR [ecx]
1000537d:	25 ff 00 00 00       	and    eax,0xff
10005382:	89 45 cc             	mov    DWORD PTR [ebp-0x34],eax
10005385:	df 6d cc             	fild   QWORD PTR [ebp-0x34]
10005388:	d8 4d 08             	fmul   DWORD PTR [ebp+0x8]
1000538b:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
1000538e:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
10005391:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
10005397:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
1000539d:	8b 45 e8             	mov    eax,DWORD PTR [ebp-0x18]
100053a0:	8b 75 e4             	mov    esi,DWORD PTR [ebp-0x1c]
100053a3:	25 ff 00 00 00       	and    eax,0xff
100053a8:	81 e6 ff 00 00 00    	and    esi,0xff
100053ae:	0d 00 ff ff ff       	or     eax,0xffffff00
100053b3:	c1 e0 08             	shl    eax,0x8
100053b6:	0b c6                	or     eax,esi
100053b8:	8b 35 c8 ee 0d 10    	mov    esi,DWORD PTR ds:0x100deec8
100053be:	c1 e0 08             	shl    eax,0x8
100053c1:	81 e6 ff 00 00 00    	and    esi,0xff
100053c7:	0b c6                	or     eax,esi
100053c9:	89 42 0c             	mov    DWORD PTR [edx+0xc],eax
100053cc:	eb 09                	jmp    0x100053d7
100053ce:	c1 e6 18             	shl    esi,0x18
100053d1:	89 42 0c             	mov    DWORD PTR [edx+0xc],eax
100053d4:	89 72 10             	mov    DWORD PTR [edx+0x10],esi
100053d7:	8b 45 f4             	mov    eax,DWORD PTR [ebp-0xc]
100053da:	83 c2 20             	add    edx,0x20
100053dd:	83 c1 20             	add    ecx,0x20
100053e0:	48                   	dec    eax
100053e1:	89 45 f4             	mov    DWORD PTR [ebp-0xc],eax
100053e4:	0f 85 63 fe ff ff    	jne    0x1000524d
100053ea:	8b 4d 0c             	mov    ecx,DWORD PTR [ebp+0xc]
100053ed:	5f                   	pop    edi
100053ee:	8b 35 5c e1 0d 10    	mov    esi,DWORD PTR ds:0x100de15c
100053f4:	8b 15 70 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de170
100053fa:	f7 de                	neg    esi
100053fc:	1b f6                	sbb    esi,esi
100053fe:	8d 44 0a fe          	lea    eax,[edx+ecx*1-0x2]
10005402:	83 e6 04             	and    esi,0x4
10005405:	a3 70 e1 0d 10       	mov    ds:0x100de170,eax
1000540a:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000540f:	83 ce 18             	or     esi,0x18
10005412:	56                   	push   esi
10005413:	51                   	push   ecx
10005414:	8b 4d f0             	mov    ecx,DWORD PTR [ebp-0x10]
10005417:	8b 10                	mov    edx,DWORD PTR [eax]
10005419:	68 90 e1 0d 10       	push   0x100de190
1000541e:	68 c4 01 00 00       	push   0x1c4
10005423:	51                   	push   ecx
10005424:	50                   	push   eax
10005425:	ff 52 70             	call   DWORD PTR [edx+0x70]
10005428:	3b c3                	cmp    eax,ebx
1000542a:	74 1a                	je     0x10005446
1000542c:	8b 15 30 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de130
10005432:	50                   	push   eax
10005433:	8d 72 0c             	lea    esi,[edx+0xc]
10005436:	e8 ba bc ff ff       	call   0x100010f5
1000543b:	50                   	push   eax
1000543c:	68 34 e5 01 10       	push   0x1001e534
10005441:	ff 16                	call   DWORD PTR [esi]
10005443:	83 c4 0c             	add    esp,0xc
10005446:	5e                   	pop    esi
10005447:	5b                   	pop    ebx
10005448:	8b e5                	mov    esp,ebp
1000544a:	5d                   	pop    ebp
1000544b:	c3                   	ret
1000544c:	90                   	nop
1000544d:	90                   	nop
1000544e:	90                   	nop
1000544f:	90                   	nop
10005450:	cc                   	int3
10005451:	cc                   	int3
10005452:	cc                   	int3
10005453:	cc                   	int3
10005454:	cc                   	int3
10005455:	cc                   	int3
10005456:	cc                   	int3
10005457:	cc                   	int3
10005458:	cc                   	int3
10005459:	cc                   	int3
1000545a:	cc                   	int3
1000545b:	cc                   	int3
1000545c:	cc                   	int3
1000545d:	cc                   	int3
1000545e:	cc                   	int3
1000545f:	cc                   	int3
10005460:	cc                   	int3
10005461:	cc                   	int3
10005462:	cc                   	int3
10005463:	cc                   	int3
10005464:	cc                   	int3
10005465:	cc                   	int3
10005466:	cc                   	int3
10005467:	cc                   	int3
10005468:	cc                   	int3
10005469:	cc                   	int3
1000546a:	cc                   	int3
1000546b:	cc                   	int3
1000546c:	cc                   	int3
1000546d:	cc                   	int3
1000546e:	cc                   	int3
1000546f:	cc                   	int3
10005470:	cc                   	int3
10005471:	cc                   	int3
10005472:	cc                   	int3
10005473:	cc                   	int3
10005474:	cc                   	int3
10005475:	cc                   	int3
10005476:	cc                   	int3
10005477:	cc                   	int3
10005478:	cc                   	int3
10005479:	cc                   	int3
1000547a:	cc                   	int3
1000547b:	cc                   	int3
1000547c:	cc                   	int3
1000547d:	cc                   	int3
1000547e:	cc                   	int3
1000547f:	cc                   	int3
10005480:	cc                   	int3
10005481:	cc                   	int3
10005482:	cc                   	int3
10005483:	cc                   	int3
10005484:	cc                   	int3
10005485:	cc                   	int3
10005486:	cc                   	int3
10005487:	cc                   	int3
10005488:	cc                   	int3
10005489:	cc                   	int3
1000548a:	cc                   	int3
1000548b:	cc                   	int3
1000548c:	cc                   	int3
1000548d:	cc                   	int3
1000548e:	cc                   	int3
1000548f:	cc                   	int3
