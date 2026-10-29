
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004668c0 <.text+0x658c0>:
  4668c0:	83 ec 78             	sub    esp,0x78
  4668c3:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  4668ca:	53                   	push   ebx
  4668cb:	66 89 4c 24 0c       	mov    WORD PTR [esp+0xc],cx
  4668d0:	33 db                	xor    ebx,ebx
  4668d2:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  4668d6:	56                   	push   esi
  4668d7:	25 ff ff 00 00       	and    eax,0xffff
  4668dc:	57                   	push   edi
  4668dd:	c1 e8 03             	shr    eax,0x3
  4668e0:	c1 e0 02             	shl    eax,0x2
  4668e3:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  4668e9:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  4668ef:	d9 05 40 6c 56 00    	fld    DWORD PTR ds:0x566c40
  4668f5:	d9 05 48 6c 56 00    	fld    DWORD PTR ds:0x566c48
  4668fb:	d9 c0                	fld    st(0)
  4668fd:	d8 cb                	fmul   st,st(3)
  4668ff:	d9 c2                	fld    st(2)
  466901:	d8 cd                	fmul   st,st(5)
  466903:	39 1d 24 59 56 00    	cmp    DWORD PTR ds:0x565924,ebx
  466909:	de c1                	faddp  st(1),st
  46690b:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  46690f:	d9 05 44 6c 56 00    	fld    DWORD PTR ds:0x566c44
  466915:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  466919:	de cb                	fmulp  st(3),st
  46691b:	d8 c9                	fmul   st,st(1)
  46691d:	de ea                	fsubp  st(2),st
  46691f:	dd d8                	fstp   st(0)
  466921:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  466927:	d8 44 24 20          	fadd   DWORD PTR [esp+0x20]
  46692b:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  46692f:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  466935:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  466939:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  46693d:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  466943:	d8 c1                	fadd   st,st(1)
  466945:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  466949:	dd d8                	fstp   st(0)
  46694b:	0f 84 6c 03 00 00    	je     0x466cbd
  466951:	39 1d 30 62 56 00    	cmp    DWORD PTR ds:0x566230,ebx
  466957:	0f 84 60 03 00 00    	je     0x466cbd
  46695d:	a1 28 59 56 00       	mov    eax,ds:0x565928
  466962:	6a 01                	push   0x1
  466964:	68 00 40 00 00       	push   0x4000
  466969:	50                   	push   eax
  46696a:	33 c0                	xor    eax,eax
  46696c:	8d 54 24 2c          	lea    edx,[esp+0x2c]
  466970:	66 8b c1             	mov    ax,cx
  466973:	52                   	push   edx
  466974:	8d 4c 24 28          	lea    ecx,[esp+0x28]
  466978:	50                   	push   eax
  466979:	8d 54 24 40          	lea    edx,[esp+0x40]
  46697d:	51                   	push   ecx
  46697e:	52                   	push   edx
  46697f:	e8 87 b9 f9 ff       	call   0x40230b
  466984:	83 c4 1c             	add    esp,0x1c
  466987:	3b c3                	cmp    eax,ebx
  466989:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  46698d:	0f 84 2a 03 00 00    	je     0x466cbd
  466993:	d9 05 d8 61 56 00    	fld    DWORD PTR ds:0x5661d8
  466999:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  46699d:	d8 5c 24 30          	fcomp  DWORD PTR [esp+0x30]
  4669a1:	df e0                	fnstsw ax
  4669a3:	f6 c4 01             	test   ah,0x1
  4669a6:	0f 84 11 03 00 00    	je     0x466cbd
  4669ac:	d9 05 f8 5f 56 00    	fld    DWORD PTR ds:0x565ff8
  4669b2:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  4669b6:	d8 5c 24 30          	fcomp  DWORD PTR [esp+0x30]
  4669ba:	df e0                	fnstsw ax
  4669bc:	f6 c4 41             	test   ah,0x41
  4669bf:	0f 85 f8 02 00 00    	jne    0x466cbd
  4669c5:	a1 24 8d 57 00       	mov    eax,ds:0x578d24
  4669ca:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  4669d0:	8b 15 2c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d2c
  4669d6:	89 44 24 5c          	mov    DWORD PTR [esp+0x5c],eax
  4669da:	89 4c 24 60          	mov    DWORD PTR [esp+0x60],ecx
  4669de:	68 00 00 48 42       	push   0x42480000
  4669e3:	8d 44 24 6c          	lea    eax,[esp+0x6c]
  4669e7:	6a 01                	push   0x1
  4669e9:	8d 4c 24 64          	lea    ecx,[esp+0x64]
  4669ed:	50                   	push   eax
  4669ee:	51                   	push   ecx
  4669ef:	89 54 24 74          	mov    DWORD PTR [esp+0x74],edx
  4669f3:	e8 04 aa f9 ff       	call   0x4013fc
  4669f8:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  4669fc:	d8 25 0c 62 56 00    	fsub   DWORD PTR ds:0x56620c
  466a02:	8b c8                	mov    ecx,eax
  466a04:	83 c4 10             	add    esp,0x10
  466a07:	d8 5c 24 60          	fcomp  DWORD PTR [esp+0x60]
  466a0b:	df e0                	fnstsw ax
  466a0d:	f6 c4 01             	test   ah,0x1
  466a10:	75 07                	jne    0x466a19
  466a12:	b8 01 00 00 00       	mov    eax,0x1
  466a17:	eb 02                	jmp    0x466a1b
  466a19:	33 c0                	xor    eax,eax
  466a1b:	3b cb                	cmp    ecx,ebx
  466a1d:	74 08                	je     0x466a27
  466a1f:	3b c3                	cmp    eax,ebx
  466a21:	0f 84 96 02 00 00    	je     0x466cbd
  466a27:	d9 05 40 59 56 00    	fld    DWORD PTR ds:0x565940
  466a2d:	d8 44 24 30          	fadd   DWORD PTR [esp+0x30]
  466a31:	8b 54 24 30          	mov    edx,DWORD PTR [esp+0x30]
  466a35:	8b 44 24 2c          	mov    eax,DWORD PTR [esp+0x2c]
  466a39:	89 54 24 3c          	mov    DWORD PTR [esp+0x3c],edx
  466a3d:	8b 74 24 34          	mov    esi,DWORD PTR [esp+0x34]
  466a41:	89 54 24 48          	mov    DWORD PTR [esp+0x48],edx
  466a45:	8b c8                	mov    ecx,eax
  466a47:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  466a4b:	d9 05 3c 62 56 00    	fld    DWORD PTR ds:0x56623c
  466a51:	d8 44 24 30          	fadd   DWORD PTR [esp+0x30]
  466a55:	8b 54 24 3c          	mov    edx,DWORD PTR [esp+0x3c]
  466a59:	89 4c 24 38          	mov    DWORD PTR [esp+0x38],ecx
  466a5d:	89 15 d0 5f 56 00    	mov    DWORD PTR ds:0x565fd0,edx
  466a63:	89 0d cc 5f 56 00    	mov    DWORD PTR ds:0x565fcc,ecx
  466a69:	8b 0d a8 69 56 00    	mov    ecx,DWORD PTR ds:0x5669a8
  466a6f:	6a 01                	push   0x1
  466a71:	d9 5c 24 4c          	fstp   DWORD PTR [esp+0x4c]
  466a75:	8b 54 24 4c          	mov    edx,DWORD PTR [esp+0x4c]
  466a79:	51                   	push   ecx
  466a7a:	89 15 c0 5f 56 00    	mov    DWORD PTR ds:0x565fc0,edx
  466a80:	8d 54 24 40          	lea    edx,[esp+0x40]
  466a84:	89 44 24 4c          	mov    DWORD PTR [esp+0x4c],eax
  466a88:	a3 bc 5f 56 00       	mov    ds:0x565fbc,eax
  466a8d:	a1 8c 5a 56 00       	mov    eax,ds:0x565a8c
  466a92:	52                   	push   edx
  466a93:	8b fe                	mov    edi,esi
  466a95:	6a 01                	push   0x1
  466a97:	53                   	push   ebx
  466a98:	89 7c 24 54          	mov    DWORD PTR [esp+0x54],edi
  466a9c:	89 74 24 60          	mov    DWORD PTR [esp+0x60],esi
  466aa0:	89 3d d4 5f 56 00    	mov    DWORD PTR ds:0x565fd4,edi
  466aa6:	89 0d 70 5a 56 00    	mov    DWORD PTR ds:0x565a70,ecx
  466aac:	89 35 c4 5f 56 00    	mov    DWORD PTR ds:0x565fc4,esi
  466ab2:	a3 74 5a 56 00       	mov    ds:0x565a74,eax
  466ab7:	e8 62 af f9 ff       	call   0x401a1e
  466abc:	83 c4 14             	add    esp,0x14
  466abf:	85 c0                	test   eax,eax
  466ac1:	0f 85 f6 01 00 00    	jne    0x466cbd
  466ac7:	a1 8c 5a 56 00       	mov    eax,ds:0x565a8c
  466acc:	6a 01                	push   0x1
  466ace:	8d 4c 24 48          	lea    ecx,[esp+0x48]
  466ad2:	50                   	push   eax
  466ad3:	51                   	push   ecx
  466ad4:	6a 01                	push   0x1
  466ad6:	53                   	push   ebx
  466ad7:	e8 42 af f9 ff       	call   0x401a1e
  466adc:	83 c4 14             	add    esp,0x14
  466adf:	85 c0                	test   eax,eax
  466ae1:	0f 85 d6 01 00 00    	jne    0x466cbd
  466ae7:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  466aeb:	a3 48 5d 56 00       	mov    ds:0x565d48,eax
  466af0:	a3 48 6b 56 00       	mov    ds:0x566b48,eax
  466af5:	a3 dc 5f 56 00       	mov    ds:0x565fdc,eax
  466afa:	a3 78 5c 56 00       	mov    ds:0x565c78,eax
  466aff:	a1 9c 68 56 00       	mov    eax,ds:0x56689c
  466b04:	3b c3                	cmp    eax,ebx
  466b06:	55                   	push   ebp
  466b07:	66 89 0d 1e 8d 57 00 	mov    WORD PTR ds:0x578d1e,cx
  466b0e:	89 1d 24 59 56 00    	mov    DWORD PTR ds:0x565924,ebx
  466b14:	c7 05 50 59 56 00 00 	mov    DWORD PTR ds:0x565950,0x3f800000
  466b1b:	00 80 3f 
  466b1e:	89 1d 18 8d 57 00    	mov    DWORD PTR ds:0x578d18,ebx
  466b24:	a3 70 6b 56 00       	mov    ds:0x566b70,eax
  466b29:	75 31                	jne    0x466b5c
  466b2b:	8b 35 40 62 56 00    	mov    esi,DWORD PTR ds:0x566240
  466b31:	b8 01 00 00 00       	mov    eax,0x1
  466b36:	33 d2                	xor    edx,edx
  466b38:	8b ee                	mov    ebp,esi
  466b3a:	f7 34 b5 5c 5d 56 00 	div    DWORD PTR [esi*4+0x565d5c]
  466b41:	8b c6                	mov    eax,esi
  466b43:	89 1d 08 8d 57 00    	mov    DWORD PTR ds:0x578d08,ebx
  466b49:	89 2d a4 60 56 00    	mov    DWORD PTR ds:0x5660a4,ebp
  466b4f:	a3 ac 60 56 00       	mov    ds:0x5660ac,eax
  466b54:	89 15 0c 8d 57 00    	mov    DWORD PTR ds:0x578d0c,edx
  466b5a:	eb 16                	jmp    0x466b72
  466b5c:	a1 40 62 56 00       	mov    eax,ds:0x566240
  466b61:	8b 2d a4 60 56 00    	mov    ebp,DWORD PTR ds:0x5660a4
  466b67:	89 1d 0c 8d 57 00    	mov    DWORD PTR ds:0x578d0c,ebx
  466b6d:	a3 ac 60 56 00       	mov    ds:0x5660ac,eax
  466b72:	81 e1 ff ff 00 00    	and    ecx,0xffff
  466b78:	8b 3d 08 8d 57 00    	mov    edi,DWORD PTR ds:0x578d08
  466b7e:	c1 e9 03             	shr    ecx,0x3
  466b81:	c1 e1 02             	shl    ecx,0x2
  466b84:	33 f6                	xor    esi,esi
  466b86:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  466b8a:	8b 91 7c 8c 62 00    	mov    edx,DWORD PTR [ecx+0x628c7c]
  466b90:	8b 89 7c ac 62 00    	mov    ecx,DWORD PTR [ecx+0x62ac7c]
  466b96:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  466b9a:	8b 0d 9c 68 56 00    	mov    ecx,DWORD PTR ds:0x56689c
  466ba0:	85 c9                	test   ecx,ecx
  466ba2:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  466ba6:	0f 8e a4 00 00 00    	jle    0x466c50
  466bac:	eb 0b                	jmp    0x466bb9
  466bae:	8b 2d a4 60 56 00    	mov    ebp,DWORD PTR ds:0x5660a4
  466bb4:	a1 ac 60 56 00       	mov    eax,ds:0x5660ac
  466bb9:	db 44 24 18          	fild   DWORD PTR [esp+0x18]
  466bbd:	8b 0c ad 5c 5d 56 00 	mov    ecx,DWORD PTR [ebp*4+0x565d5c]
  466bc4:	47                   	inc    edi
  466bc5:	3b f9                	cmp    edi,ecx
  466bc7:	da 35 9c 68 56 00    	fidiv  DWORD PTR ds:0x56689c
  466bcd:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  466bd1:	7c 02                	jl     0x466bd5
  466bd3:	33 ff                	xor    edi,edi
  466bd5:	8b 0c 85 5c 5d 56 00 	mov    ecx,DWORD PTR [eax*4+0x565d5c]
  466bdc:	46                   	inc    esi
  466bdd:	3b f1                	cmp    esi,ecx
  466bdf:	7c 02                	jl     0x466be3
  466be1:	33 f6                	xor    esi,esi
  466be3:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  466be7:	52                   	push   edx
  466be8:	56                   	push   esi
  466be9:	50                   	push   eax
  466bea:	57                   	push   edi
  466beb:	8d 44 24 64          	lea    eax,[esp+0x64]
  466bef:	55                   	push   ebp
  466bf0:	50                   	push   eax
  466bf1:	68 d0 60 56 00       	push   0x5660d0
  466bf6:	e8 9a b4 f9 ff       	call   0x402095
  466bfb:	d9 44 24 70          	fld    DWORD PTR [esp+0x70]
  466bff:	d8 4c 24 2c          	fmul   DWORD PTR [esp+0x2c]
  466c03:	d9 44 24 78          	fld    DWORD PTR [esp+0x78]
  466c07:	d8 4c 24 30          	fmul   DWORD PTR [esp+0x30]
  466c0b:	a1 9c 68 56 00       	mov    eax,ds:0x56689c
  466c10:	83 c4 1c             	add    esp,0x1c
  466c13:	43                   	inc    ebx
  466c14:	de c1                	faddp  st(1),st
  466c16:	3b d8                	cmp    ebx,eax
  466c18:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  466c1c:	d8 6c 24 24          	fsubr  DWORD PTR [esp+0x24]
  466c20:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  466c24:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  466c28:	d8 44 24 28          	fadd   DWORD PTR [esp+0x28]
  466c2c:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  466c30:	d9 44 24 5c          	fld    DWORD PTR [esp+0x5c]
  466c34:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  466c38:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  466c3c:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  466c40:	de e9                	fsubp  st(1),st
  466c42:	d8 6c 24 2c          	fsubr  DWORD PTR [esp+0x2c]
  466c46:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  466c4a:	0f 8c 5e ff ff ff    	jl     0x466bae
  466c50:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  466c54:	d8 64 24 24          	fsub   DWORD PTR [esp+0x24]
  466c58:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  466c5c:	d8 64 24 28          	fsub   DWORD PTR [esp+0x28]
  466c60:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
  466c64:	5d                   	pop    ebp
  466c65:	5f                   	pop    edi
  466c66:	5e                   	pop    esi
  466c67:	89 0d 78 5a 56 00    	mov    DWORD PTR ds:0x565a78,ecx
  466c6d:	b8 01 00 00 00       	mov    eax,0x1
  466c72:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  466c76:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  466c7a:	d8 64 24 20          	fsub   DWORD PTR [esp+0x20]
  466c7e:	5b                   	pop    ebx
  466c7f:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  466c83:	db 05 9c 68 56 00    	fild   DWORD PTR ds:0x56689c
  466c89:	dc 3d 40 71 4c 00    	fdivr  QWORD PTR ds:0x4c7140
  466c8f:	d9 5c 24 00          	fstp   DWORD PTR [esp+0x0]
  466c93:	d8 4c 24 00          	fmul   DWORD PTR [esp+0x0]
  466c97:	d9 1d a4 8d 57 00    	fstp   DWORD PTR ds:0x578da4
  466c9d:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  466ca1:	d8 4c 24 00          	fmul   DWORD PTR [esp+0x0]
  466ca5:	d9 1d a8 8d 57 00    	fstp   DWORD PTR ds:0x578da8
  466cab:	d9 44 24 58          	fld    DWORD PTR [esp+0x58]
  466caf:	d8 4c 24 00          	fmul   DWORD PTR [esp+0x0]
  466cb3:	d9 1d ac 8d 57 00    	fstp   DWORD PTR ds:0x578dac
  466cb9:	83 c4 78             	add    esp,0x78
  466cbc:	c3                   	ret
  466cbd:	5f                   	pop    edi
  466cbe:	5e                   	pop    esi
  466cbf:	33 c0                	xor    eax,eax
  466cc1:	5b                   	pop    ebx
  466cc2:	83 c4 78             	add    esp,0x78
  466cc5:	c3                   	ret
  466cc6:	90                   	nop
  466cc7:	90                   	nop
  466cc8:	90                   	nop
  466cc9:	90                   	nop
  466cca:	90                   	nop
  466ccb:	90                   	nop
  466ccc:	90                   	nop
  466ccd:	90                   	nop
  466cce:	90                   	nop
  466ccf:	90                   	nop
  466cd0:	cc                   	int3
  466cd1:	cc                   	int3
  466cd2:	cc                   	int3
  466cd3:	cc                   	int3
  466cd4:	cc                   	int3
  466cd5:	cc                   	int3
  466cd6:	cc                   	int3
  466cd7:	cc                   	int3
  466cd8:	cc                   	int3
  466cd9:	cc                   	int3
  466cda:	cc                   	int3
  466cdb:	cc                   	int3
  466cdc:	cc                   	int3
  466cdd:	cc                   	int3
  466cde:	cc                   	int3
  466cdf:	cc                   	int3
  466ce0:	cc                   	int3
  466ce1:	cc                   	int3
  466ce2:	cc                   	int3
  466ce3:	cc                   	int3
  466ce4:	cc                   	int3
  466ce5:	cc                   	int3
  466ce6:	cc                   	int3
  466ce7:	cc                   	int3
  466ce8:	cc                   	int3
  466ce9:	cc                   	int3
  466cea:	cc                   	int3
  466ceb:	cc                   	int3
  466cec:	cc                   	int3
  466ced:	cc                   	int3
  466cee:	cc                   	int3
  466cef:	cc                   	int3
  466cf0:	cc                   	int3
  466cf1:	cc                   	int3
  466cf2:	cc                   	int3
  466cf3:	cc                   	int3
  466cf4:	cc                   	int3
  466cf5:	cc                   	int3
  466cf6:	cc                   	int3
  466cf7:	cc                   	int3
  466cf8:	cc                   	int3
  466cf9:	cc                   	int3
  466cfa:	cc                   	int3
  466cfb:	cc                   	int3
  466cfc:	cc                   	int3
  466cfd:	cc                   	int3
  466cfe:	cc                   	int3
  466cff:	cc                   	int3
  466d00:	cc                   	int3
  466d01:	cc                   	int3
  466d02:	cc                   	int3
  466d03:	cc                   	int3
  466d04:	cc                   	int3
  466d05:	cc                   	int3
  466d06:	cc                   	int3
  466d07:	cc                   	int3
  466d08:	cc                   	int3
  466d09:	cc                   	int3
  466d0a:	cc                   	int3
  466d0b:	cc                   	int3
  466d0c:	cc                   	int3
  466d0d:	cc                   	int3
  466d0e:	cc                   	int3
  466d0f:	cc                   	int3
  466d10:	cc                   	int3
  466d11:	cc                   	int3
  466d12:	cc                   	int3
  466d13:	cc                   	int3
  466d14:	cc                   	int3
  466d15:	cc                   	int3
  466d16:	cc                   	int3
  466d17:	cc                   	int3
  466d18:	cc                   	int3
  466d19:	cc                   	int3
  466d1a:	cc                   	int3
  466d1b:	cc                   	int3
  466d1c:	cc                   	int3
  466d1d:	cc                   	int3
  466d1e:	cc                   	int3
  466d1f:	cc                   	int3
  466d20:	cc                   	int3
  466d21:	cc                   	int3
  466d22:	cc                   	int3
  466d23:	cc                   	int3
  466d24:	cc                   	int3
  466d25:	cc                   	int3
  466d26:	cc                   	int3
  466d27:	cc                   	int3
  466d28:	cc                   	int3
  466d29:	cc                   	int3
  466d2a:	cc                   	int3
  466d2b:	cc                   	int3
  466d2c:	cc                   	int3
  466d2d:	cc                   	int3
  466d2e:	cc                   	int3
  466d2f:	cc                   	int3
  466d30:	cc                   	int3
  466d31:	cc                   	int3
  466d32:	cc                   	int3
  466d33:	cc                   	int3
  466d34:	cc                   	int3
  466d35:	cc                   	int3
  466d36:	cc                   	int3
  466d37:	cc                   	int3
  466d38:	cc                   	int3
  466d39:	cc                   	int3
  466d3a:	cc                   	int3
  466d3b:	cc                   	int3
  466d3c:	cc                   	int3
  466d3d:	cc                   	int3
  466d3e:	cc                   	int3
  466d3f:	cc                   	int3
  466d40:	cc                   	int3
  466d41:	cc                   	int3
  466d42:	cc                   	int3
  466d43:	cc                   	int3
  466d44:	cc                   	int3
  466d45:	cc                   	int3
  466d46:	cc                   	int3
  466d47:	cc                   	int3
  466d48:	cc                   	int3
  466d49:	cc                   	int3
  466d4a:	cc                   	int3
  466d4b:	cc                   	int3
  466d4c:	cc                   	int3
  466d4d:	cc                   	int3
  466d4e:	cc                   	int3
  466d4f:	cc                   	int3
  466d50:	cc                   	int3
  466d51:	cc                   	int3
  466d52:	cc                   	int3
  466d53:	cc                   	int3
  466d54:	cc                   	int3
  466d55:	cc                   	int3
  466d56:	cc                   	int3
  466d57:	cc                   	int3
  466d58:	cc                   	int3
  466d59:	cc                   	int3
  466d5a:	cc                   	int3
  466d5b:	cc                   	int3
  466d5c:	cc                   	int3
  466d5d:	cc                   	int3
  466d5e:	cc                   	int3
  466d5f:	cc                   	int3
  466d60:	cc                   	int3
  466d61:	cc                   	int3
  466d62:	cc                   	int3
  466d63:	cc                   	int3
  466d64:	cc                   	int3
  466d65:	cc                   	int3
  466d66:	cc                   	int3
  466d67:	cc                   	int3
  466d68:	cc                   	int3
  466d69:	cc                   	int3
  466d6a:	cc                   	int3
  466d6b:	cc                   	int3
  466d6c:	cc                   	int3
  466d6d:	cc                   	int3
  466d6e:	cc                   	int3
  466d6f:	cc                   	int3
  466d70:	cc                   	int3
  466d71:	cc                   	int3
  466d72:	cc                   	int3
  466d73:	cc                   	int3
  466d74:	cc                   	int3
  466d75:	cc                   	int3
  466d76:	cc                   	int3
  466d77:	cc                   	int3
  466d78:	cc                   	int3
  466d79:	cc                   	int3
  466d7a:	cc                   	int3
  466d7b:	cc                   	int3
  466d7c:	cc                   	int3
  466d7d:	cc                   	int3
  466d7e:	cc                   	int3
  466d7f:	cc                   	int3
  466d80:	cc                   	int3
  466d81:	cc                   	int3
  466d82:	cc                   	int3
  466d83:	cc                   	int3
  466d84:	cc                   	int3
  466d85:	cc                   	int3
  466d86:	cc                   	int3
  466d87:	cc                   	int3
  466d88:	cc                   	int3
  466d89:	cc                   	int3
  466d8a:	cc                   	int3
  466d8b:	cc                   	int3
  466d8c:	cc                   	int3
  466d8d:	cc                   	int3
  466d8e:	cc                   	int3
  466d8f:	cc                   	int3
  466d90:	cc                   	int3
  466d91:	cc                   	int3
  466d92:	cc                   	int3
  466d93:	cc                   	int3
  466d94:	cc                   	int3
  466d95:	cc                   	int3
  466d96:	cc                   	int3
  466d97:	cc                   	int3
  466d98:	cc                   	int3
  466d99:	cc                   	int3
  466d9a:	cc                   	int3
  466d9b:	cc                   	int3
  466d9c:	cc                   	int3
  466d9d:	cc                   	int3
  466d9e:	cc                   	int3
  466d9f:	cc                   	int3
  466da0:	cc                   	int3
  466da1:	cc                   	int3
  466da2:	cc                   	int3
  466da3:	cc                   	int3
  466da4:	cc                   	int3
  466da5:	cc                   	int3
  466da6:	cc                   	int3
  466da7:	cc                   	int3
  466da8:	cc                   	int3
  466da9:	cc                   	int3
  466daa:	cc                   	int3
  466dab:	cc                   	int3
  466dac:	cc                   	int3
  466dad:	cc                   	int3
  466dae:	cc                   	int3
  466daf:	cc                   	int3
