
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004860b0 <.text+0x850b0>:
  4860b0:	81 ec 18 01 00 00    	sub    esp,0x118
  4860b6:	53                   	push   ebx
  4860b7:	55                   	push   ebp
  4860b8:	8b ac 24 24 01 00 00 	mov    ebp,DWORD PTR [esp+0x124]
  4860bf:	56                   	push   esi
  4860c0:	57                   	push   edi
  4860c1:	8b 95 a0 00 00 00    	mov    edx,DWORD PTR [ebp+0xa0]
  4860c7:	8b 9d 88 00 00 00    	mov    ebx,DWORD PTR [ebp+0x88]
  4860cd:	43                   	inc    ebx
  4860ce:	8d 04 d5 00 00 00 00 	lea    eax,[edx*8+0x0]
  4860d5:	89 9d 88 00 00 00    	mov    DWORD PTR [ebp+0x88],ebx
  4860db:	2b c2                	sub    eax,edx
  4860dd:	33 db                	xor    ebx,ebx
  4860df:	c1 e0 05             	shl    eax,0x5
  4860e2:	39 98 c0 d5 58 00    	cmp    DWORD PTR [eax+0x58d5c0],ebx
  4860e8:	74 11                	je     0x4860fb
  4860ea:	8d b0 c4 d5 58 00    	lea    esi,[eax+0x58d5c4]
  4860f0:	b9 1a 00 00 00       	mov    ecx,0x1a
  4860f5:	8d 7c 24 30          	lea    edi,[esp+0x30]
  4860f9:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  4860fb:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  4860fe:	89 5c 24 6c          	mov    DWORD PTR [esp+0x6c],ebx
  486102:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  486106:	89 5c 24 70          	mov    DWORD PTR [esp+0x70],ebx
  48610a:	c7 44 24 74 90 90 90 	mov    DWORD PTR [esp+0x74],0x909090
  486111:	00 
  486112:	d8 21                	fsub   DWORD PTR [ecx]
  486114:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  486118:	d8 61 04             	fsub   DWORD PTR [ecx+0x4]
  48611b:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  48611f:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  486123:	d8 61 08             	fsub   DWORD PTR [ecx+0x8]
  486126:	d9 54 24 18          	fst    DWORD PTR [esp+0x18]
  48612a:	d8 4c 24 18          	fmul   DWORD PTR [esp+0x18]
  48612e:	d9 c1                	fld    st(1)
  486130:	d8 ca                	fmul   st,st(2)
  486132:	de c1                	faddp  st(1),st
  486134:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  486138:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  48613c:	de c1                	faddp  st(1),st
  48613e:	d9 fa                	fsqrt
  486140:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  486146:	df e0                	fnstsw ax
  486148:	f6 c4 41             	test   ah,0x41
  48614b:	75 20                	jne    0x48616d
  48614d:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  486153:	d9 c9                	fxch   st(1)
  486155:	d8 c9                	fmul   st,st(1)
  486157:	d9 c9                	fxch   st(1)
  486159:	d9 c0                	fld    st(0)
  48615b:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  48615f:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  486163:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  486167:	d8 c9                	fmul   st,st(1)
  486169:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  48616d:	dd d8                	fstp   st(0)
  48616f:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  486175:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  486179:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  48617f:	8b 01                	mov    eax,DWORD PTR [ecx]
  486181:	8d 74 24 30          	lea    esi,[esp+0x30]
  486185:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  486189:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  48618c:	89 44 24 34          	mov    DWORD PTR [esp+0x34],eax
  486190:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  486193:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  486197:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48619b:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  4861a1:	89 4c 24 38          	mov    DWORD PTR [esp+0x38],ecx
  4861a5:	b9 1a 00 00 00       	mov    ecx,0x1a
  4861aa:	8d bc 24 c0 00 00 00 	lea    edi,[esp+0xc0]
  4861b1:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4861b5:	d8 44 24 30          	fadd   DWORD PTR [esp+0x30]
  4861b9:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  4861bd:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  4861c1:	d8 44 24 14          	fadd   DWORD PTR [esp+0x14]
  4861c5:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  4861c9:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  4861cd:	d8 44 24 18          	fadd   DWORD PTR [esp+0x18]
  4861d1:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  4861d5:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  4861d7:	8d 34 d5 00 00 00 00 	lea    esi,[edx*8+0x0]
  4861de:	2b f2                	sub    esi,edx
  4861e0:	c1 e6 05             	shl    esi,0x5
  4861e3:	89 74 24 1c          	mov    DWORD PTR [esp+0x1c],esi
  4861e7:	39 9e c0 d5 58 00    	cmp    DWORD PTR [esi+0x58d5c0],ebx
  4861ed:	75 0e                	jne    0x4861fd
  4861ef:	52                   	push   edx
  4861f0:	68 b4 df 4d 00       	push   0x4ddfb4
  4861f5:	e8 20 b7 f7 ff       	call   0x40191a
  4861fa:	83 c4 08             	add    esp,0x8
  4861fd:	8b 86 10 d6 58 00    	mov    eax,DWORD PTR [esi+0x58d610]
  486203:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  486207:	8d be c4 d5 58 00    	lea    edi,[esi+0x58d5c4]
  48620d:	b9 1a 00 00 00       	mov    ecx,0x1a
  486212:	8d b4 24 c0 00 00 00 	lea    esi,[esp+0xc0]
  486219:	53                   	push   ebx
  48621a:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  48621c:	89 82 10 d6 58 00    	mov    DWORD PTR [edx+0x58d610],eax
  486222:	8b 85 9c 00 00 00    	mov    eax,DWORD PTR [ebp+0x9c]
  486228:	db 85 88 00 00 00    	fild   DWORD PTR [ebp+0x88]
  48622e:	51                   	push   ecx
  48622f:	dc 0d a0 7b 4c 00    	fmul   QWORD PTR ds:0x4c7ba0
  486235:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48623b:	d9 1c 24             	fstp   DWORD PTR [esp]
  48623e:	50                   	push   eax
  48623f:	e8 ae c0 f7 ff       	call   0x4022f2
  486244:	8b 45 00             	mov    eax,DWORD PTR [ebp+0x0]
  486247:	83 c4 0c             	add    esp,0xc
  48624a:	3b c3                	cmp    eax,ebx
  48624c:	89 5c 24 20          	mov    DWORD PTR [esp+0x20],ebx
  486250:	0f 86 6e 03 00 00    	jbe    0x4865c4
  486256:	dd 05 90 7b 4c 00    	fld    QWORD PTR ds:0x4c7b90
  48625c:	d9 fe                	fsin
  48625e:	33 ff                	xor    edi,edi
  486260:	dc 3d 70 70 4c 00    	fdivr  QWORD PTR ds:0x4c7070
  486266:	dd 9c 24 ac 00 00 00 	fstp   QWORD PTR [esp+0xac]
  48626d:	8b 75 14             	mov    esi,DWORD PTR [ebp+0x14]
  486270:	03 f7                	add    esi,edi
  486272:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  486275:	d8 06                	fadd   DWORD PTR [esi]
  486277:	8d 46 0c             	lea    eax,[esi+0xc]
  48627a:	8d 4e 18             	lea    ecx,[esi+0x18]
  48627d:	51                   	push   ecx
  48627e:	50                   	push   eax
  48627f:	50                   	push   eax
  486280:	d9 1e                	fstp   DWORD PTR [esi]
  486282:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  486285:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  486288:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  48628b:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  48628e:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  486291:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  486294:	e8 e3 c2 f7 ff       	call   0x40257c
  486299:	8b 56 48             	mov    edx,DWORD PTR [esi+0x48]
  48629c:	53                   	push   ebx
  48629d:	42                   	inc    edx
  48629e:	68 00 00 fa 44       	push   0x44fa0000
  4862a3:	89 56 48             	mov    DWORD PTR [esi+0x48],edx
  4862a6:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  4862a9:	68 00 00 00 43       	push   0x43000000
  4862ae:	db 44 3a 48          	fild   DWORD PTR [edx+edi*1+0x48]
  4862b2:	8d 04 3a             	lea    eax,[edx+edi*1]
  4862b5:	da 70 4c             	fidiv  DWORD PTR [eax+0x4c]
  4862b8:	d9 54 24 34          	fst    DWORD PTR [esp+0x34]
  4862bc:	dc 0d 80 7b 4c 00    	fmul   QWORD PTR ds:0x4c7b80
  4862c2:	dc 05 90 7b 4c 00    	fadd   QWORD PTR ds:0x4c7b90
  4862c8:	d9 fe                	fsin
  4862ca:	d9 45 2c             	fld    DWORD PTR [ebp+0x2c]
  4862cd:	d8 65 38             	fsub   DWORD PTR [ebp+0x38]
  4862d0:	de c9                	fmulp  st(1),st
  4862d2:	dc 8c 24 c4 00 00 00 	fmul   QWORD PTR [esp+0xc4]
  4862d9:	d8 45 38             	fadd   DWORD PTR [ebp+0x38]
  4862dc:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  4862df:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  4862e2:	8b 8d 9c 00 00 00    	mov    ecx,DWORD PTR [ebp+0x9c]
  4862e8:	03 c7                	add    eax,edi
  4862ea:	50                   	push   eax
  4862eb:	51                   	push   ecx
  4862ec:	e8 9c c0 f7 ff       	call   0x40238d
  4862f1:	8b 54 24 3c          	mov    edx,DWORD PTR [esp+0x3c]
  4862f5:	8b 85 9c 00 00 00    	mov    eax,DWORD PTR [ebp+0x9c]
  4862fb:	53                   	push   ebx
  4862fc:	52                   	push   edx
  4862fd:	50                   	push   eax
  4862fe:	e8 96 b4 f7 ff       	call   0x401799
  486303:	8b 0d 24 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d24
  486309:	8b 15 28 8d 57 00    	mov    edx,DWORD PTR ds:0x578d28
  48630f:	a1 2c 8d 57 00       	mov    eax,ds:0x578d2c
  486314:	89 4c 24 3c          	mov    DWORD PTR [esp+0x3c],ecx
  486318:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  48631b:	89 54 24 40          	mov    DWORD PTR [esp+0x40],edx
  48631f:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  486323:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  486329:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  48632d:	d8 24 39             	fsub   DWORD PTR [ecx+edi*1]
  486330:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  486334:	8d 04 39             	lea    eax,[ecx+edi*1]
  486337:	8b 50 3c             	mov    edx,DWORD PTR [eax+0x3c]
  48633a:	d9 9c 24 cc 00 00 00 	fstp   DWORD PTR [esp+0xcc]
  486341:	89 54 24 58          	mov    DWORD PTR [esp+0x58],edx
  486345:	d8 60 04             	fsub   DWORD PTR [eax+0x4]
  486348:	d9 9c 24 d0 00 00 00 	fstp   DWORD PTR [esp+0xd0]
  48634f:	d9 44 24 44          	fld    DWORD PTR [esp+0x44]
  486353:	d8 60 08             	fsub   DWORD PTR [eax+0x8]
  486356:	8d 84 24 cc 00 00 00 	lea    eax,[esp+0xcc]
  48635d:	50                   	push   eax
  48635e:	d9 9c 24 d8 00 00 00 	fstp   DWORD PTR [esp+0xd8]
  486365:	d9 44 24 5c          	fld    DWORD PTR [esp+0x5c]
  486369:	d8 05 6c 77 4c 00    	fadd   DWORD PTR ds:0x4c776c
  48636f:	d9 c0                	fld    st(0)
  486371:	d8 c9                	fmul   st,st(1)
  486373:	dd 5c 24 54          	fstp   QWORD PTR [esp+0x54]
  486377:	dd d8                	fstp   st(0)
  486379:	e8 58 cc f7 ff       	call   0x402fd6
  48637e:	dc 5c 24 54          	fcomp  QWORD PTR [esp+0x54]
  486382:	83 c4 30             	add    esp,0x30
  486385:	df e0                	fnstsw ax
  486387:	f6 c4 41             	test   ah,0x41
  48638a:	74 29                	je     0x4863b5
  48638c:	39 5d 58             	cmp    DWORD PTR [ebp+0x58],ebx
  48638f:	74 24                	je     0x4863b5
  486391:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  486398:	53                   	push   ebx
  486399:	6a 14                	push   0x14
  48639b:	51                   	push   ecx
  48639c:	e8 92 b0 f7 ff       	call   0x401433
  4863a1:	83 c4 0c             	add    esp,0xc
  4863a4:	85 c0                	test   eax,eax
  4863a6:	74 0d                	je     0x4863b5
  4863a8:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  4863ab:	8b 4c 3a 4c          	mov    ecx,DWORD PTR [edx+edi*1+0x4c]
  4863af:	8d 04 3a             	lea    eax,[edx+edi*1]
  4863b2:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  4863b5:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  4863b8:	8b 44 3a 48          	mov    eax,DWORD PTR [edx+edi*1+0x48]
  4863bc:	8d 0c 3a             	lea    ecx,[edx+edi*1]
  4863bf:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  4863c3:	8b 51 4c             	mov    edx,DWORD PTR [ecx+0x4c]
  4863c6:	3b c2                	cmp    eax,edx
  4863c8:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  4863cc:	0f 8d 09 01 00 00    	jge    0x4864db
  4863d2:	db 44 24 1c          	fild   DWORD PTR [esp+0x1c]
  4863d6:	8b c1                	mov    eax,ecx
  4863d8:	da 74 24 24          	fidiv  DWORD PTR [esp+0x24]
  4863dc:	8b 10                	mov    edx,DWORD PTR [eax]
  4863de:	8b 70 04             	mov    esi,DWORD PTR [eax+0x4]
  4863e1:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  4863e4:	89 84 24 bc 00 00 00 	mov    DWORD PTR [esp+0xbc],eax
  4863eb:	8b 45 5c             	mov    eax,DWORD PTR [ebp+0x5c]
  4863ee:	83 f8 01             	cmp    eax,0x1
  4863f1:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  4863f7:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  4863fd:	75 28                	jne    0x486427
  4863ff:	db 85 88 00 00 00    	fild   DWORD PTR [ebp+0x88]
  486405:	8b 45 54             	mov    eax,DWORD PTR [ebp+0x54]
  486408:	89 9c 24 9c 00 00 00 	mov    DWORD PTR [esp+0x9c],ebx
  48640f:	89 84 24 98 00 00 00 	mov    DWORD PTR [esp+0x98],eax
  486416:	da b4 24 98 00 00 00 	fidiv  DWORD PTR [esp+0x98]
  48641d:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  486423:	d9 c9                	fxch   st(1)
  486425:	de c9                	fmulp  st(1),st
  486427:	d8 15 0c 7b 4c 00    	fcom   DWORD PTR ds:0x4c7b0c
  48642d:	df e0                	fnstsw ax
  48642f:	f6 c4 41             	test   ah,0x41
  486432:	75 0a                	jne    0x48643e
  486434:	dd d8                	fstp   st(0)
  486436:	d9 05 ac 73 4c 00    	fld    DWORD PTR ds:0x4c73ac
  48643c:	eb 1b                	jmp    0x486459
  48643e:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  486444:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48644a:	df e0                	fnstsw ax
  48644c:	f6 c4 01             	test   ah,0x1
  48644f:	74 08                	je     0x486459
  486451:	dd d8                	fstp   st(0)
  486453:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  486459:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  48645c:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  48645f:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  486462:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  486465:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  486468:	8b 44 39 54          	mov    eax,DWORD PTR [ecx+edi*1+0x54]
  48646c:	89 18                	mov    DWORD PTR [eax],ebx
  48646e:	89 58 04             	mov    DWORD PTR [eax+0x4],ebx
  486471:	89 58 08             	mov    DWORD PTR [eax+0x8],ebx
  486474:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  486477:	8b 44 38 54          	mov    eax,DWORD PTR [eax+edi*1+0x54]
  48647b:	8d 48 0c             	lea    ecx,[eax+0xc]
  48647e:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  486482:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  486486:	66 89 58 3c          	mov    WORD PTR [eax+0x3c],bx
  48648a:	89 11                	mov    DWORD PTR [ecx],edx
  48648c:	8b 94 24 bc 00 00 00 	mov    edx,DWORD PTR [esp+0xbc]
  486493:	89 71 04             	mov    DWORD PTR [ecx+0x4],esi
  486496:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  486499:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  48649c:	80 c9 1c             	or     cl,0x1c
  48649f:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  4864a2:	e8 99 cb 02 00       	call   0x4b3040
  4864a7:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  4864aa:	83 c7 60             	add    edi,0x60
  4864ad:	c1 e0 18             	shl    eax,0x18
  4864b0:	8b 54 39 f4          	mov    edx,DWORD PTR [ecx+edi*1-0xc]
  4864b4:	0d ff ff ff 00       	or     eax,0xffffff
  4864b9:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  4864bc:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  4864c0:	8b 4d 00             	mov    ecx,DWORD PTR [ebp+0x0]
  4864c3:	40                   	inc    eax
  4864c4:	3b c1                	cmp    eax,ecx
  4864c6:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  4864ca:	0f 82 9d fd ff ff    	jb     0x48626d
  4864d0:	5f                   	pop    edi
  4864d1:	5e                   	pop    esi
  4864d2:	5d                   	pop    ebp
  4864d3:	5b                   	pop    ebx
  4864d4:	81 c4 18 01 00 00    	add    esp,0x118
  4864da:	c3                   	ret
  4864db:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  4864df:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  4864e2:	53                   	push   ebx
  4864e3:	8d 04 40             	lea    eax,[eax+eax*2]
  4864e6:	c1 e0 05             	shl    eax,0x5
  4864e9:	03 c1                	add    eax,ecx
  4864eb:	8b d0                	mov    edx,eax
  4864ed:	8b 0a                	mov    ecx,DWORD PTR [edx]
  4864ef:	89 4c 24 4c          	mov    DWORD PTR [esp+0x4c],ecx
  4864f3:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  4864f6:	89 4c 24 50          	mov    DWORD PTR [esp+0x50],ecx
  4864fa:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  4864fd:	89 54 24 54          	mov    DWORD PTR [esp+0x54],edx
  486501:	8b 08                	mov    ecx,DWORD PTR [eax]
  486503:	89 4c 24 40          	mov    DWORD PTR [esp+0x40],ecx
  486507:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  48650a:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  48650e:	d8 25 18 71 4c 00    	fsub   DWORD PTR ds:0x4c7118
  486514:	89 54 24 44          	mov    DWORD PTR [esp+0x44],edx
  486518:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48651b:	89 44 24 48          	mov    DWORD PTR [esp+0x48],eax
  48651f:	8d 4c 24 34          	lea    ecx,[esp+0x34]
  486523:	51                   	push   ecx
  486524:	6a 1e                	push   0x1e
  486526:	d9 5c 24 48          	fstp   DWORD PTR [esp+0x48]
  48652a:	d9 44 24 4c          	fld    DWORD PTR [esp+0x4c]
  48652e:	d8 25 18 71 4c 00    	fsub   DWORD PTR ds:0x4c7118
  486534:	89 5c 24 78          	mov    DWORD PTR [esp+0x78],ebx
  486538:	c7 44 24 7c 03 00 00 	mov    DWORD PTR [esp+0x7c],0x3
  48653f:	00 
  486540:	89 5c 24 74          	mov    DWORD PTR [esp+0x74],ebx
  486544:	89 5c 24 70          	mov    DWORD PTR [esp+0x70],ebx
  486548:	89 9c 24 84 00 00 00 	mov    DWORD PTR [esp+0x84],ebx
  48654f:	d9 5c 24 4c          	fstp   DWORD PTR [esp+0x4c]
  486553:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  486557:	d8 25 18 71 4c 00    	fsub   DWORD PTR ds:0x4c7118
  48655d:	d9 5c 24 50          	fstp   DWORD PTR [esp+0x50]
  486561:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  486565:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48656b:	d9 5c 24 54          	fstp   DWORD PTR [esp+0x54]
  48656f:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  486573:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  486579:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  48657d:	d9 44 24 5c          	fld    DWORD PTR [esp+0x5c]
  486581:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  486587:	d9 5c 24 5c          	fstp   DWORD PTR [esp+0x5c]
  48658b:	e8 80 14 ff ff       	call   0x477a10
  486590:	6a 01                	push   0x1
  486592:	55                   	push   ebp
  486593:	e8 77 af f7 ff       	call   0x40150f
  486598:	83 c4 14             	add    esp,0x14
  48659b:	8d 54 24 48          	lea    edx,[esp+0x48]
  48659f:	53                   	push   ebx
  4865a0:	53                   	push   ebx
  4865a1:	68 00 80 bb 44       	push   0x44bb8000
  4865a6:	68 00 00 16 44       	push   0x44160000
  4865ab:	52                   	push   edx
  4865ac:	6a 01                	push   0x1
  4865ae:	68 24 e1 4d 00       	push   0x4de124
  4865b3:	e8 2e c4 f7 ff       	call   0x4029e6
  4865b8:	83 c4 08             	add    esp,0x8
  4865bb:	50                   	push   eax
  4865bc:	e8 1f b1 f7 ff       	call   0x4016e0
  4865c1:	83 c4 18             	add    esp,0x18
  4865c4:	5f                   	pop    edi
  4865c5:	5e                   	pop    esi
  4865c6:	5d                   	pop    ebp
  4865c7:	5b                   	pop    ebx
  4865c8:	81 c4 18 01 00 00    	add    esp,0x118
  4865ce:	c3                   	ret
  4865cf:	90                   	nop
  4865d0:	cc                   	int3
  4865d1:	cc                   	int3
  4865d2:	cc                   	int3
  4865d3:	cc                   	int3
  4865d4:	cc                   	int3
  4865d5:	cc                   	int3
  4865d6:	cc                   	int3
  4865d7:	cc                   	int3
  4865d8:	cc                   	int3
  4865d9:	cc                   	int3
  4865da:	cc                   	int3
  4865db:	cc                   	int3
  4865dc:	cc                   	int3
  4865dd:	cc                   	int3
  4865de:	cc                   	int3
  4865df:	cc                   	int3
  4865e0:	cc                   	int3
  4865e1:	cc                   	int3
  4865e2:	cc                   	int3
  4865e3:	cc                   	int3
  4865e4:	cc                   	int3
  4865e5:	cc                   	int3
  4865e6:	cc                   	int3
  4865e7:	cc                   	int3
  4865e8:	cc                   	int3
  4865e9:	cc                   	int3
  4865ea:	cc                   	int3
  4865eb:	cc                   	int3
  4865ec:	cc                   	int3
  4865ed:	cc                   	int3
  4865ee:	cc                   	int3
  4865ef:	cc                   	int3
  4865f0:	cc                   	int3
  4865f1:	cc                   	int3
  4865f2:	cc                   	int3
  4865f3:	cc                   	int3
  4865f4:	cc                   	int3
  4865f5:	cc                   	int3
  4865f6:	cc                   	int3
  4865f7:	cc                   	int3
  4865f8:	cc                   	int3
  4865f9:	cc                   	int3
  4865fa:	cc                   	int3
  4865fb:	cc                   	int3
  4865fc:	cc                   	int3
  4865fd:	cc                   	int3
  4865fe:	cc                   	int3
  4865ff:	cc                   	int3
  486600:	cc                   	int3
  486601:	cc                   	int3
  486602:	cc                   	int3
  486603:	cc                   	int3
  486604:	cc                   	int3
  486605:	cc                   	int3
  486606:	cc                   	int3
  486607:	cc                   	int3
  486608:	cc                   	int3
  486609:	cc                   	int3
  48660a:	cc                   	int3
  48660b:	cc                   	int3
  48660c:	cc                   	int3
  48660d:	cc                   	int3
  48660e:	cc                   	int3
  48660f:	cc                   	int3
  486610:	cc                   	int3
  486611:	cc                   	int3
  486612:	cc                   	int3
  486613:	cc                   	int3
  486614:	cc                   	int3
  486615:	cc                   	int3
  486616:	cc                   	int3
  486617:	cc                   	int3
  486618:	cc                   	int3
  486619:	cc                   	int3
  48661a:	cc                   	int3
  48661b:	cc                   	int3
  48661c:	cc                   	int3
  48661d:	cc                   	int3
  48661e:	cc                   	int3
  48661f:	cc                   	int3
  486620:	cc                   	int3
  486621:	cc                   	int3
  486622:	cc                   	int3
  486623:	cc                   	int3
  486624:	cc                   	int3
  486625:	cc                   	int3
  486626:	cc                   	int3
  486627:	cc                   	int3
  486628:	cc                   	int3
  486629:	cc                   	int3
  48662a:	cc                   	int3
  48662b:	cc                   	int3
  48662c:	cc                   	int3
  48662d:	cc                   	int3
  48662e:	cc                   	int3
  48662f:	cc                   	int3
  486630:	cc                   	int3
  486631:	cc                   	int3
  486632:	cc                   	int3
  486633:	cc                   	int3
  486634:	cc                   	int3
  486635:	cc                   	int3
  486636:	cc                   	int3
  486637:	cc                   	int3
  486638:	cc                   	int3
  486639:	cc                   	int3
  48663a:	cc                   	int3
  48663b:	cc                   	int3
  48663c:	cc                   	int3
  48663d:	cc                   	int3
  48663e:	cc                   	int3
  48663f:	cc                   	int3
  486640:	cc                   	int3
  486641:	cc                   	int3
  486642:	cc                   	int3
  486643:	cc                   	int3
  486644:	cc                   	int3
  486645:	cc                   	int3
  486646:	cc                   	int3
  486647:	cc                   	int3
  486648:	cc                   	int3
  486649:	cc                   	int3
  48664a:	cc                   	int3
  48664b:	cc                   	int3
  48664c:	cc                   	int3
  48664d:	cc                   	int3
  48664e:	cc                   	int3
  48664f:	cc                   	int3
  486650:	cc                   	int3
  486651:	cc                   	int3
  486652:	cc                   	int3
  486653:	cc                   	int3
  486654:	cc                   	int3
  486655:	cc                   	int3
  486656:	cc                   	int3
  486657:	cc                   	int3
  486658:	cc                   	int3
  486659:	cc                   	int3
  48665a:	cc                   	int3
  48665b:	cc                   	int3
  48665c:	cc                   	int3
  48665d:	cc                   	int3
  48665e:	cc                   	int3
  48665f:	cc                   	int3
  486660:	cc                   	int3
  486661:	cc                   	int3
  486662:	cc                   	int3
  486663:	cc                   	int3
  486664:	cc                   	int3
  486665:	cc                   	int3
  486666:	cc                   	int3
  486667:	cc                   	int3
  486668:	cc                   	int3
  486669:	cc                   	int3
  48666a:	cc                   	int3
  48666b:	cc                   	int3
  48666c:	cc                   	int3
  48666d:	cc                   	int3
  48666e:	cc                   	int3
  48666f:	cc                   	int3
  486670:	cc                   	int3
  486671:	cc                   	int3
  486672:	cc                   	int3
  486673:	cc                   	int3
  486674:	cc                   	int3
  486675:	cc                   	int3
  486676:	cc                   	int3
  486677:	cc                   	int3
  486678:	cc                   	int3
  486679:	cc                   	int3
  48667a:	cc                   	int3
  48667b:	cc                   	int3
  48667c:	cc                   	int3
  48667d:	cc                   	int3
  48667e:	cc                   	int3
  48667f:	cc                   	int3
  486680:	cc                   	int3
  486681:	cc                   	int3
  486682:	cc                   	int3
  486683:	cc                   	int3
  486684:	cc                   	int3
  486685:	cc                   	int3
  486686:	cc                   	int3
  486687:	cc                   	int3
  486688:	cc                   	int3
  486689:	cc                   	int3
  48668a:	cc                   	int3
  48668b:	cc                   	int3
  48668c:	cc                   	int3
  48668d:	cc                   	int3
  48668e:	cc                   	int3
  48668f:	cc                   	int3
  486690:	cc                   	int3
  486691:	cc                   	int3
  486692:	cc                   	int3
  486693:	cc                   	int3
  486694:	cc                   	int3
  486695:	cc                   	int3
  486696:	cc                   	int3
  486697:	cc                   	int3
  486698:	cc                   	int3
  486699:	cc                   	int3
  48669a:	cc                   	int3
  48669b:	cc                   	int3
  48669c:	cc                   	int3
  48669d:	cc                   	int3
  48669e:	cc                   	int3
  48669f:	cc                   	int3
  4866a0:	cc                   	int3
  4866a1:	cc                   	int3
  4866a2:	cc                   	int3
  4866a3:	cc                   	int3
  4866a4:	cc                   	int3
  4866a5:	cc                   	int3
  4866a6:	cc                   	int3
  4866a7:	cc                   	int3
  4866a8:	cc                   	int3
  4866a9:	cc                   	int3
  4866aa:	cc                   	int3
  4866ab:	cc                   	int3
  4866ac:	cc                   	int3
  4866ad:	cc                   	int3
  4866ae:	cc                   	int3
  4866af:	cc                   	int3
  4866b0:	cc                   	int3
  4866b1:	cc                   	int3
  4866b2:	cc                   	int3
  4866b3:	cc                   	int3
  4866b4:	cc                   	int3
  4866b5:	cc                   	int3
  4866b6:	cc                   	int3
  4866b7:	cc                   	int3
  4866b8:	cc                   	int3
  4866b9:	cc                   	int3
  4866ba:	cc                   	int3
  4866bb:	cc                   	int3
  4866bc:	cc                   	int3
  4866bd:	cc                   	int3
  4866be:	cc                   	int3
  4866bf:	cc                   	int3
  4866c0:	cc                   	int3
  4866c1:	cc                   	int3
  4866c2:	cc                   	int3
  4866c3:	cc                   	int3
  4866c4:	cc                   	int3
  4866c5:	cc                   	int3
  4866c6:	cc                   	int3
  4866c7:	cc                   	int3
  4866c8:	cc                   	int3
  4866c9:	cc                   	int3
  4866ca:	cc                   	int3
  4866cb:	cc                   	int3
  4866cc:	cc                   	int3
  4866cd:	cc                   	int3
  4866ce:	cc                   	int3
  4866cf:	cc                   	int3
  4866d0:	cc                   	int3
  4866d1:	cc                   	int3
  4866d2:	cc                   	int3
  4866d3:	cc                   	int3
  4866d4:	cc                   	int3
  4866d5:	cc                   	int3
  4866d6:	cc                   	int3
  4866d7:	cc                   	int3
  4866d8:	cc                   	int3
  4866d9:	cc                   	int3
  4866da:	cc                   	int3
  4866db:	cc                   	int3
  4866dc:	cc                   	int3
  4866dd:	cc                   	int3
  4866de:	cc                   	int3
  4866df:	cc                   	int3
  4866e0:	cc                   	int3
  4866e1:	cc                   	int3
  4866e2:	cc                   	int3
  4866e3:	cc                   	int3
  4866e4:	cc                   	int3
  4866e5:	cc                   	int3
  4866e6:	cc                   	int3
  4866e7:	cc                   	int3
  4866e8:	cc                   	int3
  4866e9:	cc                   	int3
  4866ea:	cc                   	int3
  4866eb:	cc                   	int3
  4866ec:	cc                   	int3
  4866ed:	cc                   	int3
  4866ee:	cc                   	int3
  4866ef:	cc                   	int3
  4866f0:	cc                   	int3
  4866f1:	cc                   	int3
  4866f2:	cc                   	int3
  4866f3:	cc                   	int3
  4866f4:	cc                   	int3
  4866f5:	cc                   	int3
  4866f6:	cc                   	int3
  4866f7:	cc                   	int3
  4866f8:	cc                   	int3
  4866f9:	cc                   	int3
  4866fa:	cc                   	int3
  4866fb:	cc                   	int3
  4866fc:	cc                   	int3
  4866fd:	cc                   	int3
  4866fe:	cc                   	int3
  4866ff:	cc                   	int3
  486700:	cc                   	int3
  486701:	cc                   	int3
  486702:	cc                   	int3
  486703:	cc                   	int3
  486704:	cc                   	int3
  486705:	cc                   	int3
  486706:	cc                   	int3
  486707:	cc                   	int3
  486708:	cc                   	int3
  486709:	cc                   	int3
  48670a:	cc                   	int3
  48670b:	cc                   	int3
  48670c:	cc                   	int3
  48670d:	cc                   	int3
  48670e:	cc                   	int3
  48670f:	cc                   	int3
  486710:	cc                   	int3
  486711:	cc                   	int3
  486712:	cc                   	int3
  486713:	cc                   	int3
  486714:	cc                   	int3
  486715:	cc                   	int3
  486716:	cc                   	int3
  486717:	cc                   	int3
  486718:	cc                   	int3
  486719:	cc                   	int3
  48671a:	cc                   	int3
  48671b:	cc                   	int3
  48671c:	cc                   	int3
  48671d:	cc                   	int3
  48671e:	cc                   	int3
  48671f:	cc                   	int3
