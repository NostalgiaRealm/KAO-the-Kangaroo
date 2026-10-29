
.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004671c0 <.text+0x661c0>:
  4671c0:	a1 64 59 56 00       	mov    eax,ds:0x565964
  4671c5:	83 ec 74             	sub    esp,0x74
  4671c8:	85 c0                	test   eax,eax
  4671ca:	0f 84 17 02 00 00    	je     0x4673e7
  4671d0:	8b 0d 98 60 56 00    	mov    ecx,DWORD PTR ds:0x566098
  4671d6:	8b 50 38             	mov    edx,DWORD PTR [eax+0x38]
  4671d9:	33 c0                	xor    eax,eax
  4671db:	56                   	push   esi
  4671dc:	66 8b 41 12          	mov    ax,WORD PTR [ecx+0x12]
  4671e0:	33 f6                	xor    esi,esi
  4671e2:	66 8b 71 10          	mov    si,WORD PTR [ecx+0x10]
  4671e6:	c1 e0 04             	shl    eax,0x4
  4671e9:	03 c2                	add    eax,edx
  4671eb:	c1 e6 04             	shl    esi,0x4
  4671ee:	d9 00                	fld    DWORD PTR [eax]
  4671f0:	d8 24 16             	fsub   DWORD PTR [esi+edx*1]
  4671f3:	03 f2                	add    esi,edx
  4671f5:	56                   	push   esi
  4671f6:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  4671fa:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4671fd:	d8 66 04             	fsub   DWORD PTR [esi+0x4]
  467200:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  467204:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  467207:	d8 66 08             	fsub   DWORD PTR [esi+0x8]
  46720a:	33 c0                	xor    eax,eax
  46720c:	66 8b 41 14          	mov    ax,WORD PTR [ecx+0x14]
  467210:	8d 4c 24 20          	lea    ecx,[esp+0x20]
  467214:	c1 e0 04             	shl    eax,0x4
  467217:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  46721b:	03 c2                	add    eax,edx
  46721d:	50                   	push   eax
  46721e:	51                   	push   ecx
  46721f:	e8 61 aa f9 ff       	call   0x401c85
  467224:	8d 54 24 28          	lea    edx,[esp+0x28]
  467228:	8d 44 24 10          	lea    eax,[esp+0x10]
  46722c:	52                   	push   edx
  46722d:	8d 4c 24 38          	lea    ecx,[esp+0x38]
  467231:	50                   	push   eax
  467232:	51                   	push   ecx
  467233:	e8 f5 b6 f9 ff       	call   0x40292d
  467238:	8d 54 24 40          	lea    edx,[esp+0x40]
  46723c:	52                   	push   edx
  46723d:	e8 e7 a1 f9 ff       	call   0x401429
  467242:	d9 44 24 44          	fld    DWORD PTR [esp+0x44]
  467246:	d8 0e                	fmul   DWORD PTR [esi]
  467248:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  46724c:	d8 4e 04             	fmul   DWORD PTR [esi+0x4]
  46724f:	83 c4 1c             	add    esp,0x1c
  467252:	de c1                	faddp  st(1),st
  467254:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  467258:	d8 4e 08             	fmul   DWORD PTR [esi+0x8]
  46725b:	5e                   	pop    esi
  46725c:	de c1                	faddp  st(1),st
  46725e:	d9 e0                	fchs
  467260:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  467264:	d9 05 9c 69 56 00    	fld    DWORD PTR ds:0x56699c
  46726a:	d8 4c 24 28          	fmul   DWORD PTR [esp+0x28]
  46726e:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  467274:	df e0                	fnstsw ax
  467276:	f6 c4 41             	test   ah,0x41
  467279:	74 0e                	je     0x467289
  46727b:	c7 05 64 59 56 00 00 	mov    DWORD PTR ds:0x565964,0x0
  467282:	00 00 00 
  467285:	83 c4 74             	add    esp,0x74
  467288:	c3                   	ret
  467289:	8d 44 24 34          	lea    eax,[esp+0x34]
  46728d:	50                   	push   eax
  46728e:	e8 2c ac f9 ff       	call   0x401ebf
  467293:	d9 05 f4 69 56 00    	fld    DWORD PTR ds:0x5669f4
  467299:	d9 05 f8 69 56 00    	fld    DWORD PTR ds:0x5669f8
  46729f:	d9 05 fc 69 56 00    	fld    DWORD PTR ds:0x5669fc
  4672a5:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  4672a9:	d8 c9                	fmul   st,st(1)
  4672ab:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  4672af:	d8 cb                	fmul   st,st(3)
  4672b1:	8d 4c 24 10          	lea    ecx,[esp+0x10]
  4672b5:	51                   	push   ecx
  4672b6:	de c1                	faddp  st(1),st
  4672b8:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  4672bc:	d8 cc                	fmul   st,st(4)
  4672be:	de c1                	faddp  st(1),st
  4672c0:	d8 44 24 6c          	fadd   DWORD PTR [esp+0x6c]
  4672c4:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  4672c8:	d9 44 24 60          	fld    DWORD PTR [esp+0x60]
  4672cc:	d8 c9                	fmul   st,st(1)
  4672ce:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  4672d2:	d8 cb                	fmul   st,st(3)
  4672d4:	de c1                	faddp  st(1),st
  4672d6:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  4672da:	d8 cc                	fmul   st,st(4)
  4672dc:	de c1                	faddp  st(1),st
  4672de:	d8 44 24 70          	fadd   DWORD PTR [esp+0x70]
  4672e2:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  4672e6:	d9 44 24 64          	fld    DWORD PTR [esp+0x64]
  4672ea:	d8 c9                	fmul   st,st(1)
  4672ec:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  4672f0:	d8 cb                	fmul   st,st(3)
  4672f2:	de c1                	faddp  st(1),st
  4672f4:	d9 44 24 44          	fld    DWORD PTR [esp+0x44]
  4672f8:	d8 cc                	fmul   st,st(4)
  4672fa:	de c1                	faddp  st(1),st
  4672fc:	d8 44 24 74          	fadd   DWORD PTR [esp+0x74]
  467300:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  467304:	dd d8                	fstp   st(0)
  467306:	dd d8                	fstp   st(0)
  467308:	dd d8                	fstp   st(0)
  46730a:	d9 05 c4 60 56 00    	fld    DWORD PTR ds:0x5660c4
  467310:	d9 05 c8 60 56 00    	fld    DWORD PTR ds:0x5660c8
  467316:	d9 05 cc 60 56 00    	fld    DWORD PTR ds:0x5660cc
  46731c:	d9 44 24 5c          	fld    DWORD PTR [esp+0x5c]
  467320:	d8 c9                	fmul   st,st(1)
  467322:	d9 44 24 4c          	fld    DWORD PTR [esp+0x4c]
  467326:	d8 cb                	fmul   st,st(3)
  467328:	de c1                	faddp  st(1),st
  46732a:	d9 c3                	fld    st(3)
  46732c:	d8 4c 24 3c          	fmul   DWORD PTR [esp+0x3c]
  467330:	de c1                	faddp  st(1),st
  467332:	d8 44 24 6c          	fadd   DWORD PTR [esp+0x6c]
  467336:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  46733a:	d9 44 24 64          	fld    DWORD PTR [esp+0x64]
  46733e:	d8 c9                	fmul   st,st(1)
  467340:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  467344:	d8 cb                	fmul   st,st(3)
  467346:	de c1                	faddp  st(1),st
  467348:	d9 44 24 44          	fld    DWORD PTR [esp+0x44]
  46734c:	d8 cc                	fmul   st,st(4)
  46734e:	de c1                	faddp  st(1),st
  467350:	d8 44 24 74          	fadd   DWORD PTR [esp+0x74]
  467354:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  467358:	dd d8                	fstp   st(0)
  46735a:	dd d8                	fstp   st(0)
  46735c:	dd d8                	fstp   st(0)
  46735e:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  467362:	d8 25 24 8d 57 00    	fsub   DWORD PTR ds:0x578d24
  467368:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  46736c:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  467370:	d8 25 28 8d 57 00    	fsub   DWORD PTR ds:0x578d28
  467376:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  46737a:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  46737e:	d8 25 2c 8d 57 00    	fsub   DWORD PTR ds:0x578d2c
  467384:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  467388:	e8 f6 a5 f9 ff       	call   0x401983
  46738d:	d9 05 3c 59 56 00    	fld    DWORD PTR ds:0x56593c
  467393:	de d9                	fcompp
  467395:	83 c4 08             	add    esp,0x8
  467398:	df e0                	fnstsw ax
  46739a:	f6 c4 01             	test   ah,0x1
  46739d:	75 48                	jne    0x4673e7
  46739f:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  4673a3:	d8 64 24 00          	fsub   DWORD PTR [esp+0x0]
  4673a7:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  4673ab:	d8 64 24 08          	fsub   DWORD PTR [esp+0x8]
  4673af:	d9 c9                	fxch   st(1)
  4673b1:	d9 f3                	fpatan
  4673b3:	8b 54 24 00          	mov    edx,DWORD PTR [esp+0x0]
  4673b7:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
  4673bb:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
  4673bf:	89 15 24 8d 57 00    	mov    DWORD PTR ds:0x578d24,edx
  4673c5:	a3 28 8d 57 00       	mov    ds:0x578d28,eax
  4673ca:	89 0d 2c 8d 57 00    	mov    DWORD PTR ds:0x578d2c,ecx
  4673d0:	dc 0d 30 76 4c 00    	fmul   QWORD PTR ds:0x4c7630
  4673d6:	dc 0d 40 76 4c 00    	fmul   QWORD PTR ds:0x4c7640
  4673dc:	e8 5f bc 04 00       	call   0x4b3040
  4673e1:	66 a3 1e 8d 57 00    	mov    ds:0x578d1e,ax
  4673e7:	83 c4 74             	add    esp,0x74
  4673ea:	c3                   	ret
  4673eb:	90                   	nop
  4673ec:	90                   	nop
  4673ed:	90                   	nop
  4673ee:	90                   	nop
  4673ef:	90                   	nop
  4673f0:	cc                   	int3
  4673f1:	cc                   	int3
  4673f2:	cc                   	int3
  4673f3:	cc                   	int3
  4673f4:	cc                   	int3
  4673f5:	cc                   	int3
  4673f6:	cc                   	int3
  4673f7:	cc                   	int3
  4673f8:	cc                   	int3
  4673f9:	cc                   	int3
  4673fa:	cc                   	int3
  4673fb:	cc                   	int3
  4673fc:	cc                   	int3
  4673fd:	cc                   	int3
  4673fe:	cc                   	int3
  4673ff:	cc                   	int3
  467400:	cc                   	int3
  467401:	cc                   	int3
  467402:	cc                   	int3
  467403:	cc                   	int3
  467404:	cc                   	int3
  467405:	cc                   	int3
  467406:	cc                   	int3
  467407:	cc                   	int3
  467408:	cc                   	int3
  467409:	cc                   	int3
  46740a:	cc                   	int3
  46740b:	cc                   	int3
  46740c:	cc                   	int3
  46740d:	cc                   	int3
  46740e:	cc                   	int3
  46740f:	cc                   	int3
  467410:	cc                   	int3
  467411:	cc                   	int3
  467412:	cc                   	int3
  467413:	cc                   	int3
  467414:	cc                   	int3
  467415:	cc                   	int3
  467416:	cc                   	int3
  467417:	cc                   	int3
  467418:	cc                   	int3
  467419:	cc                   	int3
  46741a:	cc                   	int3
  46741b:	cc                   	int3
  46741c:	cc                   	int3
  46741d:	cc                   	int3
  46741e:	cc                   	int3
  46741f:	cc                   	int3
  467420:	cc                   	int3
  467421:	cc                   	int3
  467422:	cc                   	int3
  467423:	cc                   	int3
  467424:	cc                   	int3
  467425:	cc                   	int3
  467426:	cc                   	int3
  467427:	cc                   	int3
  467428:	cc                   	int3
  467429:	cc                   	int3
  46742a:	cc                   	int3
  46742b:	cc                   	int3
  46742c:	cc                   	int3
  46742d:	cc                   	int3
  46742e:	cc                   	int3
  46742f:	cc                   	int3
  467430:	cc                   	int3
  467431:	cc                   	int3
  467432:	cc                   	int3
  467433:	cc                   	int3
  467434:	cc                   	int3
  467435:	cc                   	int3
  467436:	cc                   	int3
  467437:	cc                   	int3
  467438:	cc                   	int3
  467439:	cc                   	int3
  46743a:	cc                   	int3
  46743b:	cc                   	int3
  46743c:	cc                   	int3
  46743d:	cc                   	int3
  46743e:	cc                   	int3
  46743f:	cc                   	int3
  467440:	cc                   	int3
  467441:	cc                   	int3
  467442:	cc                   	int3
  467443:	cc                   	int3
  467444:	cc                   	int3
  467445:	cc                   	int3
  467446:	cc                   	int3
  467447:	cc                   	int3
  467448:	cc                   	int3
  467449:	cc                   	int3
  46744a:	cc                   	int3
  46744b:	cc                   	int3
  46744c:	cc                   	int3
  46744d:	cc                   	int3
  46744e:	cc                   	int3
  46744f:	cc                   	int3
  467450:	cc                   	int3
  467451:	cc                   	int3
  467452:	cc                   	int3
  467453:	cc                   	int3
  467454:	cc                   	int3
  467455:	cc                   	int3
  467456:	cc                   	int3
  467457:	cc                   	int3
  467458:	cc                   	int3
  467459:	cc                   	int3
  46745a:	cc                   	int3
  46745b:	cc                   	int3
  46745c:	cc                   	int3
  46745d:	cc                   	int3
  46745e:	cc                   	int3
  46745f:	cc                   	int3
  467460:	cc                   	int3
  467461:	cc                   	int3
  467462:	cc                   	int3
  467463:	cc                   	int3
  467464:	cc                   	int3
  467465:	cc                   	int3
  467466:	cc                   	int3
  467467:	cc                   	int3
  467468:	cc                   	int3
  467469:	cc                   	int3
  46746a:	cc                   	int3
  46746b:	cc                   	int3
  46746c:	cc                   	int3
  46746d:	cc                   	int3
  46746e:	cc                   	int3
  46746f:	cc                   	int3
  467470:	cc                   	int3
  467471:	cc                   	int3
  467472:	cc                   	int3
  467473:	cc                   	int3
  467474:	cc                   	int3
  467475:	cc                   	int3
  467476:	cc                   	int3
  467477:	cc                   	int3
  467478:	cc                   	int3
  467479:	cc                   	int3
  46747a:	cc                   	int3
  46747b:	cc                   	int3
  46747c:	cc                   	int3
  46747d:	cc                   	int3
  46747e:	cc                   	int3
  46747f:	cc                   	int3
