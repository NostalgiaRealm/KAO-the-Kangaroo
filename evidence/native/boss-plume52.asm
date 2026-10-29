
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004910d0 <.text+0x900d0>:
  4910d0:	55                   	push   ebp
  4910d1:	56                   	push   esi
  4910d2:	8b 74 24 0c          	mov    esi,DWORD PTR [esp+0xc]
  4910d6:	57                   	push   edi
  4910d7:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
  4910db:	33 ed                	xor    ebp,ebp
  4910dd:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  4910e0:	8b 07                	mov    eax,DWORD PTR [edi]
  4910e2:	89 06                	mov    DWORD PTR [esi],eax
  4910e4:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  4910e7:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  4910ea:	8b 57 08             	mov    edx,DWORD PTR [edi+0x8]
  4910ed:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  4910f0:	e8 d1 06 f7 ff       	call   0x4017c6
  4910f5:	dc 0d f0 71 4c 00    	fmul   QWORD PTR ds:0x4c71f0
  4910fb:	dc 2d b0 74 4c 00    	fsubr  QWORD PTR ds:0x4c74b0
  491101:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  491104:	e8 bd 06 f7 ff       	call   0x4017c6
  491109:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  49110f:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  491115:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  491118:	e8 a9 06 f7 ff       	call   0x4017c6
  49111d:	dc 0d f0 71 4c 00    	fmul   QWORD PTR ds:0x4c71f0
  491123:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  491126:	c7 46 1c 00 00 00 3f 	mov    DWORD PTR [esi+0x1c],0x3f000000
  49112d:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  491130:	dc 2d b0 74 4c 00    	fsubr  QWORD PTR ds:0x4c74b0
  491136:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  491139:	e8 88 06 f7 ff       	call   0x4017c6
  49113e:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  491144:	d8 05 84 76 4c 00    	fadd   DWORD PTR ds:0x4c7684
  49114a:	e8 f1 1e 02 00       	call   0x4b3040
  49114f:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  491152:	e8 6f 06 f7 ff       	call   0x4017c6
  491157:	dc 0d 78 76 4c 00    	fmul   QWORD PTR ds:0x4c7678
  49115d:	83 7e 54 ff          	cmp    DWORD PTR [esi+0x54],0xffffffff
  491161:	d8 05 20 71 4c 00    	fadd   DWORD PTR ds:0x4c7120
  491167:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  49116a:	75 6f                	jne    0x4911db
  49116c:	e8 55 06 f7 ff       	call   0x4017c6
  491171:	dc 0d 30 70 4c 00    	fmul   QWORD PTR ds:0x4c7030
  491177:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  49117e:	d8 1d 78 7d 4c 00    	fcomp  DWORD PTR ds:0x4c7d78
  491184:	df e0                	fnstsw ax
  491186:	f6 c4 01             	test   ah,0x1
  491189:	74 2a                	je     0x4911b5
  49118b:	a1 00 cc 58 00       	mov    eax,ds:0x58cc00
  491190:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  491193:	50                   	push   eax
  491194:	51                   	push   ecx
  491195:	e8 e3 17 f7 ff       	call   0x40297d
  49119a:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  49119d:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  4911a0:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  4911a3:	83 c4 08             	add    esp,0x8
  4911a6:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  4911aa:	c7 46 44 90 90 90 00 	mov    DWORD PTR [esi+0x44],0x909090
  4911b1:	5f                   	pop    edi
  4911b2:	5e                   	pop    esi
  4911b3:	5d                   	pop    ebp
  4911b4:	c3                   	ret
  4911b5:	a1 6c c8 4d 00       	mov    eax,ds:0x4dc86c
  4911ba:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  4911bd:	50                   	push   eax
  4911be:	51                   	push   ecx
  4911bf:	e8 b9 17 f7 ff       	call   0x40297d
  4911c4:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  4911c7:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  4911ca:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  4911cd:	83 c4 08             	add    esp,0x8
  4911d0:	c6 42 3e 02          	mov    BYTE PTR [edx+0x3e],0x2
  4911d4:	c7 46 44 10 10 10 00 	mov    DWORD PTR [esi+0x44],0x101010
  4911db:	5f                   	pop    edi
  4911dc:	5e                   	pop    esi
  4911dd:	5d                   	pop    ebp
  4911de:	c3                   	ret
  4911df:	90                   	nop
  4911e0:	cc                   	int3
  4911e1:	cc                   	int3
  4911e2:	cc                   	int3
  4911e3:	cc                   	int3
  4911e4:	cc                   	int3
  4911e5:	cc                   	int3
  4911e6:	cc                   	int3
  4911e7:	cc                   	int3
  4911e8:	cc                   	int3
  4911e9:	cc                   	int3
  4911ea:	cc                   	int3
  4911eb:	cc                   	int3
  4911ec:	cc                   	int3
  4911ed:	cc                   	int3
  4911ee:	cc                   	int3
  4911ef:	cc                   	int3
  4911f0:	cc                   	int3
  4911f1:	cc                   	int3
  4911f2:	cc                   	int3
  4911f3:	cc                   	int3
  4911f4:	cc                   	int3
  4911f5:	cc                   	int3
  4911f6:	cc                   	int3
  4911f7:	cc                   	int3
  4911f8:	cc                   	int3
  4911f9:	cc                   	int3
  4911fa:	cc                   	int3
  4911fb:	cc                   	int3
  4911fc:	cc                   	int3
  4911fd:	cc                   	int3
  4911fe:	cc                   	int3
  4911ff:	cc                   	int3
  491200:	cc                   	int3
  491201:	cc                   	int3
  491202:	cc                   	int3
  491203:	cc                   	int3
  491204:	cc                   	int3
  491205:	cc                   	int3
  491206:	cc                   	int3
  491207:	cc                   	int3
  491208:	cc                   	int3
  491209:	cc                   	int3
  49120a:	cc                   	int3
  49120b:	cc                   	int3
  49120c:	cc                   	int3
  49120d:	cc                   	int3
  49120e:	cc                   	int3
  49120f:	cc                   	int3
  491210:	cc                   	int3
  491211:	cc                   	int3
  491212:	cc                   	int3
  491213:	cc                   	int3
  491214:	cc                   	int3
  491215:	cc                   	int3
  491216:	cc                   	int3
  491217:	cc                   	int3
  491218:	cc                   	int3
  491219:	cc                   	int3
  49121a:	cc                   	int3
  49121b:	cc                   	int3
  49121c:	cc                   	int3
  49121d:	cc                   	int3
  49121e:	cc                   	int3
  49121f:	cc                   	int3
  491220:	cc                   	int3
  491221:	cc                   	int3
  491222:	cc                   	int3
  491223:	cc                   	int3
  491224:	cc                   	int3
  491225:	cc                   	int3
  491226:	cc                   	int3
  491227:	cc                   	int3
  491228:	cc                   	int3
  491229:	cc                   	int3
  49122a:	cc                   	int3
  49122b:	cc                   	int3
  49122c:	cc                   	int3
  49122d:	cc                   	int3
  49122e:	cc                   	int3
  49122f:	cc                   	int3
  491230:	83 ec 14             	sub    esp,0x14
  491233:	56                   	push   esi
  491234:	8b 74 24 1c          	mov    esi,DWORD PTR [esp+0x1c]
  491238:	57                   	push   edi
  491239:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  49123f:	8b 06                	mov    eax,DWORD PTR [esi]
  491241:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  491244:	42                   	inc    edx
  491245:	3b c1                	cmp    eax,ecx
  491247:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  49124d:	7d 35                	jge    0x491284
  49124f:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  491255:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  49125b:	3b ca                	cmp    ecx,edx
  49125d:	7c 25                	jl     0x491284
  49125f:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  491262:	8d 04 40             	lea    eax,[eax+eax*2]
  491265:	c1 e0 05             	shl    eax,0x5
  491268:	8d 56 1c             	lea    edx,[esi+0x1c]
  49126b:	03 c7                	add    eax,edi
  49126d:	52                   	push   edx
  49126e:	50                   	push   eax
  49126f:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  491272:	8b 06                	mov    eax,DWORD PTR [esi]
  491274:	83 c4 08             	add    esp,0x8
  491277:	40                   	inc    eax
  491278:	c7 86 94 00 00 00 00 	mov    DWORD PTR [esi+0x94],0x0
  49127f:	00 00 00 
  491282:	89 06                	mov    DWORD PTR [esi],eax
  491284:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  49128a:	8b 06                	mov    eax,DWORD PTR [esi]
  49128c:	33 ff                	xor    edi,edi
  49128e:	41                   	inc    ecx
  49128f:	3b c7                	cmp    eax,edi
  491291:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  491297:	89 7c 24 20          	mov    DWORD PTR [esp+0x20],edi
  49129b:	89 7c 24 0c          	mov    DWORD PTR [esp+0xc],edi
  49129f:	0f 86 58 01 00 00    	jbe    0x4913fd
  4912a5:	53                   	push   ebx
  4912a6:	55                   	push   ebp
  4912a7:	8b 5e 14             	mov    ebx,DWORD PTR [esi+0x14]
  4912aa:	8b c7                	mov    eax,edi
  4912ac:	03 c3                	add    eax,ebx
  4912ae:	d9 00                	fld    DWORD PTR [eax]
  4912b0:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  4912b3:	d9 18                	fstp   DWORD PTR [eax]
  4912b5:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4912b8:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  4912bb:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  4912be:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4912c1:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  4912c4:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  4912c7:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4912ca:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  4912cd:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  4912d0:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4912d3:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  4912d6:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  4912d9:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4912dc:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  4912df:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  4912e2:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  4912e5:	42                   	inc    edx
  4912e6:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  4912e9:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  4912ec:	8b 54 0f 48          	mov    edx,DWORD PTR [edi+ecx*1+0x48]
  4912f0:	8d 04 0f             	lea    eax,[edi+ecx*1]
  4912f3:	8b 4c 0f 4c          	mov    ecx,DWORD PTR [edi+ecx*1+0x4c]
  4912f7:	3b d1                	cmp    edx,ecx
  4912f9:	7e 15                	jle    0x491310
  4912fb:	8b 8e dc 00 00 00    	mov    ecx,DWORD PTR [esi+0xdc]
  491301:	85 c9                	test   ecx,ecx
  491303:	75 0b                	jne    0x491310
  491305:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  491308:	51                   	push   ecx
  491309:	50                   	push   eax
  49130a:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  49130d:	83 c4 08             	add    esp,0x8
  491310:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  491313:	8d 0c 17             	lea    ecx,[edi+edx*1]
  491316:	8b c1                	mov    eax,ecx
  491318:	8b 18                	mov    ebx,DWORD PTR [eax]
  49131a:	8b 68 04             	mov    ebp,DWORD PTR [eax+0x4]
  49131d:	8b 50 08             	mov    edx,DWORD PTR [eax+0x8]
  491320:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  491324:	8b 51 48             	mov    edx,DWORD PTR [ecx+0x48]
  491327:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  49132b:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  49132f:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  491332:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  491338:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  49133e:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  491344:	df e0                	fnstsw ax
  491346:	f6 c4 01             	test   ah,0x1
  491349:	74 11                	je     0x49135c
  49134b:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  49134f:	dd d8                	fstp   st(0)
  491351:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  491357:	40                   	inc    eax
  491358:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  49135c:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  491360:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  491363:	c1 e2 06             	shl    edx,0x6
  491366:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  49136c:	d8 41 3c             	fadd   DWORD PTR [ecx+0x3c]
  49136f:	8d 48 0c             	lea    ecx,[eax+0xc]
  491372:	66 89 50 3c          	mov    WORD PTR [eax+0x3c],dx
  491376:	89 19                	mov    DWORD PTR [ecx],ebx
  491378:	8b 5c 24 20          	mov    ebx,DWORD PTR [esp+0x20]
  49137c:	89 69 04             	mov    DWORD PTR [ecx+0x4],ebp
  49137f:	33 ed                	xor    ebp,ebp
  491381:	81 fa 00 00 ff ff    	cmp    edx,0xffff0000
  491387:	66 89 68 38          	mov    WORD PTR [eax+0x38],bp
  49138b:	0f 94 c2             	sete   dl
  49138e:	89 59 08             	mov    DWORD PTR [ecx+0x8],ebx
  491391:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  491394:	80 e2 01             	and    dl,0x1
  491397:	80 e1 ef             	and    cl,0xef
  49139a:	c0 e2 04             	shl    dl,0x4
  49139d:	0a d1                	or     dl,cl
  49139f:	66 89 68 3a          	mov    WORD PTR [eax+0x3a],bp
  4913a3:	80 ca 0c             	or     dl,0xc
  4913a6:	88 50 3f             	mov    BYTE PTR [eax+0x3f],dl
  4913a9:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  4913ac:	8b 44 17 54          	mov    eax,DWORD PTR [edi+edx*1+0x54]
  4913b0:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  4913b3:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  4913b6:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4913b9:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  4913bd:	89 28                	mov    DWORD PTR [eax],ebp
  4913bf:	89 68 04             	mov    DWORD PTR [eax+0x4],ebp
  4913c2:	89 68 08             	mov    DWORD PTR [eax+0x8],ebp
  4913c5:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  4913c8:	8b 6c 0f 44          	mov    ebp,DWORD PTR [edi+ecx*1+0x44]
  4913cc:	8d 1c 0f             	lea    ebx,[edi+ecx*1]
  4913cf:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  4913d5:	e8 66 1c 02 00       	call   0x4b3040
  4913da:	8b 53 54             	mov    edx,DWORD PTR [ebx+0x54]
  4913dd:	83 c7 60             	add    edi,0x60
  4913e0:	c1 e0 18             	shl    eax,0x18
  4913e3:	0b e8                	or     ebp,eax
  4913e5:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  4913e9:	89 6a 34             	mov    DWORD PTR [edx+0x34],ebp
  4913ec:	8b 0e                	mov    ecx,DWORD PTR [esi]
  4913ee:	40                   	inc    eax
  4913ef:	3b c1                	cmp    eax,ecx
  4913f1:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  4913f5:	0f 82 ac fe ff ff    	jb     0x4912a7
  4913fb:	5d                   	pop    ebp
  4913fc:	5b                   	pop    ebx
  4913fd:	8b 86 dc 00 00 00    	mov    eax,DWORD PTR [esi+0xdc]
  491403:	85 c0                	test   eax,eax
  491405:	74 1f                	je     0x491426
  491407:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  49140b:	8b 0e                	mov    ecx,DWORD PTR [esi]
  49140d:	3b c1                	cmp    eax,ecx
  49140f:	75 15                	jne    0x491426
  491411:	6a 01                	push   0x1
  491413:	56                   	push   esi
  491414:	c7 86 d8 00 00 00 00 	mov    DWORD PTR [esi+0xd8],0x0
  49141b:	00 00 00 
  49141e:	e8 ec 00 f7 ff       	call   0x40150f
  491423:	83 c4 08             	add    esp,0x8
  491426:	5f                   	pop    edi
  491427:	5e                   	pop    esi
  491428:	83 c4 14             	add    esp,0x14
  49142b:	c3                   	ret
  49142c:	90                   	nop
  49142d:	90                   	nop
  49142e:	90                   	nop
  49142f:	90                   	nop
  491430:	cc                   	int3
  491431:	cc                   	int3
  491432:	cc                   	int3
  491433:	cc                   	int3
  491434:	cc                   	int3
  491435:	cc                   	int3
  491436:	cc                   	int3
  491437:	cc                   	int3
  491438:	cc                   	int3
  491439:	cc                   	int3
  49143a:	cc                   	int3
  49143b:	cc                   	int3
  49143c:	cc                   	int3
  49143d:	cc                   	int3
  49143e:	cc                   	int3
  49143f:	cc                   	int3
  491440:	cc                   	int3
  491441:	cc                   	int3
  491442:	cc                   	int3
  491443:	cc                   	int3
  491444:	cc                   	int3
  491445:	cc                   	int3
  491446:	cc                   	int3
  491447:	cc                   	int3
  491448:	cc                   	int3
  491449:	cc                   	int3
  49144a:	cc                   	int3
  49144b:	cc                   	int3
  49144c:	cc                   	int3
  49144d:	cc                   	int3
  49144e:	cc                   	int3
  49144f:	cc                   	int3
  491450:	cc                   	int3
  491451:	cc                   	int3
  491452:	cc                   	int3
  491453:	cc                   	int3
  491454:	cc                   	int3
  491455:	cc                   	int3
  491456:	cc                   	int3
  491457:	cc                   	int3
  491458:	cc                   	int3
  491459:	cc                   	int3
  49145a:	cc                   	int3
  49145b:	cc                   	int3
  49145c:	cc                   	int3
  49145d:	cc                   	int3
  49145e:	cc                   	int3
  49145f:	cc                   	int3
  491460:	cc                   	int3
  491461:	cc                   	int3
  491462:	cc                   	int3
  491463:	cc                   	int3
  491464:	cc                   	int3
  491465:	cc                   	int3
  491466:	cc                   	int3
  491467:	cc                   	int3
  491468:	cc                   	int3
  491469:	cc                   	int3
  49146a:	cc                   	int3
  49146b:	cc                   	int3
  49146c:	cc                   	int3
  49146d:	cc                   	int3
  49146e:	cc                   	int3
  49146f:	cc                   	int3
  491470:	cc                   	int3
  491471:	cc                   	int3
  491472:	cc                   	int3
  491473:	cc                   	int3
  491474:	cc                   	int3
  491475:	cc                   	int3
  491476:	cc                   	int3
  491477:	cc                   	int3
  491478:	cc                   	int3
  491479:	cc                   	int3
  49147a:	cc                   	int3
  49147b:	cc                   	int3
  49147c:	cc                   	int3
  49147d:	cc                   	int3
  49147e:	cc                   	int3
  49147f:	cc                   	int3
  491480:	cc                   	int3
  491481:	cc                   	int3
  491482:	cc                   	int3
  491483:	cc                   	int3
  491484:	cc                   	int3
  491485:	cc                   	int3
  491486:	cc                   	int3
  491487:	cc                   	int3
  491488:	cc                   	int3
  491489:	cc                   	int3
  49148a:	cc                   	int3
  49148b:	cc                   	int3
  49148c:	cc                   	int3
  49148d:	cc                   	int3
  49148e:	cc                   	int3
  49148f:	cc                   	int3
  491490:	cc                   	int3
  491491:	cc                   	int3
  491492:	cc                   	int3
  491493:	cc                   	int3
  491494:	cc                   	int3
  491495:	cc                   	int3
  491496:	cc                   	int3
  491497:	cc                   	int3
  491498:	cc                   	int3
  491499:	cc                   	int3
  49149a:	cc                   	int3
  49149b:	cc                   	int3
  49149c:	cc                   	int3
  49149d:	cc                   	int3
  49149e:	cc                   	int3
  49149f:	cc                   	int3
  4914a0:	cc                   	int3
  4914a1:	cc                   	int3
  4914a2:	cc                   	int3
  4914a3:	cc                   	int3
  4914a4:	cc                   	int3
  4914a5:	cc                   	int3
  4914a6:	cc                   	int3
  4914a7:	cc                   	int3
  4914a8:	cc                   	int3
  4914a9:	cc                   	int3
  4914aa:	cc                   	int3
  4914ab:	cc                   	int3
  4914ac:	cc                   	int3
  4914ad:	cc                   	int3
  4914ae:	cc                   	int3
  4914af:	cc                   	int3
