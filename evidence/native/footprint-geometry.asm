
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048cde0 <.text+0x8bde0>:
  48cde0:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  48cde4:	81 ec a8 00 00 00    	sub    esp,0xa8
  48cdea:	53                   	push   ebx
  48cdeb:	33 db                	xor    ebx,ebx
  48cded:	56                   	push   esi
  48cdee:	3b c3                	cmp    eax,ebx
  48cdf0:	57                   	push   edi
  48cdf1:	0f 84 be 03 00 00    	je     0x48d1b5
  48cdf7:	8b 84 24 c0 00 00 00 	mov    eax,DWORD PTR [esp+0xc0]
  48cdfe:	53                   	push   ebx
  48cdff:	6a 01                	push   0x1
  48ce01:	c7 44 24 30 01 00 00 	mov    DWORD PTR [esp+0x30],0x1
  48ce08:	00 
  48ce09:	8b 08                	mov    ecx,DWORD PTR [eax]
  48ce0b:	89 4c 24 40          	mov    DWORD PTR [esp+0x40],ecx
  48ce0f:	8d 8c 24 a0 00 00 00 	lea    ecx,[esp+0xa0]
  48ce16:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  48ce19:	51                   	push   ecx
  48ce1a:	89 54 24 48          	mov    DWORD PTR [esp+0x48],edx
  48ce1e:	8d 54 24 44          	lea    edx,[esp+0x44]
  48ce22:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  48ce26:	d8 05 34 71 4c 00    	fadd   DWORD PTR ds:0x4c7134
  48ce2c:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48ce2f:	52                   	push   edx
  48ce30:	89 44 24 50          	mov    DWORD PTR [esp+0x50],eax
  48ce34:	89 1d e8 cb 58 00    	mov    DWORD PTR ds:0x58cbe8,ebx
  48ce3a:	d9 5c 24 4c          	fstp   DWORD PTR [esp+0x4c]
  48ce3e:	e8 b9 45 f7 ff       	call   0x4013fc
  48ce43:	83 c4 10             	add    esp,0x10
  48ce46:	85 c0                	test   eax,eax
  48ce48:	75 06                	jne    0x48ce50
  48ce4a:	89 5c 24 28          	mov    DWORD PTR [esp+0x28],ebx
  48ce4e:	eb 20                	jmp    0x48ce70
  48ce50:	8b 84 24 ac 00 00 00 	mov    eax,DWORD PTR [esp+0xac]
  48ce57:	3b c3                	cmp    eax,ebx
  48ce59:	8b 84 24 b0 00 00 00 	mov    eax,DWORD PTR [esp+0xb0]
  48ce60:	75 05                	jne    0x48ce67
  48ce62:	39 58 60             	cmp    DWORD PTR [eax+0x60],ebx
  48ce65:	75 04                	jne    0x48ce6b
  48ce67:	89 5c 24 28          	mov    DWORD PTR [esp+0x28],ebx
  48ce6b:	a3 e8 cb 58 00       	mov    ds:0x58cbe8,eax
  48ce70:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  48ce74:	d8 05 6c 77 4c 00    	fadd   DWORD PTR ds:0x4c776c
  48ce7a:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48ce7e:	d8 05 6c 77 4c 00    	fadd   DWORD PTR ds:0x4c776c
  48ce84:	8b 74 24 38          	mov    esi,DWORD PTR [esp+0x38]
  48ce88:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
  48ce8c:	89 74 24 0c          	mov    DWORD PTR [esp+0xc],esi
  48ce90:	89 74 24 18          	mov    DWORD PTR [esp+0x18],esi
  48ce94:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  48ce98:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  48ce9c:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  48cea0:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  48cea4:	d8 64 24 38          	fsub   DWORD PTR [esp+0x38]
  48cea8:	55                   	push   ebp
  48cea9:	8b e8                	mov    ebp,eax
  48ceab:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  48ceaf:	8b 84 24 c8 00 00 00 	mov    eax,DWORD PTR [esp+0xc8]
  48ceb6:	25 ff ff 00 00       	and    eax,0xffff
  48cebb:	89 7c 24 24          	mov    DWORD PTR [esp+0x24],edi
  48cebf:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48cec3:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48cec7:	d8 64 24 40          	fsub   DWORD PTR [esp+0x40]
  48cecb:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  48cecf:	89 74 24 30          	mov    DWORD PTR [esp+0x30],esi
  48ced3:	89 6c 24 34          	mov    DWORD PTR [esp+0x34],ebp
  48ced7:	89 7c 24 38          	mov    DWORD PTR [esp+0x38],edi
  48cedb:	89 7c 24 18          	mov    DWORD PTR [esp+0x18],edi
  48cedf:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48cee3:	d8 64 24 44          	fsub   DWORD PTR [esp+0x44]
  48cee7:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  48ceeb:	db 44 24 28          	fild   DWORD PTR [esp+0x28]
  48ceef:	dc 25 d8 7c 4c 00    	fsub   QWORD PTR ds:0x4c7cd8
  48cef5:	e8 46 61 02 00       	call   0x4b3040
  48cefa:	66 8b d8             	mov    bx,ax
  48cefd:	8d 4c 24 1c          	lea    ecx,[esp+0x1c]
  48cf01:	53                   	push   ebx
  48cf02:	8d 54 24 20          	lea    edx,[esp+0x20]
  48cf06:	51                   	push   ecx
  48cf07:	52                   	push   edx
  48cf08:	e8 db 62 f7 ff       	call   0x4031e8
  48cf0d:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  48cf11:	d8 44 24 28          	fadd   DWORD PTR [esp+0x28]
  48cf15:	8d 44 24 1c          	lea    eax,[esp+0x1c]
  48cf19:	53                   	push   ebx
  48cf1a:	8d 4c 24 20          	lea    ecx,[esp+0x20]
  48cf1e:	50                   	push   eax
  48cf1f:	51                   	push   ecx
  48cf20:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  48cf24:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48cf28:	d8 44 24 4c          	fadd   DWORD PTR [esp+0x4c]
  48cf2c:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  48cf30:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  48cf34:	d8 44 24 3c          	fadd   DWORD PTR [esp+0x3c]
  48cf38:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  48cf3c:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  48cf40:	d8 64 24 48          	fsub   DWORD PTR [esp+0x48]
  48cf44:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  48cf48:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  48cf4c:	d8 64 24 4c          	fsub   DWORD PTR [esp+0x4c]
  48cf50:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  48cf54:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48cf58:	d8 64 24 50          	fsub   DWORD PTR [esp+0x50]
  48cf5c:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48cf60:	e8 83 62 f7 ff       	call   0x4031e8
  48cf65:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  48cf69:	d8 44 24 28          	fadd   DWORD PTR [esp+0x28]
  48cf6d:	8b 54 24 34          	mov    edx,DWORD PTR [esp+0x34]
  48cf71:	8b 44 24 38          	mov    eax,DWORD PTR [esp+0x38]
  48cf75:	8b 4c 24 3c          	mov    ecx,DWORD PTR [esp+0x3c]
  48cf79:	89 6c 24 7c          	mov    DWORD PTR [esp+0x7c],ebp
  48cf7d:	89 bc 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],edi
  48cf84:	89 54 24 60          	mov    DWORD PTR [esp+0x60],edx
  48cf88:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  48cf8c:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  48cf90:	d8 44 24 4c          	fadd   DWORD PTR [esp+0x4c]
  48cf94:	89 44 24 64          	mov    DWORD PTR [esp+0x64],eax
  48cf98:	89 4c 24 68          	mov    DWORD PTR [esp+0x68],ecx
  48cf9c:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  48cfa0:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48cfa4:	d8 44 24 50          	fadd   DWORD PTR [esp+0x50]
  48cfa8:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48cfac:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  48cfb0:	dc 05 f0 71 4c 00    	fadd   QWORD PTR ds:0x4c71f0
  48cfb6:	8b 54 24 28          	mov    edx,DWORD PTR [esp+0x28]
  48cfba:	8b 44 24 2c          	mov    eax,DWORD PTR [esp+0x2c]
  48cfbe:	8b 4c 24 30          	mov    ecx,DWORD PTR [esp+0x30]
  48cfc2:	89 54 24 6c          	mov    DWORD PTR [esp+0x6c],edx
  48cfc6:	89 44 24 70          	mov    DWORD PTR [esp+0x70],eax
  48cfca:	6a 00                	push   0x0
  48cfcc:	d9 5c 24 68          	fstp   DWORD PTR [esp+0x68]
  48cfd0:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48cfd4:	dc 05 f0 71 4c 00    	fadd   QWORD PTR ds:0x4c71f0
  48cfda:	8d 94 24 b8 00 00 00 	lea    edx,[esp+0xb8]
  48cfe1:	6a 01                	push   0x1
  48cfe3:	8d 44 24 68          	lea    eax,[esp+0x68]
  48cfe7:	52                   	push   edx
  48cfe8:	50                   	push   eax
  48cfe9:	89 8c 24 84 00 00 00 	mov    DWORD PTR [esp+0x84],ecx
  48cff0:	d9 9c 24 80 00 00 00 	fstp   DWORD PTR [esp+0x80]
  48cff7:	e8 00 44 f7 ff       	call   0x4013fc
  48cffc:	6a 00                	push   0x0
  48cffe:	8d 8c 24 c8 00 00 00 	lea    ecx,[esp+0xc8]
  48d005:	6a 01                	push   0x1
  48d007:	8d 94 24 84 00 00 00 	lea    edx,[esp+0x84]
  48d00e:	51                   	push   ecx
  48d00f:	52                   	push   edx
  48d010:	8b d8                	mov    ebx,eax
  48d012:	e8 e5 43 f7 ff       	call   0x4013fc
  48d017:	83 c4 38             	add    esp,0x38
  48d01a:	03 c3                	add    eax,ebx
  48d01c:	83 f8 02             	cmp    eax,0x2
  48d01f:	5d                   	pop    ebp
  48d020:	74 08                	je     0x48d02a
  48d022:	c7 44 24 28 00 00 00 	mov    DWORD PTR [esp+0x28],0x0
  48d029:	00 
  48d02a:	8d 44 24 5c          	lea    eax,[esp+0x5c]
  48d02e:	8d 4c 24 44          	lea    ecx,[esp+0x44]
  48d032:	2b c1                	sub    eax,ecx
  48d034:	c1 f8 02             	sar    eax,0x2
  48d037:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  48d03b:	db 44 24 24          	fild   DWORD PTR [esp+0x24]
  48d03f:	d9 e1                	fabs
  48d041:	dc 1d f0 71 4c 00    	fcomp  QWORD PTR ds:0x4c71f0
  48d047:	df e0                	fnstsw ax
  48d049:	f6 c4 01             	test   ah,0x1
  48d04c:	0f 84 86 00 00 00    	je     0x48d0d8
  48d052:	8d 54 24 5c          	lea    edx,[esp+0x5c]
  48d056:	8d 44 24 50          	lea    eax,[esp+0x50]
  48d05a:	2b d0                	sub    edx,eax
  48d05c:	c1 fa 02             	sar    edx,0x2
  48d05f:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  48d063:	db 44 24 24          	fild   DWORD PTR [esp+0x24]
  48d067:	d9 e1                	fabs
  48d069:	dc 1d f0 71 4c 00    	fcomp  QWORD PTR ds:0x4c71f0
  48d06f:	df e0                	fnstsw ax
  48d071:	f6 c4 01             	test   ah,0x1
  48d074:	74 62                	je     0x48d0d8
  48d076:	8d 4c 24 44          	lea    ecx,[esp+0x44]
  48d07a:	8d 54 24 50          	lea    edx,[esp+0x50]
  48d07e:	2b ca                	sub    ecx,edx
  48d080:	c1 f9 02             	sar    ecx,0x2
  48d083:	89 4c 24 24          	mov    DWORD PTR [esp+0x24],ecx
  48d087:	db 44 24 24          	fild   DWORD PTR [esp+0x24]
  48d08b:	d9 e1                	fabs
  48d08d:	dc 1d f0 71 4c 00    	fcomp  QWORD PTR ds:0x4c71f0
  48d093:	df e0                	fnstsw ax
  48d095:	f6 c4 01             	test   ah,0x1
  48d098:	74 3e                	je     0x48d0d8
  48d09a:	8b 44 24 60          	mov    eax,DWORD PTR [esp+0x60]
  48d09e:	8b 4c 24 44          	mov    ecx,DWORD PTR [esp+0x44]
  48d0a2:	8b 54 24 48          	mov    edx,DWORD PTR [esp+0x48]
  48d0a6:	8b 7c 24 64          	mov    edi,DWORD PTR [esp+0x64]
  48d0aa:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  48d0ae:	8b 44 24 4c          	mov    eax,DWORD PTR [esp+0x4c]
  48d0b2:	89 4c 24 18          	mov    DWORD PTR [esp+0x18],ecx
  48d0b6:	8b 4c 24 50          	mov    ecx,DWORD PTR [esp+0x50]
  48d0ba:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  48d0be:	8b 54 24 54          	mov    edx,DWORD PTR [esp+0x54]
  48d0c2:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  48d0c6:	8b 44 24 58          	mov    eax,DWORD PTR [esp+0x58]
  48d0ca:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  48d0ce:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  48d0d2:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  48d0d6:	eb 08                	jmp    0x48d0e0
  48d0d8:	c7 44 24 28 00 00 00 	mov    DWORD PTR [esp+0x28],0x0
  48d0df:	00 
  48d0e0:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  48d0e4:	d8 05 78 72 4c 00    	fadd   DWORD PTR ds:0x4c7278
  48d0ea:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  48d0ee:	89 74 24 68          	mov    DWORD PTR [esp+0x68],esi
  48d0f2:	89 4c 24 78          	mov    DWORD PTR [esp+0x78],ecx
  48d0f6:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
  48d0fa:	89 8c 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],ecx
  48d101:	89 7c 24 70          	mov    DWORD PTR [esp+0x70],edi
  48d105:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  48d109:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  48d10d:	d8 05 78 72 4c 00    	fadd   DWORD PTR ds:0x4c7278
  48d113:	8b 44 24 30          	mov    eax,DWORD PTR [esp+0x30]
  48d117:	89 44 24 6c          	mov    DWORD PTR [esp+0x6c],eax
  48d11b:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48d11f:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  48d123:	d8 05 78 72 4c 00    	fadd   DWORD PTR ds:0x4c7278
  48d129:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  48d12d:	89 54 24 7c          	mov    DWORD PTR [esp+0x7c],edx
  48d131:	8b 54 24 0c          	mov    edx,DWORD PTR [esp+0xc]
  48d135:	89 94 24 88 00 00 00 	mov    DWORD PTR [esp+0x88],edx
  48d13c:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  48d140:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  48d144:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
  48d148:	89 94 24 90 00 00 00 	mov    DWORD PTR [esp+0x90],edx
  48d14f:	89 8c 24 8c 00 00 00 	mov    DWORD PTR [esp+0x8c],ecx
  48d156:	8b 4c 24 28          	mov    ecx,DWORD PTR [esp+0x28]
  48d15a:	85 c9                	test   ecx,ecx
  48d15c:	75 72                	jne    0x48d1d0
  48d15e:	89 74 24 78          	mov    DWORD PTR [esp+0x78],esi
  48d162:	89 44 24 7c          	mov    DWORD PTR [esp+0x7c],eax
  48d166:	89 bc 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],edi
  48d16d:	89 b4 24 88 00 00 00 	mov    DWORD PTR [esp+0x88],esi
  48d174:	89 84 24 8c 00 00 00 	mov    DWORD PTR [esp+0x8c],eax
  48d17b:	89 bc 24 90 00 00 00 	mov    DWORD PTR [esp+0x90],edi
  48d182:	33 db                	xor    ebx,ebx
  48d184:	89 9c 24 94 00 00 00 	mov    DWORD PTR [esp+0x94],ebx
  48d18b:	89 9c 24 84 00 00 00 	mov    DWORD PTR [esp+0x84],ebx
  48d192:	89 5c 24 74          	mov    DWORD PTR [esp+0x74],ebx
  48d196:	8b 94 24 b8 00 00 00 	mov    edx,DWORD PTR [esp+0xb8]
  48d19d:	8d 4c 24 68          	lea    ecx,[esp+0x68]
  48d1a1:	51                   	push   ecx
  48d1a2:	52                   	push   edx
  48d1a3:	e8 f4 42 f7 ff       	call   0x40149c
  48d1a8:	83 c4 08             	add    esp,0x8
  48d1ab:	5f                   	pop    edi
  48d1ac:	5e                   	pop    esi
  48d1ad:	5b                   	pop    ebx
  48d1ae:	81 c4 a8 00 00 00    	add    esp,0xa8
  48d1b4:	c3                   	ret
  48d1b5:	8b 84 24 b8 00 00 00 	mov    eax,DWORD PTR [esp+0xb8]
  48d1bc:	b9 0c 00 00 00       	mov    ecx,0xc
  48d1c1:	8d 7c 24 68          	lea    edi,[esp+0x68]
  48d1c5:	8b 70 18             	mov    esi,DWORD PTR [eax+0x18]
  48d1c8:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  48d1ca:	39 5c 24 74          	cmp    DWORD PTR [esp+0x74],ebx
  48d1ce:	74 b4                	je     0x48d184
  48d1d0:	8b 84 24 bc 00 00 00 	mov    eax,DWORD PTR [esp+0xbc]
  48d1d7:	c1 e0 18             	shl    eax,0x18
  48d1da:	05 99 99 99 00       	add    eax,0x999999
  48d1df:	89 84 24 94 00 00 00 	mov    DWORD PTR [esp+0x94],eax
  48d1e6:	89 84 24 84 00 00 00 	mov    DWORD PTR [esp+0x84],eax
  48d1ed:	89 44 24 74          	mov    DWORD PTR [esp+0x74],eax
  48d1f1:	eb a3                	jmp    0x48d196
  48d1f3:	90                   	nop
  48d1f4:	90                   	nop
  48d1f5:	90                   	nop
  48d1f6:	90                   	nop
  48d1f7:	90                   	nop
  48d1f8:	90                   	nop
  48d1f9:	90                   	nop
  48d1fa:	90                   	nop
  48d1fb:	90                   	nop
  48d1fc:	90                   	nop
  48d1fd:	90                   	nop
  48d1fe:	90                   	nop
  48d1ff:	90                   	nop
  48d200:	cc                   	int3
  48d201:	cc                   	int3
  48d202:	cc                   	int3
  48d203:	cc                   	int3
  48d204:	cc                   	int3
  48d205:	cc                   	int3
  48d206:	cc                   	int3
  48d207:	cc                   	int3
  48d208:	cc                   	int3
  48d209:	cc                   	int3
  48d20a:	cc                   	int3
  48d20b:	cc                   	int3
  48d20c:	cc                   	int3
  48d20d:	cc                   	int3
  48d20e:	cc                   	int3
  48d20f:	cc                   	int3
  48d210:	cc                   	int3
  48d211:	cc                   	int3
  48d212:	cc                   	int3
  48d213:	cc                   	int3
  48d214:	cc                   	int3
  48d215:	cc                   	int3
  48d216:	cc                   	int3
  48d217:	cc                   	int3
  48d218:	cc                   	int3
  48d219:	cc                   	int3
  48d21a:	cc                   	int3
  48d21b:	cc                   	int3
  48d21c:	cc                   	int3
  48d21d:	cc                   	int3
  48d21e:	cc                   	int3
  48d21f:	cc                   	int3
  48d220:	cc                   	int3
  48d221:	cc                   	int3
  48d222:	cc                   	int3
  48d223:	cc                   	int3
  48d224:	cc                   	int3
  48d225:	cc                   	int3
  48d226:	cc                   	int3
  48d227:	cc                   	int3
  48d228:	cc                   	int3
  48d229:	cc                   	int3
  48d22a:	cc                   	int3
  48d22b:	cc                   	int3
  48d22c:	cc                   	int3
  48d22d:	cc                   	int3
  48d22e:	cc                   	int3
  48d22f:	cc                   	int3
  48d230:	cc                   	int3
  48d231:	cc                   	int3
  48d232:	cc                   	int3
  48d233:	cc                   	int3
  48d234:	cc                   	int3
  48d235:	cc                   	int3
  48d236:	cc                   	int3
  48d237:	cc                   	int3
  48d238:	cc                   	int3
  48d239:	cc                   	int3
  48d23a:	cc                   	int3
  48d23b:	cc                   	int3
  48d23c:	cc                   	int3
  48d23d:	cc                   	int3
  48d23e:	cc                   	int3
  48d23f:	cc                   	int3
  48d240:	cc                   	int3
  48d241:	cc                   	int3
  48d242:	cc                   	int3
  48d243:	cc                   	int3
  48d244:	cc                   	int3
  48d245:	cc                   	int3
  48d246:	cc                   	int3
  48d247:	cc                   	int3
  48d248:	cc                   	int3
  48d249:	cc                   	int3
  48d24a:	cc                   	int3
  48d24b:	cc                   	int3
  48d24c:	cc                   	int3
  48d24d:	cc                   	int3
  48d24e:	cc                   	int3
  48d24f:	cc                   	int3
  48d250:	cc                   	int3
  48d251:	cc                   	int3
  48d252:	cc                   	int3
  48d253:	cc                   	int3
  48d254:	cc                   	int3
  48d255:	cc                   	int3
  48d256:	cc                   	int3
  48d257:	cc                   	int3
  48d258:	cc                   	int3
  48d259:	cc                   	int3
  48d25a:	cc                   	int3
  48d25b:	cc                   	int3
  48d25c:	cc                   	int3
  48d25d:	cc                   	int3
  48d25e:	cc                   	int3
  48d25f:	cc                   	int3
  48d260:	cc                   	int3
  48d261:	cc                   	int3
  48d262:	cc                   	int3
  48d263:	cc                   	int3
  48d264:	cc                   	int3
  48d265:	cc                   	int3
  48d266:	cc                   	int3
  48d267:	cc                   	int3
  48d268:	cc                   	int3
  48d269:	cc                   	int3
  48d26a:	cc                   	int3
  48d26b:	cc                   	int3
  48d26c:	cc                   	int3
  48d26d:	cc                   	int3
  48d26e:	cc                   	int3
  48d26f:	cc                   	int3
  48d270:	cc                   	int3
  48d271:	cc                   	int3
  48d272:	cc                   	int3
  48d273:	cc                   	int3
  48d274:	cc                   	int3
  48d275:	cc                   	int3
  48d276:	cc                   	int3
  48d277:	cc                   	int3
  48d278:	cc                   	int3
  48d279:	cc                   	int3
  48d27a:	cc                   	int3
  48d27b:	cc                   	int3
  48d27c:	cc                   	int3
  48d27d:	cc                   	int3
  48d27e:	cc                   	int3
  48d27f:	cc                   	int3
  48d280:	cc                   	int3
  48d281:	cc                   	int3
  48d282:	cc                   	int3
  48d283:	cc                   	int3
  48d284:	cc                   	int3
  48d285:	cc                   	int3
  48d286:	cc                   	int3
  48d287:	cc                   	int3
  48d288:	cc                   	int3
  48d289:	cc                   	int3
  48d28a:	cc                   	int3
  48d28b:	cc                   	int3
  48d28c:	cc                   	int3
  48d28d:	cc                   	int3
  48d28e:	cc                   	int3
  48d28f:	cc                   	int3
  48d290:	cc                   	int3
  48d291:	cc                   	int3
  48d292:	cc                   	int3
  48d293:	cc                   	int3
  48d294:	cc                   	int3
  48d295:	cc                   	int3
  48d296:	cc                   	int3
  48d297:	cc                   	int3
  48d298:	cc                   	int3
  48d299:	cc                   	int3
  48d29a:	cc                   	int3
  48d29b:	cc                   	int3
  48d29c:	cc                   	int3
  48d29d:	cc                   	int3
  48d29e:	cc                   	int3
  48d29f:	cc                   	int3
  48d2a0:	cc                   	int3
  48d2a1:	cc                   	int3
  48d2a2:	cc                   	int3
  48d2a3:	cc                   	int3
  48d2a4:	cc                   	int3
  48d2a5:	cc                   	int3
  48d2a6:	cc                   	int3
  48d2a7:	cc                   	int3
  48d2a8:	cc                   	int3
  48d2a9:	cc                   	int3
  48d2aa:	cc                   	int3
  48d2ab:	cc                   	int3
  48d2ac:	cc                   	int3
  48d2ad:	cc                   	int3
  48d2ae:	cc                   	int3
  48d2af:	cc                   	int3
  48d2b0:	cc                   	int3
  48d2b1:	cc                   	int3
  48d2b2:	cc                   	int3
  48d2b3:	cc                   	int3
  48d2b4:	cc                   	int3
  48d2b5:	cc                   	int3
  48d2b6:	cc                   	int3
  48d2b7:	cc                   	int3
  48d2b8:	cc                   	int3
  48d2b9:	cc                   	int3
  48d2ba:	cc                   	int3
  48d2bb:	cc                   	int3
  48d2bc:	cc                   	int3
  48d2bd:	cc                   	int3
  48d2be:	cc                   	int3
  48d2bf:	cc                   	int3
  48d2c0:	cc                   	int3
  48d2c1:	cc                   	int3
  48d2c2:	cc                   	int3
  48d2c3:	cc                   	int3
  48d2c4:	cc                   	int3
  48d2c5:	cc                   	int3
  48d2c6:	cc                   	int3
  48d2c7:	cc                   	int3
  48d2c8:	cc                   	int3
  48d2c9:	cc                   	int3
  48d2ca:	cc                   	int3
  48d2cb:	cc                   	int3
  48d2cc:	cc                   	int3
  48d2cd:	cc                   	int3
  48d2ce:	cc                   	int3
  48d2cf:	cc                   	int3
  48d2d0:	cc                   	int3
  48d2d1:	cc                   	int3
  48d2d2:	cc                   	int3
  48d2d3:	cc                   	int3
  48d2d4:	cc                   	int3
  48d2d5:	cc                   	int3
  48d2d6:	cc                   	int3
  48d2d7:	cc                   	int3
  48d2d8:	cc                   	int3
  48d2d9:	cc                   	int3
  48d2da:	cc                   	int3
  48d2db:	cc                   	int3
  48d2dc:	cc                   	int3
  48d2dd:	cc                   	int3
  48d2de:	cc                   	int3
  48d2df:	cc                   	int3
  48d2e0:	cc                   	int3
  48d2e1:	cc                   	int3
  48d2e2:	cc                   	int3
  48d2e3:	cc                   	int3
  48d2e4:	cc                   	int3
  48d2e5:	cc                   	int3
  48d2e6:	cc                   	int3
  48d2e7:	cc                   	int3
  48d2e8:	cc                   	int3
  48d2e9:	cc                   	int3
  48d2ea:	cc                   	int3
  48d2eb:	cc                   	int3
  48d2ec:	cc                   	int3
  48d2ed:	cc                   	int3
  48d2ee:	cc                   	int3
  48d2ef:	cc                   	int3
  48d2f0:	cc                   	int3
  48d2f1:	cc                   	int3
  48d2f2:	cc                   	int3
  48d2f3:	cc                   	int3
  48d2f4:	cc                   	int3
  48d2f5:	cc                   	int3
  48d2f6:	cc                   	int3
  48d2f7:	cc                   	int3
  48d2f8:	cc                   	int3
  48d2f9:	cc                   	int3
  48d2fa:	cc                   	int3
  48d2fb:	cc                   	int3
  48d2fc:	cc                   	int3
  48d2fd:	cc                   	int3
  48d2fe:	cc                   	int3
  48d2ff:	cc                   	int3
  48d300:	cc                   	int3
  48d301:	cc                   	int3
  48d302:	cc                   	int3
  48d303:	cc                   	int3
  48d304:	cc                   	int3
  48d305:	cc                   	int3
  48d306:	cc                   	int3
  48d307:	cc                   	int3
  48d308:	cc                   	int3
  48d309:	cc                   	int3
  48d30a:	cc                   	int3
  48d30b:	cc                   	int3
  48d30c:	cc                   	int3
  48d30d:	cc                   	int3
  48d30e:	cc                   	int3
  48d30f:	cc                   	int3
  48d310:	56                   	push   esi
  48d311:	8b 74 24 08          	mov    esi,DWORD PTR [esp+0x8]
  48d315:	83 7e 54 ff          	cmp    DWORD PTR [esi+0x54],0xffffffff
  48d319:	75 7c                	jne    0x48d397
  48d31b:	a1 94 cc 58 00       	mov    eax,ds:0x58cc94
  48d320:	57                   	push   edi
  48d321:	8b 7c 24 10          	mov    edi,DWORD PTR [esp+0x10]
  48d325:	6a 03                	push   0x3
  48d327:	6a 01                	push   0x1
  48d329:	50                   	push   eax
  48d32a:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  48d32d:	51                   	push   ecx
  48d32e:	e8 41 46 f7 ff       	call   0x401974
  48d333:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  48d336:	c6 40 20 02          	mov    BYTE PTR [eax+0x20],0x2
  48d33a:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  48d33d:	33 d2                	xor    edx,edx
  48d33f:	6a 01                	push   0x1
  48d341:	8a 41 21             	mov    al,BYTE PTR [ecx+0x21]
  48d344:	24 fe                	and    al,0xfe
  48d346:	88 41 21             	mov    BYTE PTR [ecx+0x21],al
  48d349:	66 8b 15 1e 8d 57 00 	mov    dx,WORD PTR ds:0x578d1e
  48d350:	66 8b c2             	mov    ax,dx
  48d353:	89 57 40             	mov    DWORD PTR [edi+0x40],edx
  48d356:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  48d359:	50                   	push   eax
  48d35a:	57                   	push   edi
  48d35b:	6a 00                	push   0x0
  48d35d:	51                   	push   ecx
  48d35e:	e8 47 56 f7 ff       	call   0x4029aa
  48d363:	6a 01                	push   0x1
  48d365:	68 ff 00 00 00       	push   0xff
  48d36a:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  48d36d:	6a 00                	push   0x0
  48d36f:	6a 02                	push   0x2
  48d371:	6a 00                	push   0x0
  48d373:	68 ff 00 00 00       	push   0xff
  48d378:	6a 01                	push   0x1
  48d37a:	6a 00                	push   0x0
  48d37c:	6a 00                	push   0x0
  48d37e:	6a 00                	push   0x0
  48d380:	6a 00                	push   0x0
  48d382:	52                   	push   edx
  48d383:	e8 2c 5b f7 ff       	call   0x402eb4
  48d388:	8b 76 54             	mov    esi,DWORD PTR [esi+0x54]
  48d38b:	83 c4 54             	add    esp,0x54
  48d38e:	8a 46 21             	mov    al,BYTE PTR [esi+0x21]
  48d391:	5f                   	pop    edi
  48d392:	0c 01                	or     al,0x1
  48d394:	88 46 21             	mov    BYTE PTR [esi+0x21],al
  48d397:	5e                   	pop    esi
  48d398:	c3                   	ret
  48d399:	90                   	nop
  48d39a:	90                   	nop
  48d39b:	90                   	nop
  48d39c:	90                   	nop
  48d39d:	90                   	nop
  48d39e:	90                   	nop
  48d39f:	90                   	nop
  48d3a0:	cc                   	int3
  48d3a1:	cc                   	int3
  48d3a2:	cc                   	int3
  48d3a3:	cc                   	int3
  48d3a4:	cc                   	int3
  48d3a5:	cc                   	int3
  48d3a6:	cc                   	int3
  48d3a7:	cc                   	int3
  48d3a8:	cc                   	int3
  48d3a9:	cc                   	int3
  48d3aa:	cc                   	int3
  48d3ab:	cc                   	int3
  48d3ac:	cc                   	int3
  48d3ad:	cc                   	int3
  48d3ae:	cc                   	int3
  48d3af:	cc                   	int3
  48d3b0:	cc                   	int3
  48d3b1:	cc                   	int3
  48d3b2:	cc                   	int3
  48d3b3:	cc                   	int3
  48d3b4:	cc                   	int3
  48d3b5:	cc                   	int3
  48d3b6:	cc                   	int3
  48d3b7:	cc                   	int3
  48d3b8:	cc                   	int3
  48d3b9:	cc                   	int3
  48d3ba:	cc                   	int3
  48d3bb:	cc                   	int3
  48d3bc:	cc                   	int3
  48d3bd:	cc                   	int3
  48d3be:	cc                   	int3
  48d3bf:	cc                   	int3
  48d3c0:	cc                   	int3
  48d3c1:	cc                   	int3
  48d3c2:	cc                   	int3
  48d3c3:	cc                   	int3
  48d3c4:	cc                   	int3
  48d3c5:	cc                   	int3
  48d3c6:	cc                   	int3
  48d3c7:	cc                   	int3
  48d3c8:	cc                   	int3
  48d3c9:	cc                   	int3
  48d3ca:	cc                   	int3
  48d3cb:	cc                   	int3
  48d3cc:	cc                   	int3
  48d3cd:	cc                   	int3
  48d3ce:	cc                   	int3
  48d3cf:	cc                   	int3
