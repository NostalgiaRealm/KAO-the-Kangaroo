
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047b1c0 <.text+0x7a1c0>:
  47b1c0:	83 ec 2c             	sub    esp,0x2c
  47b1c3:	55                   	push   ebp
  47b1c4:	56                   	push   esi
  47b1c5:	8b 74 24 38          	mov    esi,DWORD PTR [esp+0x38]
  47b1c9:	57                   	push   edi
  47b1ca:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  47b1d0:	8b 8e 84 00 00 00    	mov    ecx,DWORD PTR [esi+0x84]
  47b1d6:	42                   	inc    edx
  47b1d7:	8b c2                	mov    eax,edx
  47b1d9:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  47b1df:	3b c1                	cmp    eax,ecx
  47b1e1:	7c 12                	jl     0x47b1f5
  47b1e3:	6a 01                	push   0x1
  47b1e5:	56                   	push   esi
  47b1e6:	e8 24 63 f8 ff       	call   0x40150f
  47b1eb:	83 c4 08             	add    esp,0x8
  47b1ee:	5f                   	pop    edi
  47b1ef:	5e                   	pop    esi
  47b1f0:	5d                   	pop    ebp
  47b1f1:	83 c4 2c             	add    esp,0x2c
  47b1f4:	c3                   	ret
  47b1f5:	8b 06                	mov    eax,DWORD PTR [esi]
  47b1f7:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  47b1fa:	33 ed                	xor    ebp,ebp
  47b1fc:	3b c1                	cmp    eax,ecx
  47b1fe:	7d 33                	jge    0x47b233
  47b200:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47b206:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  47b20c:	3b ca                	cmp    ecx,edx
  47b20e:	7e 23                	jle    0x47b233
  47b210:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  47b213:	8d 04 40             	lea    eax,[eax+eax*2]
  47b216:	c1 e0 05             	shl    eax,0x5
  47b219:	8d 56 1c             	lea    edx,[esi+0x1c]
  47b21c:	03 c7                	add    eax,edi
  47b21e:	52                   	push   edx
  47b21f:	50                   	push   eax
  47b220:	e8 b4 6b f8 ff       	call   0x401dd9
  47b225:	8b 06                	mov    eax,DWORD PTR [esi]
  47b227:	83 c4 08             	add    esp,0x8
  47b22a:	40                   	inc    eax
  47b22b:	89 ae 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebp
  47b231:	89 06                	mov    DWORD PTR [esi],eax
  47b233:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47b239:	8b 06                	mov    eax,DWORD PTR [esi]
  47b23b:	41                   	inc    ecx
  47b23c:	33 ff                	xor    edi,edi
  47b23e:	3b c5                	cmp    eax,ebp
  47b240:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  47b246:	89 7c 24 3c          	mov    DWORD PTR [esp+0x3c],edi
  47b24a:	0f 86 f7 01 00 00    	jbe    0x47b447
  47b250:	53                   	push   ebx
  47b251:	eb 04                	jmp    0x47b257
  47b253:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  47b257:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47b25a:	8d 3c 7f             	lea    edi,[edi+edi*2]
  47b25d:	c1 e7 05             	shl    edi,0x5
  47b260:	03 c7                	add    eax,edi
  47b262:	d9 00                	fld    DWORD PTR [eax]
  47b264:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  47b267:	d9 18                	fstp   DWORD PTR [eax]
  47b269:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47b26c:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47b26f:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47b272:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47b275:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47b278:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47b27b:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47b27e:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47b281:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47b284:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47b287:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47b28a:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47b28d:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47b290:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47b293:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47b296:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  47b299:	42                   	inc    edx
  47b29a:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  47b29d:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47b2a0:	8d 1c 39             	lea    ebx,[ecx+edi*1]
  47b2a3:	8b d3                	mov    edx,ebx
  47b2a5:	8b 02                	mov    eax,DWORD PTR [edx]
  47b2a7:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  47b2ab:	8b 43 48             	mov    eax,DWORD PTR [ebx+0x48]
  47b2ae:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  47b2b2:	03 c0                	add    eax,eax
  47b2b4:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  47b2b8:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  47b2bc:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  47b2bf:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
  47b2c3:	dc 0d 38 79 4c 00    	fmul   QWORD PTR ds:0x4c7938
  47b2c9:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  47b2cd:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  47b2d0:	d9 c1                	fld    st(1)
  47b2d2:	d9 ff                	fcos
  47b2d4:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  47b2d8:	d8 c9                	fmul   st,st(1)
  47b2da:	d8 44 24 30          	fadd   DWORD PTR [esp+0x30]
  47b2de:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  47b2e2:	d9 c9                	fxch   st(1)
  47b2e4:	d9 fe                	fsin
  47b2e6:	d8 c9                	fmul   st,st(1)
  47b2e8:	d8 44 24 38          	fadd   DWORD PTR [esp+0x38]
  47b2ec:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  47b2f0:	dd d8                	fstp   st(0)
  47b2f2:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  47b2f6:	da 73 4c             	fidiv  DWORD PTR [ebx+0x4c]
  47b2f9:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47b2ff:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b305:	e8 36 7d 03 00       	call   0x4b3040
  47b30a:	3b c5                	cmp    eax,ebp
  47b30c:	7d 02                	jge    0x47b310
  47b30e:	33 c0                	xor    eax,eax
  47b310:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  47b314:	8b 4b 54             	mov    ecx,DWORD PTR [ebx+0x54]
  47b317:	c1 e0 18             	shl    eax,0x18
  47b31a:	d9 54 24 14          	fst    DWORD PTR [esp+0x14]
  47b31e:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  47b322:	d9 59 1c             	fstp   DWORD PTR [ecx+0x1c]
  47b325:	89 51 20             	mov    DWORD PTR [ecx+0x20],edx
  47b328:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47b32b:	8b 4c 39 54          	mov    ecx,DWORD PTR [ecx+edi*1+0x54]
  47b32f:	89 29                	mov    DWORD PTR [ecx],ebp
  47b331:	89 69 04             	mov    DWORD PTR [ecx+0x4],ebp
  47b334:	89 69 08             	mov    DWORD PTR [ecx+0x8],ebp
  47b337:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47b33a:	8d 0c 3a             	lea    ecx,[edx+edi*1]
  47b33d:	8b 54 3a 44          	mov    edx,DWORD PTR [edx+edi*1+0x44]
  47b341:	81 e2 ff ff ff 00    	and    edx,0xffffff
  47b347:	0b d0                	or     edx,eax
  47b349:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  47b34c:	89 50 34             	mov    DWORD PTR [eax+0x34],edx
  47b34f:	e8 72 64 f8 ff       	call   0x4017c6
  47b354:	dc 0d 28 79 4c 00    	fmul   QWORD PTR ds:0x4c7928
  47b35a:	e8 e1 7c 03 00       	call   0x4b3040
  47b35f:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47b362:	25 ff ff 00 00       	and    eax,0xffff
  47b367:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  47b36c:	8b 4c 39 54          	mov    ecx,DWORD PTR [ecx+edi*1+0x54]
  47b370:	8b 7c 24 30          	mov    edi,DWORD PTR [esp+0x30]
  47b374:	8d 51 0c             	lea    edx,[ecx+0xc]
  47b377:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  47b37b:	0f 94 c0             	sete   al
  47b37e:	89 3a                	mov    DWORD PTR [edx],edi
  47b380:	8b 7c 24 34          	mov    edi,DWORD PTR [esp+0x34]
  47b384:	24 01                	and    al,0x1
  47b386:	66 89 69 38          	mov    WORD PTR [ecx+0x38],bp
  47b38a:	89 7a 04             	mov    DWORD PTR [edx+0x4],edi
  47b38d:	8b 7c 24 38          	mov    edi,DWORD PTR [esp+0x38]
  47b391:	c0 e0 04             	shl    al,0x4
  47b394:	89 7a 08             	mov    DWORD PTR [edx+0x8],edi
  47b397:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  47b39a:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  47b39e:	80 e2 ef             	and    dl,0xef
  47b3a1:	0a c2                	or     al,dl
  47b3a3:	66 89 69 3a          	mov    WORD PTR [ecx+0x3a],bp
  47b3a7:	0c 0c                	or     al,0xc
  47b3a9:	3b fd                	cmp    edi,ebp
  47b3ab:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  47b3ae:	0f 85 83 00 00 00    	jne    0x47b437
  47b3b4:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47b3b7:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  47b3bd:	50                   	push   eax
  47b3be:	51                   	push   ecx
  47b3bf:	e8 6d 5d f8 ff       	call   0x401131
  47b3c4:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47b3c7:	89 6c 24 24          	mov    DWORD PTR [esp+0x24],ebp
  47b3cb:	83 c4 04             	add    esp,0x4
  47b3ce:	89 6c 24 28          	mov    DWORD PTR [esp+0x28],ebp
  47b3d2:	8b 42 44             	mov    eax,DWORD PTR [edx+0x44]
  47b3d5:	89 6c 24 30          	mov    DWORD PTR [esp+0x30],ebp
  47b3d9:	8b c8                	mov    ecx,eax
  47b3db:	8b d0                	mov    edx,eax
  47b3dd:	81 e1 ff 00 00 00    	and    ecx,0xff
  47b3e3:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  47b3e7:	df 6c 24 1c          	fild   QWORD PTR [esp+0x1c]
  47b3eb:	c1 ea 08             	shr    edx,0x8
  47b3ee:	81 e2 ff 00 00 00    	and    edx,0xff
  47b3f4:	d9 1c 24             	fstp   DWORD PTR [esp]
  47b3f7:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  47b3fb:	51                   	push   ecx
  47b3fc:	df 6c 24 28          	fild   QWORD PTR [esp+0x28]
  47b400:	c1 e8 10             	shr    eax,0x10
  47b403:	25 ff 00 00 00       	and    eax,0xff
  47b408:	d9 1c 24             	fstp   DWORD PTR [esp]
  47b40b:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  47b40f:	8b 86 98 00 00 00    	mov    eax,DWORD PTR [esi+0x98]
  47b415:	df 6c 24 30          	fild   QWORD PTR [esp+0x30]
  47b419:	51                   	push   ecx
  47b41a:	d9 1c 24             	fstp   DWORD PTR [esp]
  47b41d:	50                   	push   eax
  47b41e:	e8 9d 5f f8 ff       	call   0x4013c0
  47b423:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  47b429:	68 00 00 00 43       	push   0x43000000
  47b42e:	51                   	push   ecx
  47b42f:	e8 ed 67 f8 ff       	call   0x401c21
  47b434:	83 c4 18             	add    esp,0x18
  47b437:	8b 06                	mov    eax,DWORD PTR [esi]
  47b439:	47                   	inc    edi
  47b43a:	3b f8                	cmp    edi,eax
  47b43c:	89 7c 24 40          	mov    DWORD PTR [esp+0x40],edi
  47b440:	0f 82 0d fe ff ff    	jb     0x47b253
  47b446:	5b                   	pop    ebx
  47b447:	5f                   	pop    edi
  47b448:	5e                   	pop    esi
  47b449:	5d                   	pop    ebp
  47b44a:	83 c4 2c             	add    esp,0x2c
  47b44d:	c3                   	ret
  47b44e:	90                   	nop
  47b44f:	90                   	nop
  47b450:	cc                   	int3
  47b451:	cc                   	int3
  47b452:	cc                   	int3
  47b453:	cc                   	int3
  47b454:	cc                   	int3
  47b455:	cc                   	int3
  47b456:	cc                   	int3
  47b457:	cc                   	int3
  47b458:	cc                   	int3
  47b459:	cc                   	int3
  47b45a:	cc                   	int3
  47b45b:	cc                   	int3
  47b45c:	cc                   	int3
  47b45d:	cc                   	int3
  47b45e:	cc                   	int3
  47b45f:	cc                   	int3
  47b460:	cc                   	int3
  47b461:	cc                   	int3
  47b462:	cc                   	int3
  47b463:	cc                   	int3
  47b464:	cc                   	int3
  47b465:	cc                   	int3
  47b466:	cc                   	int3
  47b467:	cc                   	int3
  47b468:	cc                   	int3
  47b469:	cc                   	int3
  47b46a:	cc                   	int3
  47b46b:	cc                   	int3
  47b46c:	cc                   	int3
  47b46d:	cc                   	int3
  47b46e:	cc                   	int3
  47b46f:	cc                   	int3
  47b470:	cc                   	int3
  47b471:	cc                   	int3
  47b472:	cc                   	int3
  47b473:	cc                   	int3
  47b474:	cc                   	int3
  47b475:	cc                   	int3
  47b476:	cc                   	int3
  47b477:	cc                   	int3
  47b478:	cc                   	int3
  47b479:	cc                   	int3
  47b47a:	cc                   	int3
  47b47b:	cc                   	int3
  47b47c:	cc                   	int3
  47b47d:	cc                   	int3
  47b47e:	cc                   	int3
  47b47f:	cc                   	int3
  47b480:	cc                   	int3
  47b481:	cc                   	int3
  47b482:	cc                   	int3
  47b483:	cc                   	int3
  47b484:	cc                   	int3
  47b485:	cc                   	int3
  47b486:	cc                   	int3
  47b487:	cc                   	int3
  47b488:	cc                   	int3
  47b489:	cc                   	int3
  47b48a:	cc                   	int3
  47b48b:	cc                   	int3
  47b48c:	cc                   	int3
  47b48d:	cc                   	int3
  47b48e:	cc                   	int3
  47b48f:	cc                   	int3
