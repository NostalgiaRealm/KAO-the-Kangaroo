
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048d3d0 <.text+0x8c3d0>:
  48d3d0:	83 ec 08             	sub    esp,0x8
  48d3d3:	56                   	push   esi
  48d3d4:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
  48d3d8:	8b 46 50             	mov    eax,DWORD PTR [esi+0x50]
  48d3db:	85 c0                	test   eax,eax
  48d3dd:	74 04                	je     0x48d3e3
  48d3df:	48                   	dec    eax
  48d3e0:	89 46 50             	mov    DWORD PTR [esi+0x50],eax
  48d3e3:	8b 46 50             	mov    eax,DWORD PTR [esi+0x50]
  48d3e6:	83 f8 19             	cmp    eax,0x19
  48d3e9:	73 3c                	jae    0x48d427
  48d3eb:	89 44 24 04          	mov    DWORD PTR [esp+0x4],eax
  48d3ef:	c7 44 24 08 00 00 00 	mov    DWORD PTR [esp+0x8],0x0
  48d3f6:	00 
  48d3f7:	df 6c 24 04          	fild   QWORD PTR [esp+0x4]
  48d3fb:	66 8b 4e 5c          	mov    cx,WORD PTR [esi+0x5c]
  48d3ff:	6a 00                	push   0x0
  48d401:	8d 56 1c             	lea    edx,[esi+0x1c]
  48d404:	51                   	push   ecx
  48d405:	dc 0d f8 7c 4c 00    	fmul   QWORD PTR ds:0x4c7cf8
  48d40b:	52                   	push   edx
  48d40c:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48d412:	e8 29 5c 02 00       	call   0x4b3040
  48d417:	50                   	push   eax
  48d418:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48d41b:	8b 48 54             	mov    ecx,DWORD PTR [eax+0x54]
  48d41e:	51                   	push   ecx
  48d41f:	e8 86 55 f7 ff       	call   0x4029aa
  48d424:	83 c4 14             	add    esp,0x14
  48d427:	8b 46 58             	mov    eax,DWORD PTR [esi+0x58]
  48d42a:	85 c0                	test   eax,eax
  48d42c:	76 41                	jbe    0x48d46f
  48d42e:	66 8b 56 5c          	mov    dx,WORD PTR [esi+0x5c]
  48d432:	6a 00                	push   0x0
  48d434:	52                   	push   edx
  48d435:	48                   	dec    eax
  48d436:	ba 05 00 00 00       	mov    edx,0x5
  48d43b:	c7 44 24 10 00 00 00 	mov    DWORD PTR [esp+0x10],0x0
  48d442:	00 
  48d443:	2b d0                	sub    edx,eax
  48d445:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  48d448:	89 54 24 0c          	mov    DWORD PTR [esp+0xc],edx
  48d44c:	89 46 58             	mov    DWORD PTR [esi+0x58],eax
  48d44f:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  48d453:	51                   	push   ecx
  48d454:	dc 0d e8 7c 4c 00    	fmul   QWORD PTR ds:0x4c7ce8
  48d45a:	e8 e1 5b 02 00       	call   0x4b3040
  48d45f:	50                   	push   eax
  48d460:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48d463:	8b 48 54             	mov    ecx,DWORD PTR [eax+0x54]
  48d466:	51                   	push   ecx
  48d467:	e8 3e 55 f7 ff       	call   0x4029aa
  48d46c:	83 c4 14             	add    esp,0x14
  48d46f:	8b 86 d4 00 00 00    	mov    eax,DWORD PTR [esi+0xd4]
  48d475:	85 c0                	test   eax,eax
  48d477:	74 23                	je     0x48d49c
  48d479:	8b 48 6c             	mov    ecx,DWORD PTR [eax+0x6c]
  48d47c:	85 c9                	test   ecx,ecx
  48d47e:	7e 1c                	jle    0x48d49c
  48d480:	66 8b 56 5c          	mov    dx,WORD PTR [esi+0x5c]
  48d484:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48d487:	6a 00                	push   0x0
  48d489:	8d 46 1c             	lea    eax,[esi+0x1c]
  48d48c:	52                   	push   edx
  48d48d:	8b 51 54             	mov    edx,DWORD PTR [ecx+0x54]
  48d490:	50                   	push   eax
  48d491:	6a 00                	push   0x0
  48d493:	52                   	push   edx
  48d494:	e8 11 55 f7 ff       	call   0x4029aa
  48d499:	83 c4 14             	add    esp,0x14
  48d49c:	8b 46 50             	mov    eax,DWORD PTR [esi+0x50]
  48d49f:	85 c0                	test   eax,eax
  48d4a1:	75 0b                	jne    0x48d4ae
  48d4a3:	6a 01                	push   0x1
  48d4a5:	56                   	push   esi
  48d4a6:	e8 64 40 f7 ff       	call   0x40150f
  48d4ab:	83 c4 08             	add    esp,0x8
  48d4ae:	5e                   	pop    esi
  48d4af:	83 c4 08             	add    esp,0x8
  48d4b2:	c3                   	ret
  48d4b3:	90                   	nop
  48d4b4:	90                   	nop
  48d4b5:	90                   	nop
  48d4b6:	90                   	nop
  48d4b7:	90                   	nop
  48d4b8:	90                   	nop
  48d4b9:	90                   	nop
  48d4ba:	90                   	nop
  48d4bb:	90                   	nop
  48d4bc:	90                   	nop
  48d4bd:	90                   	nop
  48d4be:	90                   	nop
  48d4bf:	90                   	nop
  48d4c0:	cc                   	int3
  48d4c1:	cc                   	int3
  48d4c2:	cc                   	int3
  48d4c3:	cc                   	int3
  48d4c4:	cc                   	int3
  48d4c5:	cc                   	int3
  48d4c6:	cc                   	int3
  48d4c7:	cc                   	int3
  48d4c8:	cc                   	int3
  48d4c9:	cc                   	int3
  48d4ca:	cc                   	int3
  48d4cb:	cc                   	int3
  48d4cc:	cc                   	int3
  48d4cd:	cc                   	int3
  48d4ce:	cc                   	int3
  48d4cf:	cc                   	int3
  48d4d0:	cc                   	int3
  48d4d1:	cc                   	int3
  48d4d2:	cc                   	int3
  48d4d3:	cc                   	int3
  48d4d4:	cc                   	int3
  48d4d5:	cc                   	int3
  48d4d6:	cc                   	int3
  48d4d7:	cc                   	int3
  48d4d8:	cc                   	int3
  48d4d9:	cc                   	int3
  48d4da:	cc                   	int3
  48d4db:	cc                   	int3
  48d4dc:	cc                   	int3
  48d4dd:	cc                   	int3
  48d4de:	cc                   	int3
  48d4df:	cc                   	int3
  48d4e0:	cc                   	int3
  48d4e1:	cc                   	int3
  48d4e2:	cc                   	int3
  48d4e3:	cc                   	int3
  48d4e4:	cc                   	int3
  48d4e5:	cc                   	int3
  48d4e6:	cc                   	int3
  48d4e7:	cc                   	int3
  48d4e8:	cc                   	int3
  48d4e9:	cc                   	int3
  48d4ea:	cc                   	int3
  48d4eb:	cc                   	int3
  48d4ec:	cc                   	int3
  48d4ed:	cc                   	int3
  48d4ee:	cc                   	int3
  48d4ef:	cc                   	int3
  48d4f0:	cc                   	int3
  48d4f1:	cc                   	int3
  48d4f2:	cc                   	int3
  48d4f3:	cc                   	int3
  48d4f4:	cc                   	int3
  48d4f5:	cc                   	int3
  48d4f6:	cc                   	int3
  48d4f7:	cc                   	int3
  48d4f8:	cc                   	int3
  48d4f9:	cc                   	int3
  48d4fa:	cc                   	int3
  48d4fb:	cc                   	int3
  48d4fc:	cc                   	int3
  48d4fd:	cc                   	int3
  48d4fe:	cc                   	int3
  48d4ff:	cc                   	int3
