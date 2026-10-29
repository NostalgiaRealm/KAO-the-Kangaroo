
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047b830 <.text+0x7a830>:
  47b830:	81 ec 8c 00 00 00    	sub    esp,0x8c
  47b836:	53                   	push   ebx
  47b837:	55                   	push   ebp
  47b838:	56                   	push   esi
  47b839:	8b b4 24 9c 00 00 00 	mov    esi,DWORD PTR [esp+0x9c]
  47b840:	33 db                	xor    ebx,ebx
  47b842:	57                   	push   edi
  47b843:	8b 06                	mov    eax,DWORD PTR [esi]
  47b845:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  47b848:	3b c1                	cmp    eax,ecx
  47b84a:	89 5c 24 10          	mov    DWORD PTR [esp+0x10],ebx
  47b84e:	7d 33                	jge    0x47b883
  47b850:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47b856:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  47b85c:	3b ca                	cmp    ecx,edx
  47b85e:	7e 23                	jle    0x47b883
  47b860:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  47b863:	8d 04 40             	lea    eax,[eax+eax*2]
  47b866:	c1 e0 05             	shl    eax,0x5
  47b869:	8d 56 1c             	lea    edx,[esi+0x1c]
  47b86c:	03 c7                	add    eax,edi
  47b86e:	52                   	push   edx
  47b86f:	50                   	push   eax
  47b870:	e8 a7 77 f8 ff       	call   0x40301c
  47b875:	8b 06                	mov    eax,DWORD PTR [esi]
  47b877:	83 c4 08             	add    esp,0x8
  47b87a:	40                   	inc    eax
  47b87b:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  47b881:	89 06                	mov    DWORD PTR [esi],eax
  47b883:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47b889:	8b 06                	mov    eax,DWORD PTR [esi]
  47b88b:	41                   	inc    ecx
  47b88c:	33 ed                	xor    ebp,ebp
  47b88e:	3b c3                	cmp    eax,ebx
  47b890:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  47b896:	0f 86 f4 01 00 00    	jbe    0x47ba90
  47b89c:	33 ff                	xor    edi,edi
  47b89e:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47b8a1:	8d 04 0f             	lea    eax,[edi+ecx*1]
  47b8a4:	8b 4c 0f 54          	mov    ecx,DWORD PTR [edi+ecx*1+0x54]
  47b8a8:	83 f9 ff             	cmp    ecx,0xffffffff
  47b8ab:	75 09                	jne    0x47b8b6
  47b8ad:	ff 44 24 10          	inc    DWORD PTR [esp+0x10]
  47b8b1:	e9 cc 01 00 00       	jmp    0x47ba82
  47b8b6:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47b8b9:	d8 00                	fadd   DWORD PTR [eax]
  47b8bb:	d9 18                	fstp   DWORD PTR [eax]
  47b8bd:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47b8c0:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47b8c3:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47b8c6:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47b8c9:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47b8cc:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47b8cf:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47b8d2:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47b8d5:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47b8d8:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47b8db:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47b8de:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47b8e1:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47b8e4:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47b8e7:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47b8ea:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  47b8ed:	41                   	inc    ecx
  47b8ee:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  47b8f1:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47b8f4:	d9 44 17 04          	fld    DWORD PTR [edi+edx*1+0x4]
  47b8f8:	d8 5c 17 34          	fcomp  DWORD PTR [edi+edx*1+0x34]
  47b8fc:	8d 0c 17             	lea    ecx,[edi+edx*1]
  47b8ff:	df e0                	fnstsw ax
  47b901:	f6 c4 01             	test   ah,0x1
  47b904:	0f 85 b5 00 00 00    	jne    0x47b9bf
  47b90a:	39 5e 64             	cmp    DWORD PTR [esi+0x64],ebx
  47b90d:	75 72                	jne    0x47b981
  47b90f:	8b c1                	mov    eax,ecx
  47b911:	8b 10                	mov    edx,DWORD PTR [eax]
  47b913:	89 54 24 34          	mov    DWORD PTR [esp+0x34],edx
  47b917:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  47b91a:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  47b91e:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47b921:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  47b925:	8b 51 34             	mov    edx,DWORD PTR [ecx+0x34]
  47b928:	8b c1                	mov    eax,ecx
  47b92a:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  47b92e:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  47b931:	8b 10                	mov    edx,DWORD PTR [eax]
  47b933:	d8 0d 54 71 4c 00    	fmul   DWORD PTR ds:0x4c7154
  47b939:	89 54 24 34          	mov    DWORD PTR [esp+0x34],edx
  47b93d:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  47b940:	89 54 24 38          	mov    DWORD PTR [esp+0x38],edx
  47b944:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47b947:	d8 0d ec 74 4c 00    	fmul   DWORD PTR ds:0x4c74ec
  47b94d:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  47b951:	8b 49 34             	mov    ecx,DWORD PTR [ecx+0x34]
  47b954:	89 4c 24 38          	mov    DWORD PTR [esp+0x38],ecx
  47b958:	c7 44 24 68 02 00 00 	mov    DWORD PTR [esp+0x68],0x2
  47b95f:	00 
  47b960:	e8 db 76 03 00       	call   0x4b3040
  47b965:	8d 54 24 34          	lea    edx,[esp+0x34]
  47b969:	53                   	push   ebx
  47b96a:	52                   	push   edx
  47b96b:	6a 06                	push   0x6
  47b96d:	89 44 24 78          	mov    DWORD PTR [esp+0x78],eax
  47b971:	c7 44 24 7c 0a 00 00 	mov    DWORD PTR [esp+0x7c],0xa
  47b978:	00 
  47b979:	e8 92 c0 ff ff       	call   0x477a10
  47b97e:	83 c4 0c             	add    esp,0xc
  47b981:	39 5e 5c             	cmp    DWORD PTR [esi+0x5c],ebx
  47b984:	75 16                	jne    0x47b99c
  47b986:	8d 46 1c             	lea    eax,[esi+0x1c]
  47b989:	8b cf                	mov    ecx,edi
  47b98b:	50                   	push   eax
  47b98c:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47b98f:	03 c8                	add    ecx,eax
  47b991:	51                   	push   ecx
  47b992:	e8 85 76 f8 ff       	call   0x40301c
  47b997:	83 c4 08             	add    esp,0x8
  47b99a:	eb 23                	jmp    0x47b9bf
  47b99c:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47b99f:	8b 44 17 54          	mov    eax,DWORD PTR [edi+edx*1+0x54]
  47b9a3:	83 f8 ff             	cmp    eax,0xffffffff
  47b9a6:	74 17                	je     0x47b9bf
  47b9a8:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  47b9ab:	80 e1 fe             	and    cl,0xfe
  47b9ae:	80 c9 02             	or     cl,0x2
  47b9b1:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  47b9b4:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47b9b7:	c7 44 17 54 ff ff ff 	mov    DWORD PTR [edi+edx*1+0x54],0xffffffff
  47b9be:	ff 
  47b9bf:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47b9c2:	03 c7                	add    eax,edi
  47b9c4:	8b c8                	mov    ecx,eax
  47b9c6:	8b 11                	mov    edx,DWORD PTR [ecx]
  47b9c8:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  47b9cc:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  47b9cf:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  47b9d2:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  47b9d6:	8b 48 54             	mov    ecx,DWORD PTR [eax+0x54]
  47b9d9:	83 f9 ff             	cmp    ecx,0xffffffff
  47b9dc:	0f 84 a0 00 00 00    	je     0x47ba82
  47b9e2:	db 40 48             	fild   DWORD PTR [eax+0x48]
  47b9e5:	8b dd                	mov    ebx,ebp
  47b9e7:	c7 44 24 28 00 00 00 	mov    DWORD PTR [esp+0x28],0x0
  47b9ee:	00 
  47b9ef:	83 e3 01             	and    ebx,0x1
  47b9f2:	c7 44 24 30 00 00 00 	mov    DWORD PTR [esp+0x30],0x0
  47b9f9:	00 
  47b9fa:	dc 0d 68 79 4c 00    	fmul   QWORD PTR ds:0x4c7968
  47ba00:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
  47ba04:	8d 5d ff             	lea    ebx,[ebp-0x1]
  47ba07:	83 e3 01             	and    ebx,0x1
  47ba0a:	d9 ff                	fcos
  47ba0c:	89 5c 24 2c          	mov    DWORD PTR [esp+0x2c],ebx
  47ba10:	d9 40 3c             	fld    DWORD PTR [eax+0x3c]
  47ba13:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  47ba19:	de c9                	fmulp  st(1),st
  47ba1b:	df 6c 24 24          	fild   QWORD PTR [esp+0x24]
  47ba1f:	d8 c9                	fmul   st,st(1)
  47ba21:	d8 44 24 14          	fadd   DWORD PTR [esp+0x14]
  47ba25:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  47ba29:	df 6c 24 2c          	fild   QWORD PTR [esp+0x2c]
  47ba2d:	8b 5c 24 14          	mov    ebx,DWORD PTR [esp+0x14]
  47ba31:	d8 c9                	fmul   st,st(1)
  47ba33:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  47ba37:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  47ba3b:	dd d8                	fstp   st(0)
  47ba3d:	d9 40 3c             	fld    DWORD PTR [eax+0x3c]
  47ba40:	d8 0d f4 74 4c 00    	fmul   DWORD PTR ds:0x4c74f4
  47ba46:	d9 54 24 20          	fst    DWORD PTR [esp+0x20]
  47ba4a:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  47ba4e:	d9 59 1c             	fstp   DWORD PTR [ecx+0x1c]
  47ba51:	89 41 20             	mov    DWORD PTR [ecx+0x20],eax
  47ba54:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47ba57:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  47ba5b:	8d 48 0c             	lea    ecx,[eax+0xc]
  47ba5e:	89 58 0c             	mov    DWORD PTR [eax+0xc],ebx
  47ba61:	33 db                	xor    ebx,ebx
  47ba63:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  47ba67:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  47ba6b:	89 51 04             	mov    DWORD PTR [ecx+0x4],edx
  47ba6e:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  47ba72:	66 89 58 3c          	mov    WORD PTR [eax+0x3c],bx
  47ba76:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  47ba79:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  47ba7c:	80 c9 1c             	or     cl,0x1c
  47ba7f:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  47ba82:	8b 06                	mov    eax,DWORD PTR [esi]
  47ba84:	45                   	inc    ebp
  47ba85:	83 c7 60             	add    edi,0x60
  47ba88:	3b e8                	cmp    ebp,eax
  47ba8a:	0f 82 0e fe ff ff    	jb     0x47b89e
  47ba90:	83 7e 5c 01          	cmp    DWORD PTR [esi+0x5c],0x1
  47ba94:	75 16                	jne    0x47baac
  47ba96:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  47ba9a:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  47ba9d:	3b c1                	cmp    eax,ecx
  47ba9f:	75 0b                	jne    0x47baac
  47baa1:	6a 01                	push   0x1
  47baa3:	56                   	push   esi
  47baa4:	e8 66 5a f8 ff       	call   0x40150f
  47baa9:	83 c4 08             	add    esp,0x8
  47baac:	5f                   	pop    edi
  47baad:	5e                   	pop    esi
  47baae:	5d                   	pop    ebp
  47baaf:	5b                   	pop    ebx
  47bab0:	81 c4 8c 00 00 00    	add    esp,0x8c
  47bab6:	c3                   	ret
  47bab7:	90                   	nop
  47bab8:	90                   	nop
  47bab9:	90                   	nop
  47baba:	90                   	nop
  47babb:	90                   	nop
  47babc:	90                   	nop
  47babd:	90                   	nop
  47babe:	90                   	nop
  47babf:	90                   	nop
  47bac0:	cc                   	int3
  47bac1:	cc                   	int3
  47bac2:	cc                   	int3
  47bac3:	cc                   	int3
  47bac4:	cc                   	int3
  47bac5:	cc                   	int3
  47bac6:	cc                   	int3
  47bac7:	cc                   	int3
  47bac8:	cc                   	int3
  47bac9:	cc                   	int3
  47baca:	cc                   	int3
  47bacb:	cc                   	int3
  47bacc:	cc                   	int3
  47bacd:	cc                   	int3
  47bace:	cc                   	int3
  47bacf:	cc                   	int3
  47bad0:	cc                   	int3
  47bad1:	cc                   	int3
  47bad2:	cc                   	int3
  47bad3:	cc                   	int3
  47bad4:	cc                   	int3
  47bad5:	cc                   	int3
  47bad6:	cc                   	int3
  47bad7:	cc                   	int3
  47bad8:	cc                   	int3
  47bad9:	cc                   	int3
  47bada:	cc                   	int3
  47badb:	cc                   	int3
  47badc:	cc                   	int3
  47badd:	cc                   	int3
  47bade:	cc                   	int3
  47badf:	cc                   	int3
  47bae0:	cc                   	int3
  47bae1:	cc                   	int3
  47bae2:	cc                   	int3
  47bae3:	cc                   	int3
  47bae4:	cc                   	int3
  47bae5:	cc                   	int3
  47bae6:	cc                   	int3
  47bae7:	cc                   	int3
  47bae8:	cc                   	int3
  47bae9:	cc                   	int3
  47baea:	cc                   	int3
  47baeb:	cc                   	int3
  47baec:	cc                   	int3
  47baed:	cc                   	int3
  47baee:	cc                   	int3
  47baef:	cc                   	int3
  47baf0:	cc                   	int3
  47baf1:	cc                   	int3
  47baf2:	cc                   	int3
  47baf3:	cc                   	int3
  47baf4:	cc                   	int3
  47baf5:	cc                   	int3
  47baf6:	cc                   	int3
  47baf7:	cc                   	int3
  47baf8:	cc                   	int3
  47baf9:	cc                   	int3
  47bafa:	cc                   	int3
  47bafb:	cc                   	int3
  47bafc:	cc                   	int3
  47bafd:	cc                   	int3
  47bafe:	cc                   	int3
  47baff:	cc                   	int3
  47bb00:	cc                   	int3
  47bb01:	cc                   	int3
  47bb02:	cc                   	int3
  47bb03:	cc                   	int3
  47bb04:	cc                   	int3
  47bb05:	cc                   	int3
  47bb06:	cc                   	int3
  47bb07:	cc                   	int3
  47bb08:	cc                   	int3
  47bb09:	cc                   	int3
  47bb0a:	cc                   	int3
  47bb0b:	cc                   	int3
  47bb0c:	cc                   	int3
  47bb0d:	cc                   	int3
  47bb0e:	cc                   	int3
  47bb0f:	cc                   	int3
  47bb10:	cc                   	int3
  47bb11:	cc                   	int3
  47bb12:	cc                   	int3
  47bb13:	cc                   	int3
  47bb14:	cc                   	int3
  47bb15:	cc                   	int3
  47bb16:	cc                   	int3
  47bb17:	cc                   	int3
  47bb18:	cc                   	int3
  47bb19:	cc                   	int3
  47bb1a:	cc                   	int3
  47bb1b:	cc                   	int3
  47bb1c:	cc                   	int3
  47bb1d:	cc                   	int3
  47bb1e:	cc                   	int3
  47bb1f:	cc                   	int3
  47bb20:	cc                   	int3
  47bb21:	cc                   	int3
  47bb22:	cc                   	int3
  47bb23:	cc                   	int3
  47bb24:	cc                   	int3
  47bb25:	cc                   	int3
  47bb26:	cc                   	int3
  47bb27:	cc                   	int3
  47bb28:	cc                   	int3
  47bb29:	cc                   	int3
  47bb2a:	cc                   	int3
  47bb2b:	cc                   	int3
  47bb2c:	cc                   	int3
  47bb2d:	cc                   	int3
  47bb2e:	cc                   	int3
  47bb2f:	cc                   	int3
  47bb30:	cc                   	int3
  47bb31:	cc                   	int3
  47bb32:	cc                   	int3
  47bb33:	cc                   	int3
  47bb34:	cc                   	int3
  47bb35:	cc                   	int3
  47bb36:	cc                   	int3
  47bb37:	cc                   	int3
  47bb38:	cc                   	int3
  47bb39:	cc                   	int3
  47bb3a:	cc                   	int3
  47bb3b:	cc                   	int3
  47bb3c:	cc                   	int3
  47bb3d:	cc                   	int3
  47bb3e:	cc                   	int3
  47bb3f:	cc                   	int3
  47bb40:	cc                   	int3
  47bb41:	cc                   	int3
  47bb42:	cc                   	int3
  47bb43:	cc                   	int3
  47bb44:	cc                   	int3
  47bb45:	cc                   	int3
  47bb46:	cc                   	int3
  47bb47:	cc                   	int3
  47bb48:	cc                   	int3
  47bb49:	cc                   	int3
  47bb4a:	cc                   	int3
  47bb4b:	cc                   	int3
  47bb4c:	cc                   	int3
  47bb4d:	cc                   	int3
  47bb4e:	cc                   	int3
  47bb4f:	cc                   	int3
  47bb50:	cc                   	int3
  47bb51:	cc                   	int3
  47bb52:	cc                   	int3
  47bb53:	cc                   	int3
  47bb54:	cc                   	int3
  47bb55:	cc                   	int3
  47bb56:	cc                   	int3
  47bb57:	cc                   	int3
  47bb58:	cc                   	int3
  47bb59:	cc                   	int3
  47bb5a:	cc                   	int3
  47bb5b:	cc                   	int3
  47bb5c:	cc                   	int3
  47bb5d:	cc                   	int3
  47bb5e:	cc                   	int3
  47bb5f:	cc                   	int3
  47bb60:	cc                   	int3
  47bb61:	cc                   	int3
  47bb62:	cc                   	int3
  47bb63:	cc                   	int3
  47bb64:	cc                   	int3
  47bb65:	cc                   	int3
  47bb66:	cc                   	int3
  47bb67:	cc                   	int3
  47bb68:	cc                   	int3
  47bb69:	cc                   	int3
  47bb6a:	cc                   	int3
  47bb6b:	cc                   	int3
  47bb6c:	cc                   	int3
  47bb6d:	cc                   	int3
  47bb6e:	cc                   	int3
  47bb6f:	cc                   	int3
