
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048c070 <.text+0x8b070>:
  48c070:	81 ec 78 06 00 00    	sub    esp,0x678
  48c076:	b8 00 00 80 3f       	mov    eax,0x3f800000
  48c07b:	53                   	push   ebx
  48c07c:	55                   	push   ebp
  48c07d:	8b ac 24 88 06 00 00 	mov    ebp,DWORD PTR [esp+0x688]
  48c084:	56                   	push   esi
  48c085:	57                   	push   edi
  48c086:	8d 5d 24             	lea    ebx,[ebp+0x24]
  48c089:	89 03                	mov    DWORD PTR [ebx],eax
  48c08b:	89 43 04             	mov    DWORD PTR [ebx+0x4],eax
  48c08e:	89 43 08             	mov    DWORD PTR [ebx+0x8],eax
  48c091:	d9 43 08             	fld    DWORD PTR [ebx+0x8]
  48c094:	d9 43 04             	fld    DWORD PTR [ebx+0x4]
  48c097:	d9 03                	fld    DWORD PTR [ebx]
  48c099:	d9 c0                	fld    st(0)
  48c09b:	d8 c9                	fmul   st,st(1)
  48c09d:	d9 c2                	fld    st(2)
  48c09f:	d8 cb                	fmul   st,st(3)
  48c0a1:	de c1                	faddp  st(1),st
  48c0a3:	d9 c3                	fld    st(3)
  48c0a5:	d8 cc                	fmul   st,st(4)
  48c0a7:	de c1                	faddp  st(1),st
  48c0a9:	d9 fa                	fsqrt
  48c0ab:	dd db                	fstp   st(3)
  48c0ad:	dd d8                	fstp   st(0)
  48c0af:	dd d8                	fstp   st(0)
  48c0b1:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  48c0b7:	df e0                	fnstsw ax
  48c0b9:	f6 c4 41             	test   ah,0x41
  48c0bc:	75 1c                	jne    0x48c0da
  48c0be:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  48c0c4:	d9 c0                	fld    st(0)
  48c0c6:	d8 0b                	fmul   DWORD PTR [ebx]
  48c0c8:	d9 1b                	fstp   DWORD PTR [ebx]
  48c0ca:	d9 c0                	fld    st(0)
  48c0cc:	d8 4b 04             	fmul   DWORD PTR [ebx+0x4]
  48c0cf:	d9 5b 04             	fstp   DWORD PTR [ebx+0x4]
  48c0d2:	d8 4b 08             	fmul   DWORD PTR [ebx+0x8]
  48c0d5:	d9 5b 08             	fstp   DWORD PTR [ebx+0x8]
  48c0d8:	eb 02                	jmp    0x48c0dc
  48c0da:	dd d8                	fstp   st(0)
  48c0dc:	66 a1 1e 8d 57 00    	mov    ax,ds:0x578d1e
  48c0e2:	50                   	push   eax
  48c0e3:	53                   	push   ebx
  48c0e4:	53                   	push   ebx
  48c0e5:	e8 fe 70 f7 ff       	call   0x4031e8
  48c0ea:	8b b4 24 98 06 00 00 	mov    esi,DWORD PTR [esp+0x698]
  48c0f1:	33 c9                	xor    ecx,ecx
  48c0f3:	8b d6                	mov    edx,esi
  48c0f5:	68 ff 3f 00 00       	push   0x3fff
  48c0fa:	8d 44 24 28          	lea    eax,[esp+0x28]
  48c0fe:	53                   	push   ebx
  48c0ff:	89 0a                	mov    DWORD PTR [edx],ecx
  48c101:	50                   	push   eax
  48c102:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  48c105:	89 4a 08             	mov    DWORD PTR [edx+0x8],ecx
  48c108:	d9 03                	fld    DWORD PTR [ebx]
  48c10a:	d8 0d 74 72 4c 00    	fmul   DWORD PTR ds:0x4c7274
  48c110:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48c114:	d9 43 04             	fld    DWORD PTR [ebx+0x4]
  48c117:	d8 0d 74 72 4c 00    	fmul   DWORD PTR ds:0x4c7274
  48c11d:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  48c121:	d9 43 08             	fld    DWORD PTR [ebx+0x8]
  48c124:	d8 0d 74 72 4c 00    	fmul   DWORD PTR ds:0x4c7274
  48c12a:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  48c12e:	d9 06                	fld    DWORD PTR [esi]
  48c130:	d8 64 24 30          	fsub   DWORD PTR [esp+0x30]
  48c134:	d9 1e                	fstp   DWORD PTR [esi]
  48c136:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  48c139:	d8 64 24 34          	fsub   DWORD PTR [esp+0x34]
  48c13d:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  48c140:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  48c143:	d8 64 24 38          	fsub   DWORD PTR [esp+0x38]
  48c147:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  48c14a:	e8 99 70 f7 ff       	call   0x4031e8
  48c14f:	83 c4 18             	add    esp,0x18
  48c152:	e8 6f 56 f7 ff       	call   0x4017c6
  48c157:	dc 0d f0 71 4c 00    	fmul   QWORD PTR ds:0x4c71f0
  48c15d:	c7 46 04 00 00 c0 40 	mov    DWORD PTR [esi+0x4],0x40c00000
  48c164:	d8 2d f4 74 4c 00    	fsubr  DWORD PTR ds:0x4c74f4
  48c16a:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  48c170:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48c174:	d8 c9                	fmul   st,st(1)
  48c176:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  48c17a:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48c17e:	d8 c9                	fmul   st,st(1)
  48c180:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48c184:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48c188:	d8 c9                	fmul   st,st(1)
  48c18a:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48c18e:	dd d8                	fstp   st(0)
  48c190:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48c194:	d8 06                	fadd   DWORD PTR [esi]
  48c196:	d9 1e                	fstp   DWORD PTR [esi]
  48c198:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48c19c:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  48c19f:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  48c1a2:	e8 1f 56 f7 ff       	call   0x4017c6
  48c1a7:	dc 0d a8 7c 4c 00    	fmul   QWORD PTR ds:0x4c7ca8
  48c1ad:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  48c1b1:	e8 10 56 f7 ff       	call   0x4017c6
  48c1b6:	dc 0d a8 7c 4c 00    	fmul   QWORD PTR ds:0x4c7ca8
  48c1bc:	33 ff                	xor    edi,edi
  48c1be:	89 7e 10             	mov    DWORD PTR [esi+0x10],edi
  48c1c1:	dc 2d b0 77 4c 00    	fsubr  QWORD PTR ds:0x4c77b0
  48c1c7:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48c1cb:	dc 2d b0 77 4c 00    	fsubr  QWORD PTR ds:0x4c77b0
  48c1d1:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  48c1d4:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  48c1d7:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  48c1da:	d8 03                	fadd   DWORD PTR [ebx]
  48c1dc:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  48c1df:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  48c1e2:	d8 43 04             	fadd   DWORD PTR [ebx+0x4]
  48c1e5:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  48c1e8:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  48c1eb:	d8 43 08             	fadd   DWORD PTR [ebx+0x8]
  48c1ee:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  48c1f1:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  48c1f4:	dc 1d 70 74 4c 00    	fcomp  QWORD PTR ds:0x4c7470
  48c1fa:	df e0                	fnstsw ax
  48c1fc:	f6 c4 01             	test   ah,0x1
  48c1ff:	74 07                	je     0x48c208
  48c201:	c7 46 10 cd cc cc 3d 	mov    DWORD PTR [esi+0x10],0x3dcccccd
  48c208:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  48c20b:	d8 0d 84 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a84
  48c211:	8d 56 18             	lea    edx,[esi+0x18]
  48c214:	33 c9                	xor    ecx,ecx
  48c216:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  48c219:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  48c21c:	d8 0d 84 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a84
  48c222:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  48c225:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  48c228:	d8 0d 84 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a84
  48c22e:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  48c231:	89 0a                	mov    DWORD PTR [edx],ecx
  48c233:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  48c236:	89 4a 08             	mov    DWORD PTR [edx+0x8],ecx
  48c239:	89 7e 48             	mov    DWORD PTR [esi+0x48],edi
  48c23c:	e8 85 55 f7 ff       	call   0x4017c6
  48c241:	dc 0d f0 71 4c 00    	fmul   QWORD PTR ds:0x4c71f0
  48c247:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  48c24d:	e8 ee 6d 02 00       	call   0x4b3040
  48c252:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  48c255:	a1 4c ae 55 00       	mov    eax,ds:0x55ae4c
  48c25a:	3b c7                	cmp    eax,edi
  48c25c:	74 09                	je     0x48c267
  48c25e:	c7 46 44 1e aa e6 00 	mov    DWORD PTR [esi+0x44],0xe6aa1e
  48c265:	eb 07                	jmp    0x48c26e
  48c267:	c7 46 44 ff ff ff 00 	mov    DWORD PTR [esi+0x44],0xffffff
  48c26e:	39 3d a0 b2 5a 00    	cmp    DWORD PTR ds:0x5ab2a0,edi
  48c274:	75 09                	jne    0x48c27f
  48c276:	c7 46 3c 00 00 00 41 	mov    DWORD PTR [esi+0x3c],0x41000000
  48c27d:	eb 03                	jmp    0x48c282
  48c27f:	89 7e 3c             	mov    DWORD PTR [esi+0x3c],edi
  48c282:	83 7e 54 ff          	cmp    DWORD PTR [esi+0x54],0xffffffff
  48c286:	75 2a                	jne    0x48c2b2
  48c288:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  48c28f:	a1 68 c8 4d 00       	mov    eax,ds:0x4dc868
  48c294:	8b 4d 4c             	mov    ecx,DWORD PTR [ebp+0x4c]
  48c297:	50                   	push   eax
  48c298:	51                   	push   ecx
  48c299:	e8 df 66 f7 ff       	call   0x40297d
  48c29e:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  48c2a1:	c7 40 34 ff ff ff 80 	mov    DWORD PTR [eax+0x34],0x80ffffff
  48c2a8:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48c2ab:	83 c4 08             	add    esp,0x8
  48c2ae:	c6 42 3e 02          	mov    BYTE PTR [edx+0x3e],0x2
  48c2b2:	83 7e 54 fe          	cmp    DWORD PTR [esi+0x54],0xfffffffe
  48c2b6:	0f 85 1a 01 00 00    	jne    0x48c3d6
  48c2bc:	a1 80 cc 58 00       	mov    eax,ds:0x58cc80
  48c2c1:	8b 4d 4c             	mov    ecx,DWORD PTR [ebp+0x4c]
  48c2c4:	6a 66                	push   0x66
  48c2c6:	6a 64                	push   0x64
  48c2c8:	50                   	push   eax
  48c2c9:	51                   	push   ecx
  48c2ca:	e8 a5 56 f7 ff       	call   0x401974
  48c2cf:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  48c2d2:	c6 40 20 02          	mov    BYTE PTR [eax+0x20],0x2
  48c2d6:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  48c2d9:	83 c4 10             	add    esp,0x10
  48c2dc:	8a 41 21             	mov    al,BYTE PTR [ecx+0x21]
  48c2df:	24 fe                	and    al,0xfe
  48c2e1:	88 41 21             	mov    BYTE PTR [ecx+0x21],al
  48c2e4:	8d 44 24 34          	lea    eax,[esp+0x34]
  48c2e8:	b9 32 00 00 00       	mov    ecx,0x32
  48c2ed:	8b fd                	mov    edi,ebp
  48c2ef:	8d 50 f4             	lea    edx,[eax-0xc]
  48c2f2:	83 c0 10             	add    eax,0x10
  48c2f5:	49                   	dec    ecx
  48c2f6:	8b 1f                	mov    ebx,DWORD PTR [edi]
  48c2f8:	89 1a                	mov    DWORD PTR [edx],ebx
  48c2fa:	8b 5f 04             	mov    ebx,DWORD PTR [edi+0x4]
  48c2fd:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  48c300:	8b 7f 08             	mov    edi,DWORD PTR [edi+0x8]
  48c303:	89 7a 08             	mov    DWORD PTR [edx+0x8],edi
  48c306:	c7 40 f0 00 00 00 00 	mov    DWORD PTR [eax-0x10],0x0
  48c30d:	75 de                	jne    0x48c2ed
  48c30f:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  48c312:	8d 44 24 28          	lea    eax,[esp+0x28]
  48c316:	50                   	push   eax
  48c317:	51                   	push   ecx
  48c318:	e8 7f 51 f7 ff       	call   0x40149c
  48c31d:	83 c4 08             	add    esp,0x8
  48c320:	c7 44 24 10 66 e6 79 	mov    DWORD PTR [esp+0x10],0x4379e666
  48c327:	43 
  48c328:	c7 44 24 14 00 00 00 	mov    DWORD PTR [esp+0x14],0x0
  48c32f:	00 
  48c330:	33 ff                	xor    edi,edi
  48c332:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48c336:	d8 05 9c 7c 4c 00    	fadd   DWORD PTR ds:0x4c7c9c
  48c33c:	e8 ff 6c 02 00       	call   0x4b3040
  48c341:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  48c345:	8a d8                	mov    bl,al
  48c347:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48c34b:	8d 2c 12             	lea    ebp,[edx+edx*1]
  48c34e:	e8 ed 6c 02 00       	call   0x4b3040
  48c353:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]
  48c357:	6a 01                	push   0x1
  48c359:	6a 00                	push   0x0
  48c35b:	53                   	push   ebx
  48c35c:	8d 54 09 02          	lea    edx,[ecx+ecx*1+0x2]
  48c360:	8d 4d 01             	lea    ecx,[ebp+0x1]
  48c363:	51                   	push   ecx
  48c364:	68 ff 00 00 00       	push   0xff
  48c369:	50                   	push   eax
  48c36a:	52                   	push   edx
  48c36b:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48c36e:	68 ff 00 00 00       	push   0xff
  48c373:	53                   	push   ebx
  48c374:	55                   	push   ebp
  48c375:	57                   	push   edi
  48c376:	52                   	push   edx
  48c377:	88 44 24 54          	mov    BYTE PTR [esp+0x54],al
  48c37b:	e8 34 6b f7 ff       	call   0x402eb4
  48c380:	6a 01                	push   0x1
  48c382:	6a 00                	push   0x0
  48c384:	8d 45 01             	lea    eax,[ebp+0x1]
  48c387:	53                   	push   ebx
  48c388:	50                   	push   eax
  48c389:	8b 44 24 64          	mov    eax,DWORD PTR [esp+0x64]
  48c38d:	6a 00                	push   0x0
  48c38f:	83 c5 03             	add    ebp,0x3
  48c392:	50                   	push   eax
  48c393:	55                   	push   ebp
  48c394:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48c397:	68 ff 00 00 00       	push   0xff
  48c39c:	50                   	push   eax
  48c39d:	8b 44 24 68          	mov    eax,DWORD PTR [esp+0x68]
  48c3a1:	8d 4f 01             	lea    ecx,[edi+0x1]
  48c3a4:	8d 44 00 02          	lea    eax,[eax+eax*1+0x2]
  48c3a8:	50                   	push   eax
  48c3a9:	51                   	push   ecx
  48c3aa:	52                   	push   edx
  48c3ab:	e8 04 6b f7 ff       	call   0x402eb4
  48c3b0:	d9 44 24 70          	fld    DWORD PTR [esp+0x70]
  48c3b4:	d8 25 9c 7c 4c 00    	fsub   DWORD PTR ds:0x4c7c9c
  48c3ba:	8b 54 24 74          	mov    edx,DWORD PTR [esp+0x74]
  48c3be:	83 c4 60             	add    esp,0x60
  48c3c1:	83 c7 02             	add    edi,0x2
  48c3c4:	42                   	inc    edx
  48c3c5:	83 ff 64             	cmp    edi,0x64
  48c3c8:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  48c3cc:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  48c3d0:	0f 8c 5c ff ff ff    	jl     0x48c332
  48c3d6:	5f                   	pop    edi
  48c3d7:	5e                   	pop    esi
  48c3d8:	5d                   	pop    ebp
  48c3d9:	5b                   	pop    ebx
  48c3da:	81 c4 78 06 00 00    	add    esp,0x678
  48c3e0:	c3                   	ret
  48c3e1:	90                   	nop
  48c3e2:	90                   	nop
  48c3e3:	90                   	nop
  48c3e4:	90                   	nop
  48c3e5:	90                   	nop
  48c3e6:	90                   	nop
  48c3e7:	90                   	nop
  48c3e8:	90                   	nop
  48c3e9:	90                   	nop
  48c3ea:	90                   	nop
  48c3eb:	90                   	nop
  48c3ec:	90                   	nop
  48c3ed:	90                   	nop
  48c3ee:	90                   	nop
  48c3ef:	90                   	nop
  48c3f0:	cc                   	int3
  48c3f1:	cc                   	int3
  48c3f2:	cc                   	int3
  48c3f3:	cc                   	int3
  48c3f4:	cc                   	int3
  48c3f5:	cc                   	int3
  48c3f6:	cc                   	int3
  48c3f7:	cc                   	int3
  48c3f8:	cc                   	int3
  48c3f9:	cc                   	int3
  48c3fa:	cc                   	int3
  48c3fb:	cc                   	int3
  48c3fc:	cc                   	int3
  48c3fd:	cc                   	int3
  48c3fe:	cc                   	int3
  48c3ff:	cc                   	int3
  48c400:	cc                   	int3
  48c401:	cc                   	int3
  48c402:	cc                   	int3
  48c403:	cc                   	int3
  48c404:	cc                   	int3
  48c405:	cc                   	int3
  48c406:	cc                   	int3
  48c407:	cc                   	int3
  48c408:	cc                   	int3
  48c409:	cc                   	int3
  48c40a:	cc                   	int3
  48c40b:	cc                   	int3
  48c40c:	cc                   	int3
  48c40d:	cc                   	int3
  48c40e:	cc                   	int3
  48c40f:	cc                   	int3
  48c410:	cc                   	int3
  48c411:	cc                   	int3
  48c412:	cc                   	int3
  48c413:	cc                   	int3
  48c414:	cc                   	int3
  48c415:	cc                   	int3
  48c416:	cc                   	int3
  48c417:	cc                   	int3
  48c418:	cc                   	int3
  48c419:	cc                   	int3
  48c41a:	cc                   	int3
  48c41b:	cc                   	int3
  48c41c:	cc                   	int3
  48c41d:	cc                   	int3
  48c41e:	cc                   	int3
  48c41f:	cc                   	int3
  48c420:	cc                   	int3
  48c421:	cc                   	int3
  48c422:	cc                   	int3
  48c423:	cc                   	int3
  48c424:	cc                   	int3
  48c425:	cc                   	int3
  48c426:	cc                   	int3
  48c427:	cc                   	int3
  48c428:	cc                   	int3
  48c429:	cc                   	int3
  48c42a:	cc                   	int3
  48c42b:	cc                   	int3
  48c42c:	cc                   	int3
  48c42d:	cc                   	int3
  48c42e:	cc                   	int3
  48c42f:	cc                   	int3
  48c430:	cc                   	int3
  48c431:	cc                   	int3
  48c432:	cc                   	int3
  48c433:	cc                   	int3
  48c434:	cc                   	int3
  48c435:	cc                   	int3
  48c436:	cc                   	int3
  48c437:	cc                   	int3
  48c438:	cc                   	int3
  48c439:	cc                   	int3
  48c43a:	cc                   	int3
  48c43b:	cc                   	int3
  48c43c:	cc                   	int3
  48c43d:	cc                   	int3
  48c43e:	cc                   	int3
  48c43f:	cc                   	int3
  48c440:	cc                   	int3
  48c441:	cc                   	int3
  48c442:	cc                   	int3
  48c443:	cc                   	int3
  48c444:	cc                   	int3
  48c445:	cc                   	int3
  48c446:	cc                   	int3
  48c447:	cc                   	int3
  48c448:	cc                   	int3
  48c449:	cc                   	int3
  48c44a:	cc                   	int3
  48c44b:	cc                   	int3
  48c44c:	cc                   	int3
  48c44d:	cc                   	int3
  48c44e:	cc                   	int3
  48c44f:	cc                   	int3
  48c450:	cc                   	int3
  48c451:	cc                   	int3
  48c452:	cc                   	int3
  48c453:	cc                   	int3
  48c454:	cc                   	int3
  48c455:	cc                   	int3
  48c456:	cc                   	int3
  48c457:	cc                   	int3
  48c458:	cc                   	int3
  48c459:	cc                   	int3
  48c45a:	cc                   	int3
  48c45b:	cc                   	int3
  48c45c:	cc                   	int3
  48c45d:	cc                   	int3
  48c45e:	cc                   	int3
  48c45f:	cc                   	int3
  48c460:	cc                   	int3
  48c461:	cc                   	int3
  48c462:	cc                   	int3
  48c463:	cc                   	int3
  48c464:	cc                   	int3
  48c465:	cc                   	int3
  48c466:	cc                   	int3
  48c467:	cc                   	int3
  48c468:	cc                   	int3
  48c469:	cc                   	int3
  48c46a:	cc                   	int3
  48c46b:	cc                   	int3
  48c46c:	cc                   	int3
  48c46d:	cc                   	int3
  48c46e:	cc                   	int3
  48c46f:	cc                   	int3
  48c470:	cc                   	int3
  48c471:	cc                   	int3
  48c472:	cc                   	int3
  48c473:	cc                   	int3
  48c474:	cc                   	int3
  48c475:	cc                   	int3
  48c476:	cc                   	int3
  48c477:	cc                   	int3
  48c478:	cc                   	int3
  48c479:	cc                   	int3
  48c47a:	cc                   	int3
  48c47b:	cc                   	int3
  48c47c:	cc                   	int3
  48c47d:	cc                   	int3
  48c47e:	cc                   	int3
  48c47f:	cc                   	int3
  48c480:	cc                   	int3
  48c481:	cc                   	int3
  48c482:	cc                   	int3
  48c483:	cc                   	int3
  48c484:	cc                   	int3
  48c485:	cc                   	int3
  48c486:	cc                   	int3
  48c487:	cc                   	int3
  48c488:	cc                   	int3
  48c489:	cc                   	int3
  48c48a:	cc                   	int3
  48c48b:	cc                   	int3
  48c48c:	cc                   	int3
  48c48d:	cc                   	int3
  48c48e:	cc                   	int3
  48c48f:	cc                   	int3
  48c490:	cc                   	int3
  48c491:	cc                   	int3
  48c492:	cc                   	int3
  48c493:	cc                   	int3
  48c494:	cc                   	int3
  48c495:	cc                   	int3
  48c496:	cc                   	int3
  48c497:	cc                   	int3
  48c498:	cc                   	int3
  48c499:	cc                   	int3
  48c49a:	cc                   	int3
  48c49b:	cc                   	int3
  48c49c:	cc                   	int3
  48c49d:	cc                   	int3
  48c49e:	cc                   	int3
  48c49f:	cc                   	int3
  48c4a0:	cc                   	int3
  48c4a1:	cc                   	int3
  48c4a2:	cc                   	int3
  48c4a3:	cc                   	int3
  48c4a4:	cc                   	int3
  48c4a5:	cc                   	int3
  48c4a6:	cc                   	int3
  48c4a7:	cc                   	int3
  48c4a8:	cc                   	int3
  48c4a9:	cc                   	int3
  48c4aa:	cc                   	int3
  48c4ab:	cc                   	int3
  48c4ac:	cc                   	int3
  48c4ad:	cc                   	int3
  48c4ae:	cc                   	int3
  48c4af:	cc                   	int3
  48c4b0:	cc                   	int3
  48c4b1:	cc                   	int3
  48c4b2:	cc                   	int3
  48c4b3:	cc                   	int3
  48c4b4:	cc                   	int3
  48c4b5:	cc                   	int3
  48c4b6:	cc                   	int3
  48c4b7:	cc                   	int3
  48c4b8:	cc                   	int3
  48c4b9:	cc                   	int3
  48c4ba:	cc                   	int3
  48c4bb:	cc                   	int3
  48c4bc:	cc                   	int3
  48c4bd:	cc                   	int3
  48c4be:	cc                   	int3
  48c4bf:	cc                   	int3
  48c4c0:	cc                   	int3
  48c4c1:	cc                   	int3
  48c4c2:	cc                   	int3
  48c4c3:	cc                   	int3
  48c4c4:	cc                   	int3
  48c4c5:	cc                   	int3
  48c4c6:	cc                   	int3
  48c4c7:	cc                   	int3
  48c4c8:	cc                   	int3
  48c4c9:	cc                   	int3
  48c4ca:	cc                   	int3
  48c4cb:	cc                   	int3
  48c4cc:	cc                   	int3
  48c4cd:	cc                   	int3
  48c4ce:	cc                   	int3
  48c4cf:	cc                   	int3
