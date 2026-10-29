
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00482860 <.text+0x81860>:
  482860:	83 ec 24             	sub    esp,0x24
  482863:	33 c9                	xor    ecx,ecx
  482865:	b8 c0 d5 58 00       	mov    eax,0x58d5c0
  48286a:	53                   	push   ebx
  48286b:	55                   	push   ebp
  48286c:	56                   	push   esi
  48286d:	57                   	push   edi
  48286e:	83 38 00             	cmp    DWORD PTR [eax],0x0
  482871:	0f 84 77 01 00 00    	je     0x4829ee
  482877:	05 e0 00 00 00       	add    eax,0xe0
  48287c:	41                   	inc    ecx
  48287d:	3d c0 95 5a 00       	cmp    eax,0x5a95c0
  482882:	7c ea                	jl     0x48286e
  482884:	68 24 df 4d 00       	push   0x4ddf24
  482889:	e8 56 f9 f7 ff       	call   0x4021e4
  48288e:	83 c4 04             	add    esp,0x4
  482891:	83 cd ff             	or     ebp,0xffffffff
  482894:	8b 44 24 6c          	mov    eax,DWORD PTR [esp+0x6c]
  482898:	6a 00                	push   0x0
  48289a:	6a 00                	push   0x0
  48289c:	6a 00                	push   0x0
  48289e:	50                   	push   eax
  48289f:	68 b7 21 40 00       	push   0x4021b7
  4828a4:	68 4f 2f 40 00       	push   0x402f4f
  4828a9:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  4828b0:	83 ec 68             	sub    esp,0x68
  4828b3:	2b dd                	sub    ebx,ebp
  4828b5:	b9 1a 00 00 00       	mov    ecx,0x1a
  4828ba:	8d b4 24 b8 00 00 00 	lea    esi,[esp+0xb8]
  4828c1:	8b fc                	mov    edi,esp
  4828c3:	6a 01                	push   0x1
  4828c5:	c1 e3 05             	shl    ebx,0x5
  4828c8:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  4828ca:	8d 8b a8 d5 58 00    	lea    ecx,[ebx+0x58d5a8]
  4828d0:	50                   	push   eax
  4828d1:	51                   	push   ecx
  4828d2:	c7 83 38 d6 58 00 03 	mov    DWORD PTR [ebx+0x58d638],0x3
  4828d9:	00 00 00 
  4828dc:	e8 f3 ea f7 ff       	call   0x4013d4
  4828e1:	81 c4 8c 00 00 00    	add    esp,0x8c
  4828e7:	e8 da ee f7 ff       	call   0x4017c6
  4828ec:	dc 0d 00 7b 4c 00    	fmul   QWORD PTR ds:0x4c7b00
  4828f2:	e8 49 07 03 00       	call   0x4b3040
  4828f7:	89 83 30 d6 58 00    	mov    DWORD PTR [ebx+0x58d630],eax
  4828fd:	8b 44 24 78          	mov    eax,DWORD PTR [esp+0x78]
  482901:	85 c0                	test   eax,eax
  482903:	74 0b                	je     0x482910
  482905:	e8 e6 00 f8 ff       	call   0x4029f0
  48290a:	89 83 40 d6 58 00    	mov    DWORD PTR [ebx+0x58d640],eax
  482910:	8b 0d ec fd 57 00    	mov    ecx,DWORD PTR ds:0x57fdec
  482916:	33 d2                	xor    edx,edx
  482918:	8b c1                	mov    eax,ecx
  48291a:	be 0a 00 00 00       	mov    esi,0xa
  48291f:	f7 f6                	div    esi
  482921:	8b 83 30 d6 58 00    	mov    eax,DWORD PTR [ebx+0x58d630]
  482927:	c7 44 24 14 00 00 00 	mov    DWORD PTR [esp+0x14],0x0
  48292e:	00 
  48292f:	41                   	inc    ecx
  482930:	89 0d ec fd 57 00    	mov    DWORD PTR ds:0x57fdec,ecx
  482936:	8d 4c 24 1c          	lea    ecx,[esp+0x1c]
  48293a:	51                   	push   ecx
  48293b:	8d 14 50             	lea    edx,[eax+edx*2]
  48293e:	8b 44 24 7c          	mov    eax,DWORD PTR [esp+0x7c]
  482942:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  482946:	89 93 f8 d5 58 00    	mov    DWORD PTR [ebx+0x58d5f8],edx
  48294c:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  482950:	8b 83 34 d6 58 00    	mov    eax,DWORD PTR [ebx+0x58d634]
  482956:	8d 54 24 2c          	lea    edx,[esp+0x2c]
  48295a:	52                   	push   edx
  48295b:	50                   	push   eax
  48295c:	d9 54 24 1c          	fst    DWORD PTR [esp+0x1c]
  482960:	d9 54 24 20          	fst    DWORD PTR [esp+0x20]
  482964:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  482968:	d8 64 24 1c          	fsub   DWORD PTR [esp+0x1c]
  48296c:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  482970:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  482974:	d8 64 24 20          	fsub   DWORD PTR [esp+0x20]
  482978:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  48297c:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  482980:	d8 e1                	fsub   st,st(1)
  482982:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  482986:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  48298a:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  48298e:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  482992:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  482996:	d8 44 24 20          	fadd   DWORD PTR [esp+0x20]
  48299a:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  48299e:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  4829a2:	d8 c1                	fadd   st,st(1)
  4829a4:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  4829a8:	dd d8                	fstp   st(0)
  4829aa:	e8 4b e7 f7 ff       	call   0x4010fa
  4829af:	8b 84 24 8c 00 00 00 	mov    eax,DWORD PTR [esp+0x8c]
  4829b6:	83 c4 0c             	add    esp,0xc
  4829b9:	83 f8 01             	cmp    eax,0x1
  4829bc:	75 71                	jne    0x482a2f
  4829be:	8b 15 24 d1 58 00    	mov    edx,DWORD PTR ds:0x58d124
  4829c4:	6a 00                	push   0x0
  4829c6:	6a 00                	push   0x0
  4829c8:	68 00 00 00 44       	push   0x44000000
  4829cd:	8d 4c 24 50          	lea    ecx,[esp+0x50]
  4829d1:	6a 00                	push   0x0
  4829d3:	4a                   	dec    edx
  4829d4:	51                   	push   ecx
  4829d5:	52                   	push   edx
  4829d6:	e8 05 ed f7 ff       	call   0x4016e0
  4829db:	89 83 44 d6 58 00    	mov    DWORD PTR [ebx+0x58d644],eax
  4829e1:	83 c4 18             	add    esp,0x18
  4829e4:	8b c5                	mov    eax,ebp
  4829e6:	5f                   	pop    edi
  4829e7:	5e                   	pop    esi
  4829e8:	5d                   	pop    ebp
  4829e9:	5b                   	pop    ebx
  4829ea:	83 c4 24             	add    esp,0x24
  4829ed:	c3                   	ret
  4829ee:	8d 04 cd 00 00 00 00 	lea    eax,[ecx*8+0x0]
  4829f5:	2b c1                	sub    eax,ecx
  4829f7:	c1 e0 05             	shl    eax,0x5
  4829fa:	c7 80 c0 d5 58 00 01 	mov    DWORD PTR [eax+0x58d5c0],0x1
  482a01:	00 00 00 
  482a04:	89 88 34 d6 58 00    	mov    DWORD PTR [eax+0x58d634],ecx
  482a0a:	3b 0d 7c b2 5a 00    	cmp    ecx,DWORD PTR ds:0x5ab27c
