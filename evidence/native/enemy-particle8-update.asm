
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047c9c0 <.text+0x7b9c0>:
  47c9c0:	83 ec 0c             	sub    esp,0xc
  47c9c3:	56                   	push   esi
  47c9c4:	8b 74 24 14          	mov    esi,DWORD PTR [esp+0x14]
  47c9c8:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  47c9ce:	8b 8e 84 00 00 00    	mov    ecx,DWORD PTR [esi+0x84]
  47c9d4:	42                   	inc    edx
  47c9d5:	8b c2                	mov    eax,edx
  47c9d7:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  47c9dd:	3b c1                	cmp    eax,ecx
  47c9df:	7c 10                	jl     0x47c9f1
  47c9e1:	6a 01                	push   0x1
  47c9e3:	56                   	push   esi
  47c9e4:	e8 26 4b f8 ff       	call   0x40150f
  47c9e9:	83 c4 08             	add    esp,0x8
  47c9ec:	5e                   	pop    esi
  47c9ed:	83 c4 0c             	add    esp,0xc
  47c9f0:	c3                   	ret
  47c9f1:	8b 06                	mov    eax,DWORD PTR [esi]
  47c9f3:	33 d2                	xor    edx,edx
  47c9f5:	3b c2                	cmp    eax,edx
  47c9f7:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  47c9fb:	0f 86 17 01 00 00    	jbe    0x47cb18
  47ca01:	53                   	push   ebx
  47ca02:	55                   	push   ebp
  47ca03:	57                   	push   edi
  47ca04:	33 ff                	xor    edi,edi
  47ca06:	eb 02                	jmp    0x47ca0a
  47ca08:	33 d2                	xor    edx,edx
  47ca0a:	8b 5e 14             	mov    ebx,DWORD PTR [esi+0x14]
  47ca0d:	8b c7                	mov    eax,edi
  47ca0f:	03 c3                	add    eax,ebx
  47ca11:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47ca14:	d8 00                	fadd   DWORD PTR [eax]
  47ca16:	d9 18                	fstp   DWORD PTR [eax]
  47ca18:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47ca1b:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47ca1e:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47ca21:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47ca24:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47ca27:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47ca2a:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47ca2d:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47ca30:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47ca33:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47ca36:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47ca39:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47ca3c:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47ca3f:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47ca42:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47ca45:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  47ca48:	41                   	inc    ecx
  47ca49:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  47ca4c:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47ca4f:	db 44 07 48          	fild   DWORD PTR [edi+eax*1+0x48]
  47ca53:	8d 0c 07             	lea    ecx,[edi+eax*1]
  47ca56:	8b c1                	mov    eax,ecx
  47ca58:	da b6 84 00 00 00    	fidiv  DWORD PTR [esi+0x84]
  47ca5e:	8b 18                	mov    ebx,DWORD PTR [eax]
  47ca60:	8b 68 04             	mov    ebp,DWORD PTR [eax+0x4]
  47ca63:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47ca66:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  47ca6a:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47ca70:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47ca76:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  47ca7c:	df e0                	fnstsw ax
  47ca7e:	f6 c4 01             	test   ah,0x1
  47ca81:	74 08                	je     0x47ca8b
  47ca83:	dd d8                	fstp   st(0)
  47ca85:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  47ca8b:	d9 c0                	fld    st(0)
  47ca8d:	dc 0d 88 79 4c 00    	fmul   QWORD PTR ds:0x4c7988
  47ca93:	d8 49 3c             	fmul   DWORD PTR [ecx+0x3c]
  47ca96:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  47ca99:	dc 0d e0 74 4c 00    	fmul   QWORD PTR ds:0x4c74e0
  47ca9f:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  47caa2:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  47caa5:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47caa8:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  47caac:	89 10                	mov    DWORD PTR [eax],edx
  47caae:	89 50 04             	mov    DWORD PTR [eax+0x4],edx
  47cab1:	89 50 08             	mov    DWORD PTR [eax+0x8],edx
  47cab4:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47cab7:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  47cabb:	8d 48 0c             	lea    ecx,[eax+0xc]
  47cabe:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  47cac2:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  47cac6:	66 89 50 3c          	mov    WORD PTR [eax+0x3c],dx
  47caca:	89 19                	mov    DWORD PTR [ecx],ebx
  47cacc:	8b 5c 24 18          	mov    ebx,DWORD PTR [esp+0x18]
  47cad0:	89 69 04             	mov    DWORD PTR [ecx+0x4],ebp
  47cad3:	89 59 08             	mov    DWORD PTR [ecx+0x8],ebx
  47cad6:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  47cad9:	80 c9 1c             	or     cl,0x1c
  47cadc:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  47cadf:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47cae2:	8b 5c 17 44          	mov    ebx,DWORD PTR [edi+edx*1+0x44]
  47cae6:	8d 2c 17             	lea    ebp,[edi+edx*1]
  47cae9:	81 e3 ff ff ff 00    	and    ebx,0xffffff
  47caef:	e8 4c 65 03 00       	call   0x4b3040
  47caf4:	c1 e0 18             	shl    eax,0x18
  47caf7:	0b d8                	or     ebx,eax
  47caf9:	8b 45 54             	mov    eax,DWORD PTR [ebp+0x54]
  47cafc:	83 c7 60             	add    edi,0x60
  47caff:	89 58 34             	mov    DWORD PTR [eax+0x34],ebx
  47cb02:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  47cb06:	8b 0e                	mov    ecx,DWORD PTR [esi]
  47cb08:	40                   	inc    eax
  47cb09:	3b c1                	cmp    eax,ecx
  47cb0b:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  47cb0f:	0f 82 f3 fe ff ff    	jb     0x47ca08
  47cb15:	5f                   	pop    edi
  47cb16:	5d                   	pop    ebp
  47cb17:	5b                   	pop    ebx
  47cb18:	5e                   	pop    esi
  47cb19:	83 c4 0c             	add    esp,0xc
  47cb1c:	c3                   	ret
  47cb1d:	90                   	nop
  47cb1e:	90                   	nop
  47cb1f:	90                   	nop
  47cb20:	cc                   	int3
  47cb21:	cc                   	int3
  47cb22:	cc                   	int3
  47cb23:	cc                   	int3
  47cb24:	cc                   	int3
  47cb25:	cc                   	int3
  47cb26:	cc                   	int3
  47cb27:	cc                   	int3
  47cb28:	cc                   	int3
  47cb29:	cc                   	int3
  47cb2a:	cc                   	int3
  47cb2b:	cc                   	int3
  47cb2c:	cc                   	int3
  47cb2d:	cc                   	int3
  47cb2e:	cc                   	int3
  47cb2f:	cc                   	int3
  47cb30:	cc                   	int3
  47cb31:	cc                   	int3
  47cb32:	cc                   	int3
  47cb33:	cc                   	int3
  47cb34:	cc                   	int3
  47cb35:	cc                   	int3
  47cb36:	cc                   	int3
  47cb37:	cc                   	int3
  47cb38:	cc                   	int3
  47cb39:	cc                   	int3
  47cb3a:	cc                   	int3
  47cb3b:	cc                   	int3
  47cb3c:	cc                   	int3
  47cb3d:	cc                   	int3
  47cb3e:	cc                   	int3
  47cb3f:	cc                   	int3
  47cb40:	cc                   	int3
  47cb41:	cc                   	int3
  47cb42:	cc                   	int3
  47cb43:	cc                   	int3
  47cb44:	cc                   	int3
  47cb45:	cc                   	int3
  47cb46:	cc                   	int3
  47cb47:	cc                   	int3
  47cb48:	cc                   	int3
  47cb49:	cc                   	int3
  47cb4a:	cc                   	int3
  47cb4b:	cc                   	int3
  47cb4c:	cc                   	int3
  47cb4d:	cc                   	int3
  47cb4e:	cc                   	int3
  47cb4f:	cc                   	int3
  47cb50:	cc                   	int3
  47cb51:	cc                   	int3
  47cb52:	cc                   	int3
  47cb53:	cc                   	int3
  47cb54:	cc                   	int3
  47cb55:	cc                   	int3
  47cb56:	cc                   	int3
  47cb57:	cc                   	int3
  47cb58:	cc                   	int3
  47cb59:	cc                   	int3
  47cb5a:	cc                   	int3
  47cb5b:	cc                   	int3
  47cb5c:	cc                   	int3
  47cb5d:	cc                   	int3
  47cb5e:	cc                   	int3
  47cb5f:	cc                   	int3
  47cb60:	cc                   	int3
  47cb61:	cc                   	int3
  47cb62:	cc                   	int3
  47cb63:	cc                   	int3
  47cb64:	cc                   	int3
  47cb65:	cc                   	int3
  47cb66:	cc                   	int3
  47cb67:	cc                   	int3
  47cb68:	cc                   	int3
  47cb69:	cc                   	int3
  47cb6a:	cc                   	int3
  47cb6b:	cc                   	int3
  47cb6c:	cc                   	int3
  47cb6d:	cc                   	int3
  47cb6e:	cc                   	int3
  47cb6f:	cc                   	int3
  47cb70:	cc                   	int3
  47cb71:	cc                   	int3
  47cb72:	cc                   	int3
  47cb73:	cc                   	int3
  47cb74:	cc                   	int3
  47cb75:	cc                   	int3
  47cb76:	cc                   	int3
  47cb77:	cc                   	int3
  47cb78:	cc                   	int3
  47cb79:	cc                   	int3
  47cb7a:	cc                   	int3
  47cb7b:	cc                   	int3
  47cb7c:	cc                   	int3
  47cb7d:	cc                   	int3
  47cb7e:	cc                   	int3
  47cb7f:	cc                   	int3
  47cb80:	83 ec 0c             	sub    esp,0xc
  47cb83:	33 c9                	xor    ecx,ecx
  47cb85:	b8 c0 d5 58 00       	mov    eax,0x58d5c0
  47cb8a:	53                   	push   ebx
  47cb8b:	55                   	push   ebp
  47cb8c:	56                   	push   esi
  47cb8d:	57                   	push   edi
  47cb8e:	83 38 00             	cmp    DWORD PTR [eax],0x0
  47cb91:	0f 84 d6 00 00 00    	je     0x47cc6d
  47cb97:	05 e0 00 00 00       	add    eax,0xe0
  47cb9c:	41                   	inc    ecx
  47cb9d:	3d c0 95 5a 00       	cmp    eax,0x5a95c0
  47cba2:	7c ea                	jl     0x47cb8e
  47cba4:	68 24 df 4d 00       	push   0x4ddf24
  47cba9:	e8 36 56 f8 ff       	call   0x4021e4
  47cbae:	83 c4 04             	add    esp,0x4
  47cbb1:	83 cd ff             	or     ebp,0xffffffff
  47cbb4:	6a 00                	push   0x0
  47cbb6:	6a 00                	push   0x0
  47cbb8:	6a 00                	push   0x0
  47cbba:	6a 40                	push   0x40
  47cbbc:	68 23 15 40 00       	push   0x401523
  47cbc1:	68 5b 2d 40 00       	push   0x402d5b
  47cbc6:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  47cbcd:	83 ec 68             	sub    esp,0x68
  47cbd0:	2b dd                	sub    ebx,ebp
  47cbd2:	b9 1a 00 00 00       	mov    ecx,0x1a
  47cbd7:	8d b4 24 a0 00 00 00 	lea    esi,[esp+0xa0]
  47cbde:	8b fc                	mov    edi,esp
  47cbe0:	c1 e3 05             	shl    ebx,0x5
  47cbe3:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  47cbe5:	6a 40                	push   0x40
  47cbe7:	8d 8b a8 d5 58 00    	lea    ecx,[ebx+0x58d5a8]
  47cbed:	6a 40                	push   0x40
  47cbef:	51                   	push   ecx
  47cbf0:	e8 df 47 f8 ff       	call   0x4013d4
  47cbf5:	8d 94 24 ac 00 00 00 	lea    edx,[esp+0xac]
  47cbfc:	c7 83 2c d6 58 00 19 	mov    DWORD PTR [ebx+0x58d62c],0x19
  47cc03:	00 00 00 
  47cc06:	8b 8b 10 d6 58 00    	mov    ecx,DWORD PTR [ebx+0x58d610]
  47cc0c:	8d 84 24 9c 00 00 00 	lea    eax,[esp+0x9c]
  47cc13:	52                   	push   edx
  47cc14:	50                   	push   eax
  47cc15:	51                   	push   ecx
  47cc16:	c7 84 24 a8 00 00 00 	mov    DWORD PTR [esp+0xa8],0xc7800880
  47cc1d:	80 08 80 c7 
  47cc21:	c7 84 24 ac 00 00 00 	mov    DWORD PTR [esp+0xac],0xc7800880
  47cc28:	80 08 80 c7 
  47cc2c:	c7 84 24 b0 00 00 00 	mov    DWORD PTR [esp+0xb0],0xc7800880
  47cc33:	80 08 80 c7 
  47cc37:	c7 84 24 b8 00 00 00 	mov    DWORD PTR [esp+0xb8],0x47800880
  47cc3e:	80 08 80 47 
  47cc42:	c7 84 24 bc 00 00 00 	mov    DWORD PTR [esp+0xbc],0x47800880
  47cc49:	80 08 80 47 
  47cc4d:	c7 84 24 c0 00 00 00 	mov    DWORD PTR [esp+0xc0],0x47800880
  47cc54:	80 08 80 47 
  47cc58:	e8 9d 44 f8 ff       	call   0x4010fa
  47cc5d:	81 c4 98 00 00 00    	add    esp,0x98
  47cc63:	8b c5                	mov    eax,ebp
  47cc65:	5f                   	pop    edi
  47cc66:	5e                   	pop    esi
  47cc67:	5d                   	pop    ebp
  47cc68:	5b                   	pop    ebx
  47cc69:	83 c4 0c             	add    esp,0xc
  47cc6c:	c3                   	ret
  47cc6d:	8d 04 cd 00 00 00 00 	lea    eax,[ecx*8+0x0]
  47cc74:	2b c1                	sub    eax,ecx
  47cc76:	c1 e0 05             	shl    eax,0x5
  47cc79:	c7 80 c0 d5 58 00 01 	mov    DWORD PTR [eax+0x58d5c0],0x1
  47cc80:	00 00 00 
  47cc83:	89 88 34 d6 58 00    	mov    DWORD PTR [eax+0x58d634],ecx
  47cc89:	3b 0d 7c b2 5a 00    	cmp    ecx,DWORD PTR ds:0x5ab27c
  47cc8f:	7e 06                	jle    0x47cc97
  47cc91:	89 0d 7c b2 5a 00    	mov    DWORD PTR ds:0x5ab27c,ecx
  47cc97:	66 0f be 05 b0 95 5a 	movsx  ax,BYTE PTR ds:0x5a95b0
  47cc9e:	00 
  47cc9f:	66 89 04 4d d0 cc 58 	mov    WORD PTR [ecx*2+0x58ccd0],ax
  47cca6:	00 
  47cca7:	8b e9                	mov    ebp,ecx
  47cca9:	e9 06 ff ff ff       	jmp    0x47cbb4
  47ccae:	90                   	nop
  47ccaf:	90                   	nop
  47ccb0:	cc                   	int3
  47ccb1:	cc                   	int3
  47ccb2:	cc                   	int3
  47ccb3:	cc                   	int3
  47ccb4:	cc                   	int3
  47ccb5:	cc                   	int3
  47ccb6:	cc                   	int3
  47ccb7:	cc                   	int3
  47ccb8:	cc                   	int3
  47ccb9:	cc                   	int3
  47ccba:	cc                   	int3
  47ccbb:	cc                   	int3
  47ccbc:	cc                   	int3
  47ccbd:	cc                   	int3
  47ccbe:	cc                   	int3
  47ccbf:	cc                   	int3
  47ccc0:	cc                   	int3
  47ccc1:	cc                   	int3
  47ccc2:	cc                   	int3
  47ccc3:	cc                   	int3
  47ccc4:	cc                   	int3
  47ccc5:	cc                   	int3
  47ccc6:	cc                   	int3
  47ccc7:	cc                   	int3
  47ccc8:	cc                   	int3
  47ccc9:	cc                   	int3
  47ccca:	cc                   	int3
  47cccb:	cc                   	int3
  47cccc:	cc                   	int3
  47cccd:	cc                   	int3
  47ccce:	cc                   	int3
  47cccf:	cc                   	int3
  47ccd0:	cc                   	int3
  47ccd1:	cc                   	int3
  47ccd2:	cc                   	int3
  47ccd3:	cc                   	int3
  47ccd4:	cc                   	int3
  47ccd5:	cc                   	int3
  47ccd6:	cc                   	int3
  47ccd7:	cc                   	int3
  47ccd8:	cc                   	int3
  47ccd9:	cc                   	int3
  47ccda:	cc                   	int3
  47ccdb:	cc                   	int3
  47ccdc:	cc                   	int3
  47ccdd:	cc                   	int3
  47ccde:	cc                   	int3
  47ccdf:	cc                   	int3
  47cce0:	cc                   	int3
  47cce1:	cc                   	int3
  47cce2:	cc                   	int3
  47cce3:	cc                   	int3
  47cce4:	cc                   	int3
  47cce5:	cc                   	int3
  47cce6:	cc                   	int3
  47cce7:	cc                   	int3
  47cce8:	cc                   	int3
  47cce9:	cc                   	int3
  47ccea:	cc                   	int3
  47cceb:	cc                   	int3
  47ccec:	cc                   	int3
  47cced:	cc                   	int3
  47ccee:	cc                   	int3
  47ccef:	cc                   	int3
  47ccf0:	cc                   	int3
  47ccf1:	cc                   	int3
  47ccf2:	cc                   	int3
  47ccf3:	cc                   	int3
  47ccf4:	cc                   	int3
  47ccf5:	cc                   	int3
  47ccf6:	cc                   	int3
  47ccf7:	cc                   	int3
  47ccf8:	cc                   	int3
  47ccf9:	cc                   	int3
  47ccfa:	cc                   	int3
  47ccfb:	cc                   	int3
  47ccfc:	cc                   	int3
  47ccfd:	cc                   	int3
  47ccfe:	cc                   	int3
  47ccff:	cc                   	int3
