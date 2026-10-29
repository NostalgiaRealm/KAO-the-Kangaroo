
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00423820 <.text+0x22820>:
  423820:	b8 38 1c 00 00       	mov    eax,0x1c38
  423825:	e8 f6 02 09 00       	call   0x4b3b20
  42382a:	53                   	push   ebx
  42382b:	55                   	push   ebp
  42382c:	56                   	push   esi
  42382d:	57                   	push   edi
  42382e:	8b bc 24 60 1c 00 00 	mov    edi,DWORD PTR [esp+0x1c60]
  423835:	8b b4 24 4c 1c 00 00 	mov    esi,DWORD PTR [esp+0x1c4c]
  42383c:	8b c7                	mov    eax,edi
  42383e:	d9 84 24 54 1c 00 00 	fld    DWORD PTR [esp+0x1c54]
  423845:	8b 08                	mov    ecx,DWORD PTR [eax]
  423847:	89 0d 38 39 52 00    	mov    DWORD PTR ds:0x523938,ecx
  42384d:	33 c9                	xor    ecx,ecx
  42384f:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  423852:	89 15 3c 39 52 00    	mov    DWORD PTR ds:0x52393c,edx
  423858:	8b d6                	mov    edx,esi
  42385a:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  42385d:	a3 40 39 52 00       	mov    ds:0x523940,eax
  423862:	8b 84 24 50 1c 00 00 	mov    eax,DWORD PTR [esp+0x1c50]
  423869:	89 0a                	mov    DWORD PTR [edx],ecx
  42386b:	d8 a4 24 5c 1c 00 00 	fsub   DWORD PTR [esp+0x1c5c]
  423872:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  423875:	89 4a 08             	mov    DWORD PTR [edx+0x8],ecx
  423878:	8b 8c 24 54 1c 00 00 	mov    ecx,DWORD PTR [esp+0x1c54]
  42387f:	8b 94 24 58 1c 00 00 	mov    edx,DWORD PTR [esp+0x1c58]
  423886:	a3 58 f6 4c 00       	mov    ds:0x4cf658,eax
  42388b:	8b 84 24 5c 1c 00 00 	mov    eax,DWORD PTR [esp+0x1c5c]
  423892:	89 0d 5c f6 4c 00    	mov    DWORD PTR ds:0x4cf65c,ecx
  423898:	8b cf                	mov    ecx,edi
  42389a:	89 15 60 f6 4c 00    	mov    DWORD PTR ds:0x4cf660,edx
  4238a0:	a3 64 f6 4c 00       	mov    ds:0x4cf664,eax
  4238a5:	8b 11                	mov    edx,DWORD PTR [ecx]
  4238a7:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  4238ad:	89 15 44 39 52 00    	mov    DWORD PTR ds:0x523944,edx
  4238b3:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  4238b6:	d9 05 44 39 52 00    	fld    DWORD PTR ds:0x523944
  4238bc:	d9 9c 24 8c 00 00 00 	fstp   DWORD PTR [esp+0x8c]
  4238c3:	a3 48 39 52 00       	mov    ds:0x523948,eax
  4238c8:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  4238cb:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  4238d1:	d8 84 24 54 1c 00 00 	fadd   DWORD PTR [esp+0x1c54]
  4238d8:	8b 94 24 64 1c 00 00 	mov    edx,DWORD PTR [esp+0x1c64]
  4238df:	89 0d 4c 39 52 00    	mov    DWORD PTR ds:0x52394c,ecx
  4238e5:	d8 e1                	fsub   st,st(1)
  4238e7:	8b 02                	mov    eax,DWORD PTR [edx]
  4238e9:	a3 50 39 52 00       	mov    ds:0x523950,eax
  4238ee:	8b 84 24 68 1c 00 00 	mov    eax,DWORD PTR [esp+0x1c68]
  4238f5:	d9 9c 24 90 00 00 00 	fstp   DWORD PTR [esp+0x90]
  4238fc:	d9 05 4c 39 52 00    	fld    DWORD PTR ds:0x52394c
  423902:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  423905:	50                   	push   eax
  423906:	d9 9c 24 98 00 00 00 	fstp   DWORD PTR [esp+0x98]
  42390d:	89 0d 54 39 52 00    	mov    DWORD PTR ds:0x523954,ecx
  423913:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  423916:	d8 84 24 54 1c 00 00 	fadd   DWORD PTR [esp+0x1c54]
  42391d:	51                   	push   ecx
  42391e:	8d 8c 24 94 00 00 00 	lea    ecx,[esp+0x94]
  423925:	89 15 58 39 52 00    	mov    DWORD PTR ds:0x523958,edx
  42392b:	8d 94 24 50 0a 00 00 	lea    edx,[esp+0xa50]
  423932:	d9 1c 24             	fstp   DWORD PTR [esp]
  423935:	51                   	push   ecx
  423936:	68 80 00 00 00       	push   0x80
  42393b:	52                   	push   edx
  42393c:	e8 dd e0 fd ff       	call   0x401a1e
  423941:	8b d8                	mov    ebx,eax
  423943:	83 c4 14             	add    esp,0x14
  423946:	85 db                	test   ebx,ebx
  423948:	89 5c 24 28          	mov    DWORD PTR [esp+0x28],ebx
  42394c:	7e 6b                	jle    0x4239b9
  42394e:	d9 07                	fld    DWORD PTR [edi]
  423950:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  423954:	d9 84 24 58 1c 00 00 	fld    DWORD PTR [esp+0x1c58]
  42395b:	d8 47 04             	fadd   DWORD PTR [edi+0x4]
  42395e:	8d 84 24 50 0a 00 00 	lea    eax,[esp+0xa50]
  423965:	8b cb                	mov    ecx,ebx
  423967:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  42396b:	d9 47 08             	fld    DWORD PTR [edi+0x8]
  42396e:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  423972:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  423976:	d8 48 fc             	fmul   DWORD PTR [eax-0x4]
  423979:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  42397d:	d8 48 f8             	fmul   DWORD PTR [eax-0x8]
  423980:	8b 50 08             	mov    edx,DWORD PTR [eax+0x8]
  423983:	de c1                	faddp  st(1),st
  423985:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  423989:	d8 08                	fmul   DWORD PTR [eax]
  42398b:	f6 42 18 80          	test   BYTE PTR [edx+0x18],0x80
  42398f:	de c1                	faddp  st(1),st
  423991:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  423994:	74 02                	je     0x423998
  423996:	d9 e1                	fabs
  423998:	d9 58 18             	fstp   DWORD PTR [eax+0x18]
  42399b:	83 c0 24             	add    eax,0x24
  42399e:	49                   	dec    ecx
  42399f:	75 d1                	jne    0x423972
  4239a1:	68 13 2f 40 00       	push   0x402f13
  4239a6:	6a 24                	push   0x24
  4239a8:	8d 84 24 50 0a 00 00 	lea    eax,[esp+0xa50]
  4239af:	53                   	push   ebx
  4239b0:	50                   	push   eax
  4239b1:	e8 98 02 09 00       	call   0x4b3c4e
  4239b6:	83 c4 10             	add    esp,0x10
  4239b9:	33 ff                	xor    edi,edi
  4239bb:	c7 44 24 34 ff ff ff 	mov    DWORD PTR [esp+0x34],0xffffffff
  4239c2:	ff 
  4239c3:	85 db                	test   ebx,ebx
  4239c5:	89 7c 24 24          	mov    DWORD PTR [esp+0x24],edi
  4239c9:	0f 8e 3a 02 00 00    	jle    0x423c09
  4239cf:	8d ac 24 4c 0a 00 00 	lea    ebp,[esp+0xa4c]
  4239d6:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  4239da:	d9 45 00             	fld    DWORD PTR [ebp+0x0]
  4239dd:	d8 1d 0c 76 4c 00    	fcomp  DWORD PTR ds:0x4c760c
  4239e3:	df e0                	fnstsw ax
  4239e5:	f6 c4 01             	test   ah,0x1
  4239e8:	75 21                	jne    0x423a0b
  4239ea:	8b 4d 0c             	mov    ecx,DWORD PTR [ebp+0xc]
  4239ed:	f6 41 18 80          	test   BYTE PTR [ecx+0x18],0x80
  4239f1:	0f 84 f0 01 00 00    	je     0x423be7
  4239f7:	d9 45 00             	fld    DWORD PTR [ebp+0x0]
  4239fa:	d8 1d 08 76 4c 00    	fcomp  DWORD PTR ds:0x4c7608
  423a00:	df e0                	fnstsw ax
  423a02:	f6 c4 41             	test   ah,0x41
  423a05:	0f 85 dc 01 00 00    	jne    0x423be7
  423a0b:	d9 45 00             	fld    DWORD PTR [ebp+0x0]
  423a0e:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  423a14:	a1 44 39 52 00       	mov    eax,ds:0x523944
  423a19:	8b 15 58 f6 4c 00    	mov    edx,DWORD PTR ds:0x4cf658
  423a1f:	8b 5d 10             	mov    ebx,DWORD PTR [ebp+0x10]
  423a22:	8b 4d 0c             	mov    ecx,DWORD PTR [ebp+0xc]
  423a25:	89 44 24 48          	mov    DWORD PTR [esp+0x48],eax
  423a29:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  423a2d:	8b 15 4c 39 52 00    	mov    edx,DWORD PTR ds:0x52394c
  423a33:	89 5c 24 6c          	mov    DWORD PTR [esp+0x6c],ebx
  423a37:	df e0                	fnstsw ax
  423a39:	89 4c 24 70          	mov    DWORD PTR [esp+0x70],ecx
  423a3d:	89 54 24 4c          	mov    DWORD PTR [esp+0x4c],edx
  423a41:	f6 c4 41             	test   ah,0x41
  423a44:	c7 44 24 20 01 00 00 	mov    DWORD PTR [esp+0x20],0x1
  423a4b:	00 
  423a4c:	74 08                	je     0x423a56
  423a4e:	c7 44 24 20 00 00 00 	mov    DWORD PTR [esp+0x20],0x0
  423a55:	00 
  423a56:	8a 41 18             	mov    al,BYTE PTR [ecx+0x18]
  423a59:	c1 e8 06             	shr    eax,0x6
  423a5c:	83 e0 01             	and    eax,0x1
  423a5f:	83 c0 03             	add    eax,0x3
  423a62:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  423a66:	0f 84 3b 01 00 00    	je     0x423ba7
  423a6c:	bd 01 00 00 00       	mov    ebp,0x1
  423a71:	8d 79 10             	lea    edi,[ecx+0x10]
  423a74:	3b e8                	cmp    ebp,eax
  423a76:	8b cd                	mov    ecx,ebp
  423a78:	75 02                	jne    0x423a7c
  423a7a:	33 c9                	xor    ecx,ecx
  423a7c:	33 c0                	xor    eax,eax
  423a7e:	33 d2                	xor    edx,edx
  423a80:	66 8b 07             	mov    ax,WORD PTR [edi]
  423a83:	c1 e0 04             	shl    eax,0x4
  423a86:	03 c3                	add    eax,ebx
  423a88:	8b 5c 24 70          	mov    ebx,DWORD PTR [esp+0x70]
  423a8c:	66 8b 54 4b 10       	mov    dx,WORD PTR [ebx+ecx*2+0x10]
  423a91:	8b 5c 24 6c          	mov    ebx,DWORD PTR [esp+0x6c]
  423a95:	8b ca                	mov    ecx,edx
  423a97:	8b 10                	mov    edx,DWORD PTR [eax]
  423a99:	c1 e1 04             	shl    ecx,0x4
  423a9c:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  423aa0:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  423aa3:	03 cb                	add    ecx,ebx
  423aa5:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  423aa9:	8b 11                	mov    edx,DWORD PTR [ecx]
  423aab:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  423aaf:	8b 41 08             	mov    eax,DWORD PTR [ecx+0x8]
  423ab2:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  423ab6:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  423aba:	85 c0                	test   eax,eax
  423abc:	74 0b                	je     0x423ac9
  423abe:	8d 4c 24 14          	lea    ecx,[esp+0x14]
  423ac2:	8d 54 24 38          	lea    edx,[esp+0x38]
  423ac6:	51                   	push   ecx
  423ac7:	eb 09                	jmp    0x423ad2
  423ac9:	8d 4c 24 38          	lea    ecx,[esp+0x38]
  423acd:	8d 54 24 14          	lea    edx,[esp+0x14]
  423ad1:	51                   	push   ecx
  423ad2:	8d 44 24 78          	lea    eax,[esp+0x78]
  423ad6:	52                   	push   edx
  423ad7:	50                   	push   eax
  423ad8:	e8 94 f0 fd ff       	call   0x402b71
  423add:	d9 84 24 80 00 00 00 	fld    DWORD PTR [esp+0x80]
  423ae4:	d8 4c 24 54          	fmul   DWORD PTR [esp+0x54]
  423ae8:	d9 84 24 84 00 00 00 	fld    DWORD PTR [esp+0x84]
  423aef:	d8 4c 24 58          	fmul   DWORD PTR [esp+0x58]
  423af3:	83 c4 0c             	add    esp,0xc
  423af6:	de c1                	faddp  st(1),st
  423af8:	d8 44 24 7c          	fadd   DWORD PTR [esp+0x7c]
  423afc:	d8 54 24 2c          	fcom   DWORD PTR [esp+0x2c]
  423b00:	df e0                	fnstsw ax
  423b02:	f6 c4 01             	test   ah,0x1
  423b05:	0f 84 d2 00 00 00    	je     0x423bdd
  423b0b:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  423b11:	df e0                	fnstsw ax
  423b13:	f6 c4 41             	test   ah,0x41
  423b16:	75 74                	jne    0x423b8c
  423b18:	8b 4c 24 48          	mov    ecx,DWORD PTR [esp+0x48]
  423b1c:	8b 54 24 4c          	mov    edx,DWORD PTR [esp+0x4c]
  423b20:	8b 44 24 38          	mov    eax,DWORD PTR [esp+0x38]
  423b24:	89 8c 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],ecx
  423b2b:	8b 4c 24 3c          	mov    ecx,DWORD PTR [esp+0x3c]
  423b2f:	89 94 24 88 00 00 00 	mov    DWORD PTR [esp+0x88],edx
  423b36:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  423b3a:	89 44 24 50          	mov    DWORD PTR [esp+0x50],eax
  423b3e:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  423b42:	89 4c 24 58          	mov    DWORD PTR [esp+0x58],ecx
  423b46:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  423b4a:	89 54 24 5c          	mov    DWORD PTR [esp+0x5c],edx
  423b4e:	89 44 24 64          	mov    DWORD PTR [esp+0x64],eax
  423b52:	8d 94 24 80 00 00 00 	lea    edx,[esp+0x80]
  423b59:	51                   	push   ecx
  423b5a:	8d 44 24 60          	lea    eax,[esp+0x60]
  423b5e:	52                   	push   edx
  423b5f:	8d 4c 24 58          	lea    ecx,[esp+0x58]
  423b63:	50                   	push   eax
  423b64:	51                   	push   ecx
  423b65:	c7 84 24 94 00 00 00 	mov    DWORD PTR [esp+0x94],0x0
  423b6c:	00 00 00 00 
  423b70:	c7 44 24 64 00 00 00 	mov    DWORD PTR [esp+0x64],0x0
  423b77:	00 
  423b78:	c7 44 24 70 00 00 00 	mov    DWORD PTR [esp+0x70],0x0
  423b7f:	00 
  423b80:	e8 ab d6 fd ff       	call   0x401230
  423b85:	83 c4 10             	add    esp,0x10
  423b88:	85 c0                	test   eax,eax
  423b8a:	74 53                	je     0x423bdf
  423b8c:	8b 44 24 44          	mov    eax,DWORD PTR [esp+0x44]
  423b90:	83 c7 02             	add    edi,0x2
  423b93:	45                   	inc    ebp
  423b94:	8d 55 ff             	lea    edx,[ebp-0x1]
  423b97:	3b d0                	cmp    edx,eax
  423b99:	0f 82 d5 fe ff ff    	jb     0x423a74
  423b9f:	8b 6c 24 10          	mov    ebp,DWORD PTR [esp+0x10]
  423ba3:	8b 7c 24 24          	mov    edi,DWORD PTR [esp+0x24]
  423ba7:	8d 44 24 30          	lea    eax,[esp+0x30]
  423bab:	50                   	push   eax
  423bac:	8d 45 fc             	lea    eax,[ebp-0x4]
  423baf:	6a 00                	push   0x0
  423bb1:	50                   	push   eax
  423bb2:	e8 f9 0a 00 00       	call   0x4246b0
  423bb7:	83 c4 0c             	add    esp,0xc
  423bba:	84 c0                	test   al,al
  423bbc:	74 29                	je     0x423be7
  423bbe:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  423bc2:	d8 1d 04 76 4c 00    	fcomp  DWORD PTR ds:0x4c7604
  423bc8:	df e0                	fnstsw ax
  423bca:	f6 c4 41             	test   ah,0x41
  423bcd:	75 04                	jne    0x423bd3
  423bcf:	89 7c 24 34          	mov    DWORD PTR [esp+0x34],edi
  423bd3:	c6 84 3c b8 01 00 00 	mov    BYTE PTR [esp+edi*1+0x1b8],0x2
  423bda:	02 
  423bdb:	eb 12                	jmp    0x423bef
  423bdd:	dd d8                	fstp   st(0)
  423bdf:	8b 6c 24 10          	mov    ebp,DWORD PTR [esp+0x10]
  423be3:	8b 7c 24 24          	mov    edi,DWORD PTR [esp+0x24]
  423be7:	c6 84 3c b8 01 00 00 	mov    BYTE PTR [esp+edi*1+0x1b8],0x0
  423bee:	00 
  423bef:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  423bf3:	47                   	inc    edi
  423bf4:	83 c5 24             	add    ebp,0x24
  423bf7:	3b f8                	cmp    edi,eax
  423bf9:	89 7c 24 24          	mov    DWORD PTR [esp+0x24],edi
  423bfd:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  423c01:	0f 8c d3 fd ff ff    	jl     0x4239da
  423c07:	8b d8                	mov    ebx,eax
  423c09:	d9 05 44 39 52 00    	fld    DWORD PTR ds:0x523944
  423c0f:	d8 06                	fadd   DWORD PTR [esi]
  423c11:	8b 4c 24 34          	mov    ecx,DWORD PTR [esp+0x34]
  423c15:	33 c0                	xor    eax,eax
  423c17:	89 4c 24 44          	mov    DWORD PTR [esp+0x44],ecx
  423c1b:	33 c9                	xor    ecx,ecx
  423c1d:	85 db                	test   ebx,ebx
  423c1f:	d9 1d 44 39 52 00    	fstp   DWORD PTR ds:0x523944
  423c25:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423c2b:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  423c2e:	c7 44 24 34 ff ff ff 	mov    DWORD PTR [esp+0x34],0xffffffff
  423c35:	ff 
  423c36:	d9 1d 48 39 52 00    	fstp   DWORD PTR ds:0x523948
  423c3c:	d9 05 4c 39 52 00    	fld    DWORD PTR ds:0x52394c
  423c42:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  423c45:	d9 1d 4c 39 52 00    	fstp   DWORD PTR ds:0x52394c
  423c4b:	0f 8e fd 01 00 00    	jle    0x423e4e
  423c51:	8b 54 24 28          	mov    edx,DWORD PTR [esp+0x28]
  423c55:	8a 9c 04 b8 01 00 00 	mov    bl,BYTE PTR [esp+eax*1+0x1b8]
  423c5c:	84 db                	test   bl,bl
  423c5e:	75 01                	jne    0x423c61
  423c60:	41                   	inc    ecx
  423c61:	40                   	inc    eax
  423c62:	3b c2                	cmp    eax,edx
  423c64:	7c ef                	jl     0x423c55
  423c66:	83 f9 02             	cmp    ecx,0x2
  423c69:	0f 8c df 01 00 00    	jl     0x423e4e
  423c6f:	c7 44 24 10 d7 87 7d 	mov    DWORD PTR [esp+0x10],0x7f7d87d7
  423c76:	7f 
  423c77:	c7 44 24 20 00 00 80 	mov    DWORD PTR [esp+0x20],0x3f800000
  423c7e:	3f 
  423c7f:	c7 44 24 24 00 00 00 	mov    DWORD PTR [esp+0x24],0x0
  423c86:	00 
  423c87:	8d bc 24 58 0a 00 00 	lea    edi,[esp+0xa58]
  423c8e:	8b 54 24 24          	mov    edx,DWORD PTR [esp+0x24]
  423c92:	8a 84 14 b8 01 00 00 	mov    al,BYTE PTR [esp+edx*1+0x1b8]
  423c99:	84 c0                	test   al,al
  423c9b:	0f 85 95 01 00 00    	jne    0x423e36
  423ca1:	8b 07                	mov    eax,DWORD PTR [edi]
  423ca3:	8b 57 04             	mov    edx,DWORD PTR [edi+0x4]
  423ca6:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423cac:	8a 48 18             	mov    cl,BYTE PTR [eax+0x18]
  423caf:	d8 05 5c f6 4c 00    	fadd   DWORD PTR ds:0x4cf65c
  423cb5:	c1 e9 06             	shr    ecx,0x6
  423cb8:	83 e1 01             	and    ecx,0x1
  423cbb:	83 c1 03             	add    ecx,0x3
  423cbe:	51                   	push   ecx
  423cbf:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
  423cc3:	d9 1c 24             	fstp   DWORD PTR [esp]
  423cc6:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423ccc:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  423cd2:	51                   	push   ecx
  423cd3:	d9 1c 24             	fstp   DWORD PTR [esp]
  423cd6:	52                   	push   edx
  423cd7:	50                   	push   eax
  423cd8:	8d 84 24 08 01 00 00 	lea    eax,[esp+0x108]
  423cdf:	50                   	push   eax
  423ce0:	e8 e2 d9 fd ff       	call   0x4016c7
  423ce5:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423ceb:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  423cf1:	83 c4 10             	add    esp,0x10
  423cf4:	8b 17                	mov    edx,DWORD PTR [edi]
  423cf6:	8b d8                	mov    ebx,eax
  423cf8:	8d 84 24 9c 00 00 00 	lea    eax,[esp+0x9c]
  423cff:	d9 1c 24             	fstp   DWORD PTR [esp]
  423d02:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423d08:	d8 05 64 f6 4c 00    	fadd   DWORD PTR ds:0x4cf664
  423d0e:	51                   	push   ecx
  423d0f:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  423d12:	d9 1c 24             	fstp   DWORD PTR [esp]
  423d15:	51                   	push   ecx
  423d16:	52                   	push   edx
  423d17:	50                   	push   eax
  423d18:	e8 aa d9 fd ff       	call   0x4016c7
  423d1d:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423d23:	d8 05 5c f6 4c 00    	fadd   DWORD PTR ds:0x4cf65c
  423d29:	83 c4 10             	add    esp,0x10
  423d2c:	8b 17                	mov    edx,DWORD PTR [edi]
  423d2e:	8b e8                	mov    ebp,eax
  423d30:	8d 84 24 5c 01 00 00 	lea    eax,[esp+0x15c]
  423d37:	d9 1c 24             	fstp   DWORD PTR [esp]
  423d3a:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423d40:	d8 05 64 f6 4c 00    	fadd   DWORD PTR ds:0x4cf664
  423d46:	51                   	push   ecx
  423d47:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  423d4a:	d9 1c 24             	fstp   DWORD PTR [esp]
  423d4d:	51                   	push   ecx
  423d4e:	52                   	push   edx
  423d4f:	50                   	push   eax
  423d50:	e8 72 d9 fd ff       	call   0x4016c7
  423d55:	33 c9                	xor    ecx,ecx
  423d57:	8d 54 24 64          	lea    edx,[esp+0x64]
  423d5b:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  423d5f:	89 4c 24 68          	mov    DWORD PTR [esp+0x68],ecx
  423d63:	52                   	push   edx
  423d64:	8d 84 24 b0 00 00 00 	lea    eax,[esp+0xb0]
  423d6b:	89 4c 24 70          	mov    DWORD PTR [esp+0x70],ecx
  423d6f:	55                   	push   ebp
  423d70:	50                   	push   eax
  423d71:	8d 8c 24 18 01 00 00 	lea    ecx,[esp+0x118]
  423d78:	53                   	push   ebx
  423d79:	51                   	push   ecx
  423d7a:	c7 44 24 78 00 00 00 	mov    DWORD PTR [esp+0x78],0x0
  423d81:	00 
  423d82:	e8 67 e9 fd ff       	call   0x4026ee
  423d87:	83 c4 28             	add    esp,0x28
  423d8a:	85 c0                	test   eax,eax
  423d8c:	0f 84 a4 00 00 00    	je     0x423e36
  423d92:	8b 17                	mov    edx,DWORD PTR [edi]
  423d94:	8d 4f f0             	lea    ecx,[edi-0x10]
  423d97:	8a 42 18             	mov    al,BYTE PTR [edx+0x18]
  423d9a:	8b 54 24 30          	mov    edx,DWORD PTR [esp+0x30]
  423d9e:	c1 e8 07             	shr    eax,0x7
  423da1:	83 e0 01             	and    eax,0x1
  423da4:	50                   	push   eax
  423da5:	51                   	push   ecx
  423da6:	8d 84 24 60 01 00 00 	lea    eax,[esp+0x160]
  423dad:	52                   	push   edx
  423dae:	8d 4c 24 68          	lea    ecx,[esp+0x68]
  423db2:	50                   	push   eax
  423db3:	51                   	push   ecx
  423db4:	e8 a6 dc fd ff       	call   0x401a5f
  423db9:	8d 94 24 ac 00 00 00 	lea    edx,[esp+0xac]
  423dc0:	55                   	push   ebp
  423dc1:	52                   	push   edx
  423dc2:	8d 84 24 14 01 00 00 	lea    eax,[esp+0x114]
  423dc9:	53                   	push   ebx
  423dca:	8d 4c 24 7c          	lea    ecx,[esp+0x7c]
  423dce:	50                   	push   eax
  423dcf:	51                   	push   ecx
  423dd0:	e8 85 d2 fd ff       	call   0x40105a
  423dd5:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  423dd9:	d9 47 f4             	fld    DWORD PTR [edi-0xc]
  423ddc:	d9 e1                	fabs
  423dde:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  423de2:	d8 c9                	fmul   st,st(1)
  423de4:	83 c4 28             	add    esp,0x28
  423de7:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  423deb:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  423def:	d8 54 24 10          	fcom   DWORD PTR [esp+0x10]
  423df3:	df e0                	fnstsw ax
  423df5:	f6 c4 01             	test   ah,0x1
  423df8:	74 12                	je     0x423e0c
  423dfa:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  423dfe:	8b 54 24 24          	mov    edx,DWORD PTR [esp+0x24]
  423e02:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  423e06:	89 54 24 34          	mov    DWORD PTR [esp+0x34],edx
  423e0a:	eb 2a                	jmp    0x423e36
  423e0c:	d8 5c 24 10          	fcomp  DWORD PTR [esp+0x10]
  423e10:	df e0                	fnstsw ax
  423e12:	f6 c4 40             	test   ah,0x40
  423e15:	74 19                	je     0x423e30
  423e17:	d8 54 24 20          	fcom   DWORD PTR [esp+0x20]
  423e1b:	df e0                	fnstsw ax
  423e1d:	f6 c4 01             	test   ah,0x1
  423e20:	74 12                	je     0x423e34
  423e22:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
  423e26:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  423e2a:	89 44 24 34          	mov    DWORD PTR [esp+0x34],eax
  423e2e:	eb 06                	jmp    0x423e36
  423e30:	dd d8                	fstp   st(0)
  423e32:	eb 02                	jmp    0x423e36
  423e34:	dd d8                	fstp   st(0)
  423e36:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
  423e3a:	8b 4c 24 28          	mov    ecx,DWORD PTR [esp+0x28]
  423e3e:	40                   	inc    eax
  423e3f:	83 c7 24             	add    edi,0x24
  423e42:	3b c1                	cmp    eax,ecx
  423e44:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  423e48:	0f 8c 40 fe ff ff    	jl     0x423c8e
  423e4e:	8b 54 24 34          	mov    edx,DWORD PTR [esp+0x34]
  423e52:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  423e56:	33 db                	xor    ebx,ebx
  423e58:	c7 44 24 2c 01 00 00 	mov    DWORD PTR [esp+0x2c],0x1
  423e5f:	00 
  423e60:	85 d2                	test   edx,edx
  423e62:	0f 9c c3             	setl   bl
  423e65:	4b                   	dec    ebx
  423e66:	c7 84 24 38 02 00 00 	mov    DWORD PTR [esp+0x238],0x0
  423e6d:	00 00 00 00 
  423e71:	3b d8                	cmp    ebx,eax
  423e73:	0f 8d 32 03 00 00    	jge    0x4241ab
  423e79:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
  423e7d:	83 fb ff             	cmp    ebx,0xffffffff
  423e80:	74 02                	je     0x423e84
  423e82:	8b c3                	mov    eax,ebx
  423e84:	8a 8c 04 b8 01 00 00 	mov    cl,BYTE PTR [esp+eax*1+0x1b8]
  423e8b:	c7 84 9c 3c 02 00 00 	mov    DWORD PTR [esp+ebx*4+0x23c],0x0
  423e92:	00 00 00 00 
  423e96:	84 c9                	test   cl,cl
  423e98:	0f 85 00 03 00 00    	jne    0x42419e
  423e9e:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423ea4:	d8 05 5c f6 4c 00    	fadd   DWORD PTR ds:0x4cf65c
  423eaa:	8d 0c c0             	lea    ecx,[eax+eax*8]
  423ead:	c6 84 04 b8 01 00 00 	mov    BYTE PTR [esp+eax*1+0x1b8],0x1
  423eb4:	01 
  423eb5:	8b 84 8c 58 0a 00 00 	mov    eax,DWORD PTR [esp+ecx*4+0xa58]
  423ebc:	51                   	push   ecx
  423ebd:	8d bc 8c 4c 0a 00 00 	lea    edi,[esp+ecx*4+0xa4c]
  423ec4:	d9 1c 24             	fstp   DWORD PTR [esp]
  423ec7:	8a 50 18             	mov    dl,BYTE PTR [eax+0x18]
  423eca:	51                   	push   ecx
  423ecb:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423ed1:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  423ed7:	8b 4f 14             	mov    ecx,DWORD PTR [edi+0x14]
  423eda:	c1 ea 06             	shr    edx,0x6
  423edd:	83 e2 01             	and    edx,0x1
  423ee0:	d9 1c 24             	fstp   DWORD PTR [esp]
  423ee3:	83 c2 03             	add    edx,0x3
  423ee6:	51                   	push   ecx
  423ee7:	89 54 24 3c          	mov    DWORD PTR [esp+0x3c],edx
  423eeb:	8d 94 24 a4 00 00 00 	lea    edx,[esp+0xa4]
  423ef2:	50                   	push   eax
  423ef3:	52                   	push   edx
  423ef4:	e8 ce d7 fd ff       	call   0x4016c7
  423ef9:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423eff:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  423f05:	83 c4 10             	add    esp,0x10
  423f08:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  423f0c:	8b 47 14             	mov    eax,DWORD PTR [edi+0x14]
  423f0f:	8d 94 24 fc 00 00 00 	lea    edx,[esp+0xfc]
  423f16:	d9 1c 24             	fstp   DWORD PTR [esp]
  423f19:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423f1f:	d8 05 64 f6 4c 00    	fadd   DWORD PTR ds:0x4cf664
  423f25:	51                   	push   ecx
  423f26:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  423f29:	d9 1c 24             	fstp   DWORD PTR [esp]
  423f2c:	50                   	push   eax
  423f2d:	51                   	push   ecx
  423f2e:	52                   	push   edx
  423f2f:	e8 93 d7 fd ff       	call   0x4016c7
  423f34:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423f3a:	d8 05 5c f6 4c 00    	fadd   DWORD PTR ds:0x4cf65c
  423f40:	83 c4 10             	add    esp,0x10
  423f43:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  423f47:	8b 47 14             	mov    eax,DWORD PTR [edi+0x14]
  423f4a:	8d 94 24 5c 01 00 00 	lea    edx,[esp+0x15c]
  423f51:	d9 1c 24             	fstp   DWORD PTR [esp]
  423f54:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  423f5a:	d8 05 64 f6 4c 00    	fadd   DWORD PTR ds:0x4cf664
  423f60:	51                   	push   ecx
  423f61:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  423f64:	d9 1c 24             	fstp   DWORD PTR [esp]
  423f67:	50                   	push   eax
  423f68:	51                   	push   ecx
  423f69:	52                   	push   edx
  423f6a:	e8 58 d7 fd ff       	call   0x4016c7
  423f6f:	8b 54 24 24          	mov    edx,DWORD PTR [esp+0x24]
  423f73:	8b e8                	mov    ebp,eax
  423f75:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
  423f79:	56                   	push   esi
  423f7a:	8d 8c 24 10 01 00 00 	lea    ecx,[esp+0x110]
  423f81:	50                   	push   eax
  423f82:	51                   	push   ecx
  423f83:	8d 84 24 b8 00 00 00 	lea    eax,[esp+0xb8]
  423f8a:	52                   	push   edx
  423f8b:	50                   	push   eax
  423f8c:	e8 5d e7 fd ff       	call   0x4026ee
  423f91:	83 c4 28             	add    esp,0x28
  423f94:	85 c0                	test   eax,eax
  423f96:	0f 84 02 02 00 00    	je     0x42419e
  423f9c:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
  423fa0:	85 c9                	test   ecx,ecx
  423fa2:	7e 27                	jle    0x423fcb
  423fa4:	8d 84 24 00 01 00 00 	lea    eax,[esp+0x100]
  423fab:	d9 40 f8             	fld    DWORD PTR [eax-0x8]
  423fae:	d8 26                	fsub   DWORD PTR [esi]
  423fb0:	83 c0 0c             	add    eax,0xc
  423fb3:	49                   	dec    ecx
  423fb4:	d9 58 ec             	fstp   DWORD PTR [eax-0x14]
  423fb7:	d9 40 f0             	fld    DWORD PTR [eax-0x10]
  423fba:	d8 66 04             	fsub   DWORD PTR [esi+0x4]
  423fbd:	d9 58 f0             	fstp   DWORD PTR [eax-0x10]
  423fc0:	d9 40 f4             	fld    DWORD PTR [eax-0xc]
  423fc3:	d8 66 08             	fsub   DWORD PTR [esi+0x8]
  423fc6:	d9 58 f4             	fstp   DWORD PTR [eax-0xc]
  423fc9:	75 e0                	jne    0x423fab
  423fcb:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
  423fcf:	85 c9                	test   ecx,ecx
  423fd1:	7e 27                	jle    0x423ffa
  423fd3:	8d 84 24 a0 00 00 00 	lea    eax,[esp+0xa0]
  423fda:	d9 40 f8             	fld    DWORD PTR [eax-0x8]
  423fdd:	d8 26                	fsub   DWORD PTR [esi]
  423fdf:	83 c0 0c             	add    eax,0xc
  423fe2:	49                   	dec    ecx
  423fe3:	d9 58 ec             	fstp   DWORD PTR [eax-0x14]
  423fe6:	d9 40 f0             	fld    DWORD PTR [eax-0x10]
  423fe9:	d8 66 04             	fsub   DWORD PTR [esi+0x4]
  423fec:	d9 58 f0             	fstp   DWORD PTR [eax-0x10]
  423fef:	d9 40 f4             	fld    DWORD PTR [eax-0xc]
  423ff2:	d8 66 08             	fsub   DWORD PTR [esi+0x8]
  423ff5:	d9 58 f4             	fstp   DWORD PTR [eax-0xc]
  423ff8:	75 e0                	jne    0x423fda
  423ffa:	85 ed                	test   ebp,ebp
  423ffc:	7e 29                	jle    0x424027
  423ffe:	8d 84 24 60 01 00 00 	lea    eax,[esp+0x160]
  424005:	8b cd                	mov    ecx,ebp
  424007:	d9 40 f8             	fld    DWORD PTR [eax-0x8]
  42400a:	d8 26                	fsub   DWORD PTR [esi]
  42400c:	83 c0 0c             	add    eax,0xc
  42400f:	49                   	dec    ecx
  424010:	d9 58 ec             	fstp   DWORD PTR [eax-0x14]
  424013:	d9 40 f0             	fld    DWORD PTR [eax-0x10]
  424016:	d8 66 04             	fsub   DWORD PTR [esi+0x4]
  424019:	d9 58 f0             	fstp   DWORD PTR [eax-0x10]
  42401c:	d9 40 f4             	fld    DWORD PTR [eax-0xc]
  42401f:	d8 66 08             	fsub   DWORD PTR [esi+0x8]
  424022:	d9 58 f4             	fstp   DWORD PTR [eax-0xc]
  424025:	75 e0                	jne    0x424007
  424027:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  42402a:	8d 84 24 58 01 00 00 	lea    eax,[esp+0x158]
  424031:	8a 51 18             	mov    dl,BYTE PTR [ecx+0x18]
  424034:	8d 4c 24 14          	lea    ecx,[esp+0x14]
  424038:	c1 ea 07             	shr    edx,0x7
  42403b:	83 e2 01             	and    edx,0x1
  42403e:	52                   	push   edx
  42403f:	57                   	push   edi
  424040:	55                   	push   ebp
  424041:	50                   	push   eax
  424042:	51                   	push   ecx
  424043:	e8 17 da fd ff       	call   0x401a5f
  424048:	83 c4 14             	add    esp,0x14
  42404b:	83 fb ff             	cmp    ebx,0xffffffff
  42404e:	c7 84 9c 3c 02 00 00 	mov    DWORD PTR [esp+ebx*4+0x23c],0x1
  424055:	01 00 00 00 
  424059:	0f 8e bc 00 00 00    	jle    0x42411b
  42405f:	8d 8c 24 3c 04 00 00 	lea    ecx,[esp+0x43c]
  424066:	8d 94 24 38 02 00 00 	lea    edx,[esp+0x238]
  42406d:	8d 6b 01             	lea    ebp,[ebx+0x1]
  424070:	83 3a 00             	cmp    DWORD PTR [edx],0x0
  424073:	0f 84 95 00 00 00    	je     0x42410e
  424079:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  42407d:	d8 49 08             	fmul   DWORD PTR [ecx+0x8]
  424080:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  424084:	d8 09                	fmul   DWORD PTR [ecx]
  424086:	de c1                	faddp  st(1),st
  424088:	dc 15 80 72 4c 00    	fcom   QWORD PTR ds:0x4c7280
  42408e:	df e0                	fnstsw ax
  424090:	f6 c4 01             	test   ah,0x1
  424093:	74 77                	je     0x42410c
  424095:	dc 1d f8 75 4c 00    	fcomp  QWORD PTR ds:0x4c75f8
  42409b:	df e0                	fnstsw ax
  42409d:	f6 c4 41             	test   ah,0x41
  4240a0:	75 6c                	jne    0x42410e
  4240a2:	d9 01                	fld    DWORD PTR [ecx]
  4240a4:	8b 41 08             	mov    eax,DWORD PTR [ecx+0x8]
  4240a7:	c7 44 24 3c 00 00 00 	mov    DWORD PTR [esp+0x3c],0x0
  4240ae:	00 
  4240af:	d9 e0                	fchs
  4240b1:	d9 54 24 40          	fst    DWORD PTR [esp+0x40]
  4240b5:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  4240b9:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
  4240bd:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  4240c1:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  4240c5:	de c1                	faddp  st(1),st
  4240c7:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  4240cd:	df e0                	fnstsw ax
  4240cf:	f6 c4 01             	test   ah,0x1
  4240d2:	75 1a                	jne    0x4240ee
  4240d4:	8b 44 24 38          	mov    eax,DWORD PTR [esp+0x38]
  4240d8:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  4240dc:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
  4240e0:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  4240e4:	8b 44 24 40          	mov    eax,DWORD PTR [esp+0x40]
  4240e8:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  4240ec:	eb 20                	jmp    0x42410e
  4240ee:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  4240f2:	d9 e0                	fchs
  4240f4:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4240f8:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  4240fc:	d9 e0                	fchs
  4240fe:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  424102:	c7 44 24 18 00 00 00 	mov    DWORD PTR [esp+0x18],0x0
  424109:	00 
  42410a:	eb 02                	jmp    0x42410e
  42410c:	dd d8                	fstp   st(0)
  42410e:	83 c2 04             	add    edx,0x4
  424111:	83 c1 0c             	add    ecx,0xc
  424114:	4d                   	dec    ebp
  424115:	0f 85 55 ff ff ff    	jne    0x424070
  42411b:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  42411f:	8d 0c 5b             	lea    ecx,[ebx+ebx*2]
  424122:	8d 94 8c 48 04 00 00 	lea    edx,[esp+ecx*4+0x448]
  424129:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  42412d:	89 02                	mov    DWORD PTR [edx],eax
  42412f:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
  424133:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  424136:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
  42413a:	51                   	push   ecx
  42413b:	8d 8c 24 9c 00 00 00 	lea    ecx,[esp+0x9c]
  424142:	89 42 08             	mov    DWORD PTR [edx+0x8],eax
  424145:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  424149:	8d 94 24 fc 00 00 00 	lea    edx,[esp+0xfc]
  424150:	52                   	push   edx
  424151:	50                   	push   eax
  424152:	8d 54 24 20          	lea    edx,[esp+0x20]
  424156:	51                   	push   ecx
  424157:	52                   	push   edx
  424158:	e8 fd ce fd ff       	call   0x40105a
  42415d:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  424161:	d8 c9                	fmul   st,st(1)
  424163:	8b 44 24 40          	mov    eax,DWORD PTR [esp+0x40]
  424167:	8d 4c 24 28          	lea    ecx,[esp+0x28]
  42416b:	50                   	push   eax
  42416c:	51                   	push   ecx
  42416d:	d8 06                	fadd   DWORD PTR [esi]
  42416f:	57                   	push   edi
  424170:	d9 1e                	fstp   DWORD PTR [esi]
  424172:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  424176:	d8 c9                	fmul   st,st(1)
  424178:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  42417b:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  42417e:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  424182:	d8 c9                	fmul   st,st(1)
  424184:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  424187:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  42418a:	dd d8                	fstp   st(0)
  42418c:	ff 94 24 8c 1c 00 00 	call   DWORD PTR [esp+0x1c8c]
  424193:	83 c4 20             	add    esp,0x20
  424196:	c7 44 24 2c 00 00 00 	mov    DWORD PTR [esp+0x2c],0x0
  42419d:	00 
  42419e:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  4241a2:	43                   	inc    ebx
  4241a3:	3b d8                	cmp    ebx,eax
  4241a5:	0f 8c ce fc ff ff    	jl     0x423e79
  4241ab:	d9 84 24 50 1c 00 00 	fld    DWORD PTR [esp+0x1c50]
  4241b2:	d8 25 7c 70 4c 00    	fsub   DWORD PTR ds:0x4c707c
  4241b8:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  4241bc:	33 ed                	xor    ebp,ebp
  4241be:	85 c0                	test   eax,eax
  4241c0:	d9 1d 58 f6 4c 00    	fstp   DWORD PTR ds:0x4cf658
  4241c6:	0f 8e a6 00 00 00    	jle    0x424272
  4241cc:	8d bc 24 58 0a 00 00 	lea    edi,[esp+0xa58]
  4241d3:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  4241d9:	d8 05 5c f6 4c 00    	fadd   DWORD PTR ds:0x4cf65c
  4241df:	51                   	push   ecx
  4241e0:	8b 57 04             	mov    edx,DWORD PTR [edi+0x4]
  4241e3:	8b 07                	mov    eax,DWORD PTR [edi]
  4241e5:	d9 1c 24             	fstp   DWORD PTR [esp]
  4241e8:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  4241ee:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  4241f4:	51                   	push   ecx
  4241f5:	8d 8c 24 a0 00 00 00 	lea    ecx,[esp+0xa0]
  4241fc:	d9 1c 24             	fstp   DWORD PTR [esp]
  4241ff:	52                   	push   edx
  424200:	50                   	push   eax
  424201:	51                   	push   ecx
  424202:	e8 c0 d4 fd ff       	call   0x4016c7
  424207:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  42420d:	d8 05 60 f6 4c 00    	fadd   DWORD PTR ds:0x4cf660
  424213:	83 c4 10             	add    esp,0x10
  424216:	8b 57 04             	mov    edx,DWORD PTR [edi+0x4]
  424219:	8b d8                	mov    ebx,eax
  42421b:	8b 07                	mov    eax,DWORD PTR [edi]
  42421d:	d9 1c 24             	fstp   DWORD PTR [esp]
  424220:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  424226:	d8 05 64 f6 4c 00    	fadd   DWORD PTR ds:0x4cf664
  42422c:	51                   	push   ecx
  42422d:	8d 8c 24 60 01 00 00 	lea    ecx,[esp+0x160]
  424234:	d9 1c 24             	fstp   DWORD PTR [esp]
  424237:	52                   	push   edx
  424238:	50                   	push   eax
  424239:	51                   	push   ecx
  42423a:	e8 88 d4 fd ff       	call   0x4016c7
  42423f:	56                   	push   esi
  424240:	8d 94 24 70 01 00 00 	lea    edx,[esp+0x170]
  424247:	50                   	push   eax
  424248:	52                   	push   edx
  424249:	8d 84 24 b8 00 00 00 	lea    eax,[esp+0xb8]
  424250:	53                   	push   ebx
  424251:	50                   	push   eax
  424252:	e8 97 e4 fd ff       	call   0x4026ee
  424257:	83 c4 28             	add    esp,0x28
  42425a:	85 c0                	test   eax,eax
  42425c:	0f 85 32 01 00 00    	jne    0x424394
  424262:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  424266:	45                   	inc    ebp
  424267:	83 c7 24             	add    edi,0x24
  42426a:	3b e8                	cmp    ebp,eax
  42426c:	0f 8c 61 ff ff ff    	jl     0x4241d3
  424272:	8b 84 24 60 1c 00 00 	mov    eax,DWORD PTR [esp+0x1c60]
  424279:	d9 00                	fld    DWORD PTR [eax]
  42427b:	d8 06                	fadd   DWORD PTR [esi]
  42427d:	d9 1d 44 39 52 00    	fstp   DWORD PTR ds:0x523944
  424283:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  424286:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  424289:	d9 1d 48 39 52 00    	fstp   DWORD PTR ds:0x523948
  42428f:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  424292:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  424295:	8b 44 24 44          	mov    eax,DWORD PTR [esp+0x44]
  424299:	85 c0                	test   eax,eax
  42429b:	d9 1d 4c 39 52 00    	fstp   DWORD PTR ds:0x52394c
  4242a1:	7c 42                	jl     0x4242e5
  4242a3:	8d 0c c0             	lea    ecx,[eax+eax*8]
  4242a6:	8d 54 24 68          	lea    edx,[esp+0x68]
  4242aa:	8d 9c 04 b8 01 00 00 	lea    ebx,[esp+eax*1+0x1b8]
  4242b1:	52                   	push   edx
  4242b2:	8d bc 8c 4c 0a 00 00 	lea    edi,[esp+ecx*4+0xa4c]
  4242b9:	53                   	push   ebx
  4242ba:	57                   	push   edi
  4242bb:	e8 f0 03 00 00       	call   0x4246b0
  4242c0:	83 c4 0c             	add    esp,0xc
  4242c3:	84 c0                	test   al,al
  4242c5:	74 1b                	je     0x4242e2
  4242c7:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  4242ca:	d8 64 24 68          	fsub   DWORD PTR [esp+0x68]
  4242ce:	6a 02                	push   0x2
  4242d0:	6a 00                	push   0x0
  4242d2:	57                   	push   edi
  4242d3:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  4242d6:	ff 94 24 78 1c 00 00 	call   DWORD PTR [esp+0x1c78]
  4242dd:	83 c4 0c             	add    esp,0xc
  4242e0:	eb 71                	jmp    0x424353
  4242e2:	c6 03 01             	mov    BYTE PTR [ebx],0x1
  4242e5:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  4242e9:	33 db                	xor    ebx,ebx
  4242eb:	85 c0                	test   eax,eax
  4242ed:	7e 64                	jle    0x424353
  4242ef:	8b ac 24 6c 1c 00 00 	mov    ebp,DWORD PTR [esp+0x1c6c]
  4242f6:	8d bc 24 48 0a 00 00 	lea    edi,[esp+0xa48]
  4242fd:	8a 8c 1c b8 01 00 00 	mov    cl,BYTE PTR [esp+ebx*1+0x1b8]
  424304:	8d 84 1c b8 01 00 00 	lea    eax,[esp+ebx*1+0x1b8]
  42430b:	80 f9 02             	cmp    cl,0x2
  42430e:	75 37                	jne    0x424347
  424310:	8d 4c 24 2c          	lea    ecx,[esp+0x2c]
  424314:	51                   	push   ecx
  424315:	50                   	push   eax
  424316:	57                   	push   edi
  424317:	e8 94 03 00 00       	call   0x4246b0
  42431c:	83 c4 0c             	add    esp,0xc
  42431f:	84 c0                	test   al,al
  424321:	74 24                	je     0x424347
  424323:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  424326:	d8 64 24 2c          	fsub   DWORD PTR [esp+0x2c]
  42432a:	6a 02                	push   0x2
  42432c:	6a 00                	push   0x0
  42432e:	57                   	push   edi
  42432f:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  424332:	d9 05 48 39 52 00    	fld    DWORD PTR ds:0x523948
  424338:	d8 64 24 38          	fsub   DWORD PTR [esp+0x38]
  42433c:	d9 1d 48 39 52 00    	fstp   DWORD PTR ds:0x523948
  424342:	ff d5                	call   ebp
  424344:	83 c4 0c             	add    esp,0xc
  424347:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  42434b:	43                   	inc    ebx
  42434c:	83 c7 24             	add    edi,0x24
  42434f:	3b d8                	cmp    ebx,eax
  424351:	7c aa                	jl     0x4242fd
  424353:	8b 94 24 50 1c 00 00 	mov    edx,DWORD PTR [esp+0x1c50]
  42435a:	89 15 58 f6 4c 00    	mov    DWORD PTR ds:0x4cf658,edx
  424360:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  424363:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  424366:	d9 06                	fld    DWORD PTR [esi]
  424368:	d9 c2                	fld    st(2)
  42436a:	de cb                	fmulp  st(3),st
  42436c:	d9 c1                	fld    st(1)
  42436e:	d8 ca                	fmul   st,st(2)
  424370:	de c3                	faddp  st(3),st
  424372:	d9 c0                	fld    st(0)
  424374:	d8 c9                	fmul   st,st(1)
  424376:	de c3                	faddp  st(3),st
  424378:	d9 ca                	fxch   st(2)
  42437a:	d9 fa                	fsqrt
  42437c:	d9 ca                	fxch   st(2)
  42437e:	dd d8                	fstp   st(0)
  424380:	dd d8                	fstp   st(0)
  424382:	d9 84 24 50 1c 00 00 	fld    DWORD PTR [esp+0x1c50]
  424389:	dc c0                	fadd   st(0),st
  42438b:	de d9                	fcompp
  42438d:	df e0                	fnstsw ax
  42438f:	f6 c4 41             	test   ah,0x41
  424392:	74 0d                	je     0x4243a1
  424394:	5f                   	pop    edi
  424395:	5e                   	pop    esi
  424396:	5d                   	pop    ebp
  424397:	33 c0                	xor    eax,eax
  424399:	5b                   	pop    ebx
  42439a:	81 c4 38 1c 00 00    	add    esp,0x1c38
