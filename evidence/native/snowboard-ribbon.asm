
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00489c40 <.text+0x88c40>:
  489c40:	a1 c8 b2 5a 00       	mov    eax,ds:0x5ab2c8
  489c45:	81 ec ec 06 00 00    	sub    esp,0x6ec
  489c4b:	40                   	inc    eax
  489c4c:	53                   	push   ebx
  489c4d:	55                   	push   ebp
  489c4e:	56                   	push   esi
  489c4f:	25 01 00 00 80       	and    eax,0x80000001
  489c54:	57                   	push   edi
  489c55:	79 05                	jns    0x489c5c
  489c57:	48                   	dec    eax
  489c58:	83 c8 fe             	or     eax,0xfffffffe
  489c5b:	40                   	inc    eax
  489c5c:	a3 c8 b2 5a 00       	mov    ds:0x5ab2c8,eax
  489c61:	75 37                	jne    0x489c9a
  489c63:	b8 dc a7 5a 00       	mov    eax,0x5aa7dc
  489c68:	ba 5e 08 00 00       	mov    edx,0x85e
  489c6d:	8d 78 dc             	lea    edi,[eax-0x24]
  489c70:	b9 0a 00 00 00       	mov    ecx,0xa
  489c75:	8d 77 d8             	lea    esi,[edi-0x28]
  489c78:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  489c7a:	83 38 00             	cmp    DWORD PTR [eax],0x0
  489c7d:	7c 10                	jl     0x489c8f
  489c7f:	81 fa ff 00 00 00    	cmp    edx,0xff
  489c85:	89 10                	mov    DWORD PTR [eax],edx
  489c87:	7e 06                	jle    0x489c8f
  489c89:	c7 00 ff 00 00 00    	mov    DWORD PTR [eax],0xff
  489c8f:	83 ea 2a             	sub    edx,0x2a
  489c92:	83 e8 28             	sub    eax,0x28
  489c95:	83 fa 2a             	cmp    edx,0x2a
  489c98:	7d d3                	jge    0x489c6d
  489c9a:	8b bc 24 04 07 00 00 	mov    edi,DWORD PTR [esp+0x704]
  489ca1:	8b cf                	mov    ecx,edi
  489ca3:	8b 11                	mov    edx,DWORD PTR [ecx]
  489ca5:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  489ca9:	8b 15 00 a0 5a 00    	mov    edx,DWORD PTR ds:0x5aa000
  489caf:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  489cb3:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  489cb6:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  489cba:	d8 64 24 10          	fsub   DWORD PTR [esp+0x10]
  489cbe:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  489cc1:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  489cc5:	a1 04 a0 5a 00       	mov    eax,ds:0x5aa004
  489cca:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
  489cce:	8b 0d 08 a0 5a 00    	mov    ecx,DWORD PTR ds:0x5aa008
  489cd4:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  489cd8:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  489cdc:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  489ce0:	d8 64 24 14          	fsub   DWORD PTR [esp+0x14]
  489ce4:	89 4c 24 18          	mov    DWORD PTR [esp+0x18],ecx
  489ce8:	8b d7                	mov    edx,edi
  489cea:	8b 02                	mov    eax,DWORD PTR [edx]
  489cec:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  489cf0:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  489cf4:	d8 64 24 18          	fsub   DWORD PTR [esp+0x18]
  489cf8:	a3 d8 9f 5a 00       	mov    ds:0x5a9fd8,eax
  489cfd:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  489d00:	89 0d dc 9f 5a 00    	mov    DWORD PTR ds:0x5a9fdc,ecx
  489d06:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  489d09:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  489d0d:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  489d11:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  489d15:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  489d19:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  489d1d:	89 15 e0 9f 5a 00    	mov    DWORD PTR ds:0x5a9fe0,edx
  489d23:	de c1                	faddp  st(1),st
  489d25:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  489d29:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  489d2d:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  489d31:	d8 44 24 28          	fadd   DWORD PTR [esp+0x28]
  489d35:	d9 fa                	fsqrt
  489d37:	dc 1d 20 70 4c 00    	fcomp  QWORD PTR ds:0x4c7020
  489d3d:	df e0                	fnstsw ax
  489d3f:	f6 c4 41             	test   ah,0x41
  489d42:	0f 85 88 01 00 00    	jne    0x489ed0
  489d48:	8d 44 24 40          	lea    eax,[esp+0x40]
  489d4c:	50                   	push   eax
  489d4d:	e8 04 8b f7 ff       	call   0x402856
  489d52:	8b 8c 24 14 07 00 00 	mov    ecx,DWORD PTR [esp+0x714]
  489d59:	8d 54 24 44          	lea    edx,[esp+0x44]
  489d5d:	51                   	push   ecx
  489d5e:	52                   	push   edx
  489d5f:	e8 e7 81 f7 ff       	call   0x401f4b
  489d64:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  489d68:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  489d6c:	d9 fa                	fsqrt
  489d6e:	d9 c9                	fxch   st(1)
  489d70:	d9 c9                	fxch   st(1)
  489d72:	d9 f3                	fpatan
  489d74:	dc 2d 90 75 4c 00    	fsubr  QWORD PTR ds:0x4c7590
  489d7a:	dc 0d 80 75 4c 00    	fmul   QWORD PTR ds:0x4c7580
  489d80:	e8 bb 92 02 00       	call   0x4b3040
  489d85:	50                   	push   eax
  489d86:	8d 44 24 50          	lea    eax,[esp+0x50]
  489d8a:	50                   	push   eax
  489d8b:	e8 35 94 f7 ff       	call   0x4031c5
  489d90:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  489d94:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  489d98:	d9 f3                	fpatan
  489d9a:	dc 0d 80 75 4c 00    	fmul   QWORD PTR ds:0x4c7580
  489da0:	e8 9b 92 02 00       	call   0x4b3040
  489da5:	8d 4c 24 54          	lea    ecx,[esp+0x54]
  489da9:	50                   	push   eax
  489daa:	51                   	push   ecx
  489dab:	e8 e3 8e f7 ff       	call   0x402c93
  489db0:	8d 54 24 48          	lea    edx,[esp+0x48]
  489db4:	8d 44 24 5c          	lea    eax,[esp+0x5c]
  489db8:	52                   	push   edx
  489db9:	50                   	push   eax
  489dba:	e8 d9 84 f7 ff       	call   0x402298
  489dbf:	8b 0d a0 b2 5a 00    	mov    ecx,DWORD PTR ds:0x5ab2a0
  489dc5:	83 c4 24             	add    esp,0x24
  489dc8:	f7 d9                	neg    ecx
  489dca:	1b c9                	sbb    ecx,ecx
  489dcc:	33 f6                	xor    esi,esi
  489dce:	89 0d e4 9f 5a 00    	mov    DWORD PTR ds:0x5a9fe4,ecx
  489dd4:	83 cb ff             	or     ebx,0xffffffff
  489dd7:	d9 86 38 d6 4d 00    	fld    DWORD PTR [esi+0x4dd638]
  489ddd:	d9 86 3c d6 4d 00    	fld    DWORD PTR [esi+0x4dd63c]
  489de3:	d9 86 40 d6 4d 00    	fld    DWORD PTR [esi+0x4dd640]
  489de9:	d9 44 24 60          	fld    DWORD PTR [esp+0x60]
  489ded:	d8 c9                	fmul   st,st(1)
  489def:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  489df3:	d8 cb                	fmul   st,st(3)
  489df5:	8d be c0 9f 5a 00    	lea    edi,[esi+0x5a9fc0]
  489dfb:	6a 00                	push   0x0
  489dfd:	8b d7                	mov    edx,edi
  489dff:	6a 01                	push   0x1
  489e01:	de c1                	faddp  st(1),st
  489e03:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  489e07:	d8 cc                	fmul   st,st(4)
  489e09:	de c1                	faddp  st(1),st
  489e0b:	d8 44 24 78          	fadd   DWORD PTR [esp+0x78]
  489e0f:	d9 1f                	fstp   DWORD PTR [edi]
  489e11:	d9 44 24 6c          	fld    DWORD PTR [esp+0x6c]
  489e15:	d8 c9                	fmul   st,st(1)
  489e17:	d9 44 24 5c          	fld    DWORD PTR [esp+0x5c]
  489e1b:	d8 cb                	fmul   st,st(3)
  489e1d:	de c1                	faddp  st(1),st
  489e1f:	d9 44 24 4c          	fld    DWORD PTR [esp+0x4c]
  489e23:	d8 cc                	fmul   st,st(4)
  489e25:	de c1                	faddp  st(1),st
  489e27:	d8 44 24 7c          	fadd   DWORD PTR [esp+0x7c]
  489e2b:	d9 9e c4 9f 5a 00    	fstp   DWORD PTR [esi+0x5a9fc4]
  489e31:	d9 44 24 70          	fld    DWORD PTR [esp+0x70]
  489e35:	d8 c9                	fmul   st,st(1)
  489e37:	d9 44 24 60          	fld    DWORD PTR [esp+0x60]
  489e3b:	d8 cb                	fmul   st,st(3)
  489e3d:	de c1                	faddp  st(1),st
  489e3f:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  489e43:	d8 cc                	fmul   st,st(4)
  489e45:	de c1                	faddp  st(1),st
  489e47:	d8 84 24 80 00 00 00 	fadd   DWORD PTR [esp+0x80]
  489e4e:	d9 9e c8 9f 5a 00    	fstp   DWORD PTR [esi+0x5a9fc8]
  489e54:	8b 02                	mov    eax,DWORD PTR [edx]
  489e56:	dd d8                	fstp   st(0)
  489e58:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  489e5b:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  489e5f:	dd d8                	fstp   st(0)
  489e61:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  489e64:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  489e68:	dd d8                	fstp   st(0)
  489e6a:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  489e6e:	d8 05 14 71 4c 00    	fadd   DWORD PTR ds:0x4c7114
  489e74:	8d 84 24 88 00 00 00 	lea    eax,[esp+0x88]
  489e7b:	8d 4c 24 18          	lea    ecx,[esp+0x18]
  489e7f:	50                   	push   eax
  489e80:	51                   	push   ecx
  489e81:	89 54 24 28          	mov    DWORD PTR [esp+0x28],edx
  489e85:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  489e89:	e8 6e 75 f7 ff       	call   0x4013fc
  489e8e:	83 c4 10             	add    esp,0x10
  489e91:	85 c0                	test   eax,eax
  489e93:	74 24                	je     0x489eb9
  489e95:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  489e99:	dc 05 b0 74 4c 00    	fadd   QWORD PTR ds:0x4c74b0
  489e9f:	8b 54 24 10          	mov    edx,DWORD PTR [esp+0x10]
  489ea3:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  489ea7:	89 17                	mov    DWORD PTR [edi],edx
  489ea9:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  489ead:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  489eb1:	89 47 04             	mov    DWORD PTR [edi+0x4],eax
  489eb4:	89 4f 08             	mov    DWORD PTR [edi+0x8],ecx
  489eb7:	eb 06                	jmp    0x489ebf
  489eb9:	89 1d e4 9f 5a 00    	mov    DWORD PTR ds:0x5a9fe4,ebx
  489ebf:	83 c6 0c             	add    esi,0xc
  489ec2:	83 fe 18             	cmp    esi,0x18
  489ec5:	0f 8c 0c ff ff ff    	jl     0x489dd7
  489ecb:	e9 96 00 00 00       	jmp    0x489f66
  489ed0:	be c0 9f 5a 00       	mov    esi,0x5a9fc0
  489ed5:	8b d7                	mov    edx,edi
  489ed7:	8b c6                	mov    eax,esi
  489ed9:	6a 00                	push   0x0
  489edb:	6a 00                	push   0x0
  489edd:	8b 0a                	mov    ecx,DWORD PTR [edx]
  489edf:	89 08                	mov    DWORD PTR [eax],ecx
  489ee1:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  489ee4:	89 48 04             	mov    DWORD PTR [eax+0x4],ecx
  489ee7:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  489eea:	89 50 08             	mov    DWORD PTR [eax+0x8],edx
  489eed:	8b c7                	mov    eax,edi
  489eef:	8b 08                	mov    ecx,DWORD PTR [eax]
  489ef1:	89 4c 24 18          	mov    DWORD PTR [esp+0x18],ecx
  489ef5:	8d 8c 24 88 00 00 00 	lea    ecx,[esp+0x88]
  489efc:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  489eff:	51                   	push   ecx
  489f00:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  489f04:	8d 54 24 1c          	lea    edx,[esp+0x1c]
  489f08:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  489f0c:	d8 05 14 71 4c 00    	fadd   DWORD PTR ds:0x4c7114
  489f12:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  489f15:	52                   	push   edx
  489f16:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  489f1a:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  489f1e:	e8 d9 74 f7 ff       	call   0x4013fc
  489f23:	83 c4 10             	add    esp,0x10
  489f26:	85 c0                	test   eax,eax
  489f28:	74 24                	je     0x489f4e
  489f2a:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  489f2e:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  489f34:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
  489f38:	8b c6                	mov    eax,esi
  489f3a:	89 08                	mov    DWORD PTR [eax],ecx
  489f3c:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  489f40:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  489f44:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  489f48:	89 50 04             	mov    DWORD PTR [eax+0x4],edx
  489f4b:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  489f4e:	83 c6 0c             	add    esi,0xc
  489f51:	81 fe d8 9f 5a 00    	cmp    esi,0x5a9fd8
  489f57:	0f 8c 78 ff ff ff    	jl     0x489ed5
  489f5d:	83 cb ff             	or     ebx,0xffffffff
  489f60:	89 1d e4 9f 5a 00    	mov    DWORD PTR ds:0x5a9fe4,ebx
  489f66:	8b 84 24 14 07 00 00 	mov    eax,DWORD PTR [esp+0x714]
  489f6d:	85 c0                	test   eax,eax
  489f6f:	75 06                	jne    0x489f77
  489f71:	89 1d e4 9f 5a 00    	mov    DWORD PTR ds:0x5a9fe4,ebx
  489f77:	8d 54 24 3c          	lea    edx,[esp+0x3c]
  489f7b:	8d 44 24 38          	lea    eax,[esp+0x38]
  489f7f:	52                   	push   edx
  489f80:	50                   	push   eax
  489f81:	ff 15 d0 cd 5c 00    	call   DWORD PTR ds:0x5ccdd0
  489f87:	8b 74 24 44          	mov    esi,DWORD PTR [esp+0x44]
  489f8b:	83 c4 08             	add    esp,0x8
  489f8e:	8d 8c 24 ac 00 00 00 	lea    ecx,[esp+0xac]
  489f95:	ba c0 9f 5a 00       	mov    edx,0x5a9fc0
  489f9a:	8b 42 24             	mov    eax,DWORD PTR [edx+0x24]
  489f9d:	85 c0                	test   eax,eax
  489f9f:	7d 43                	jge    0x489fe4
  489fa1:	81 7c 24 38 02 10 00 	cmp    DWORD PTR [esp+0x38],0x1002
  489fa8:	00 
  489fa9:	75 39                	jne    0x489fe4
  489fab:	81 fe 42 47 00 00    	cmp    esi,0x4742
  489fb1:	74 18                	je     0x489fcb
  489fb3:	81 fe 44 47 00 00    	cmp    esi,0x4744
  489fb9:	74 10                	je     0x489fcb
  489fbb:	81 fe 49 47 00 00    	cmp    esi,0x4749
  489fc1:	74 08                	je     0x489fcb
  489fc3:	81 fe 50 47 00 00    	cmp    esi,0x4750
  489fc9:	75 19                	jne    0x489fe4
  489fcb:	8b da                	mov    ebx,edx
  489fcd:	8d 79 f0             	lea    edi,[ecx-0x10]
  489fd0:	8b 2b                	mov    ebp,DWORD PTR [ebx]
  489fd2:	89 2f                	mov    DWORD PTR [edi],ebp
  489fd4:	8b 6b 04             	mov    ebp,DWORD PTR [ebx+0x4]
  489fd7:	89 6f 04             	mov    DWORD PTR [edi+0x4],ebp
  489fda:	8b 5b 08             	mov    ebx,DWORD PTR [ebx+0x8]
  489fdd:	89 5f 08             	mov    DWORD PTR [edi+0x8],ebx
  489fe0:	8b fa                	mov    edi,edx
  489fe2:	eb 18                	jmp    0x489ffc
  489fe4:	8b da                	mov    ebx,edx
  489fe6:	8d 79 f0             	lea    edi,[ecx-0x10]
  489fe9:	8b 2b                	mov    ebp,DWORD PTR [ebx]
  489feb:	89 2f                	mov    DWORD PTR [edi],ebp
  489fed:	8b 6b 04             	mov    ebp,DWORD PTR [ebx+0x4]
  489ff0:	89 6f 04             	mov    DWORD PTR [edi+0x4],ebp
  489ff3:	8b 5b 08             	mov    ebx,DWORD PTR [ebx+0x8]
  489ff6:	89 5f 08             	mov    DWORD PTR [edi+0x8],ebx
  489ff9:	8d 7a 0c             	lea    edi,[edx+0xc]
  489ffc:	8b 2f                	mov    ebp,DWORD PTR [edi]
  489ffe:	8b d9                	mov    ebx,ecx
  48a000:	85 c0                	test   eax,eax
  48a002:	89 2b                	mov    DWORD PTR [ebx],ebp
  48a004:	8b 6f 04             	mov    ebp,DWORD PTR [edi+0x4]
  48a007:	8b 7f 08             	mov    edi,DWORD PTR [edi+0x8]
  48a00a:	89 6b 04             	mov    DWORD PTR [ebx+0x4],ebp
  48a00d:	89 7b 08             	mov    DWORD PTR [ebx+0x8],edi
  48a010:	7d 02                	jge    0x48a014
  48a012:	33 c0                	xor    eax,eax
  48a014:	c1 e0 18             	shl    eax,0x18
  48a017:	0d 3c 3c 3c 00       	or     eax,0x3c3c3c
  48a01c:	83 c2 28             	add    edx,0x28
  48a01f:	89 41 fc             	mov    DWORD PTR [ecx-0x4],eax
  48a022:	89 41 0c             	mov    DWORD PTR [ecx+0xc],eax
  48a025:	83 c1 20             	add    ecx,0x20
  48a028:	81 fa b8 a7 5a 00    	cmp    edx,0x5aa7b8
  48a02e:	0f 8c 66 ff ff ff    	jl     0x489f9a
  48a034:	8b 94 24 00 07 00 00 	mov    edx,DWORD PTR [esp+0x700]
  48a03b:	8d 8c 24 9c 00 00 00 	lea    ecx,[esp+0x9c]
  48a042:	51                   	push   ecx
  48a043:	52                   	push   edx
  48a044:	e8 53 74 f7 ff       	call   0x40149c
  48a049:	83 c4 08             	add    esp,0x8
  48a04c:	5f                   	pop    edi
  48a04d:	5e                   	pop    esi
  48a04e:	5d                   	pop    ebp
  48a04f:	5b                   	pop    ebx
  48a050:	81 c4 ec 06 00 00    	add    esp,0x6ec
  48a056:	c3                   	ret
  48a057:	90                   	nop
  48a058:	90                   	nop
  48a059:	90                   	nop
  48a05a:	90                   	nop
  48a05b:	90                   	nop
  48a05c:	90                   	nop
  48a05d:	90                   	nop
  48a05e:	90                   	nop
  48a05f:	90                   	nop
  48a060:	cc                   	int3
  48a061:	cc                   	int3
  48a062:	cc                   	int3
  48a063:	cc                   	int3
  48a064:	cc                   	int3
  48a065:	cc                   	int3
  48a066:	cc                   	int3
  48a067:	cc                   	int3
  48a068:	cc                   	int3
  48a069:	cc                   	int3
  48a06a:	cc                   	int3
  48a06b:	cc                   	int3
  48a06c:	cc                   	int3
  48a06d:	cc                   	int3
  48a06e:	cc                   	int3
  48a06f:	cc                   	int3
  48a070:	cc                   	int3
  48a071:	cc                   	int3
  48a072:	cc                   	int3
  48a073:	cc                   	int3
  48a074:	cc                   	int3
  48a075:	cc                   	int3
  48a076:	cc                   	int3
  48a077:	cc                   	int3
  48a078:	cc                   	int3
  48a079:	cc                   	int3
  48a07a:	cc                   	int3
  48a07b:	cc                   	int3
  48a07c:	cc                   	int3
  48a07d:	cc                   	int3
  48a07e:	cc                   	int3
  48a07f:	cc                   	int3
  48a080:	cc                   	int3
  48a081:	cc                   	int3
  48a082:	cc                   	int3
  48a083:	cc                   	int3
  48a084:	cc                   	int3
  48a085:	cc                   	int3
  48a086:	cc                   	int3
  48a087:	cc                   	int3
  48a088:	cc                   	int3
  48a089:	cc                   	int3
  48a08a:	cc                   	int3
  48a08b:	cc                   	int3
  48a08c:	cc                   	int3
  48a08d:	cc                   	int3
  48a08e:	cc                   	int3
  48a08f:	cc                   	int3
  48a090:	cc                   	int3
  48a091:	cc                   	int3
  48a092:	cc                   	int3
  48a093:	cc                   	int3
  48a094:	cc                   	int3
  48a095:	cc                   	int3
  48a096:	cc                   	int3
  48a097:	cc                   	int3
  48a098:	cc                   	int3
  48a099:	cc                   	int3
  48a09a:	cc                   	int3
  48a09b:	cc                   	int3
  48a09c:	cc                   	int3
  48a09d:	cc                   	int3
  48a09e:	cc                   	int3
  48a09f:	cc                   	int3
  48a0a0:	cc                   	int3
  48a0a1:	cc                   	int3
  48a0a2:	cc                   	int3
  48a0a3:	cc                   	int3
  48a0a4:	cc                   	int3
  48a0a5:	cc                   	int3
  48a0a6:	cc                   	int3
  48a0a7:	cc                   	int3
  48a0a8:	cc                   	int3
  48a0a9:	cc                   	int3
  48a0aa:	cc                   	int3
  48a0ab:	cc                   	int3
  48a0ac:	cc                   	int3
  48a0ad:	cc                   	int3
  48a0ae:	cc                   	int3
  48a0af:	cc                   	int3
  48a0b0:	cc                   	int3
  48a0b1:	cc                   	int3
  48a0b2:	cc                   	int3
  48a0b3:	cc                   	int3
  48a0b4:	cc                   	int3
  48a0b5:	cc                   	int3
  48a0b6:	cc                   	int3
  48a0b7:	cc                   	int3
  48a0b8:	cc                   	int3
  48a0b9:	cc                   	int3
  48a0ba:	cc                   	int3
  48a0bb:	cc                   	int3
  48a0bc:	cc                   	int3
  48a0bd:	cc                   	int3
  48a0be:	cc                   	int3
  48a0bf:	cc                   	int3
  48a0c0:	cc                   	int3
  48a0c1:	cc                   	int3
  48a0c2:	cc                   	int3
  48a0c3:	cc                   	int3
  48a0c4:	cc                   	int3
  48a0c5:	cc                   	int3
  48a0c6:	cc                   	int3
  48a0c7:	cc                   	int3
  48a0c8:	cc                   	int3
  48a0c9:	cc                   	int3
  48a0ca:	cc                   	int3
  48a0cb:	cc                   	int3
  48a0cc:	cc                   	int3
  48a0cd:	cc                   	int3
  48a0ce:	cc                   	int3
  48a0cf:	cc                   	int3
  48a0d0:	cc                   	int3
  48a0d1:	cc                   	int3
  48a0d2:	cc                   	int3
  48a0d3:	cc                   	int3
  48a0d4:	cc                   	int3
  48a0d5:	cc                   	int3
  48a0d6:	cc                   	int3
  48a0d7:	cc                   	int3
  48a0d8:	cc                   	int3
  48a0d9:	cc                   	int3
  48a0da:	cc                   	int3
  48a0db:	cc                   	int3
  48a0dc:	cc                   	int3
  48a0dd:	cc                   	int3
  48a0de:	cc                   	int3
  48a0df:	cc                   	int3
  48a0e0:	cc                   	int3
  48a0e1:	cc                   	int3
  48a0e2:	cc                   	int3
  48a0e3:	cc                   	int3
  48a0e4:	cc                   	int3
  48a0e5:	cc                   	int3
  48a0e6:	cc                   	int3
  48a0e7:	cc                   	int3
  48a0e8:	cc                   	int3
  48a0e9:	cc                   	int3
  48a0ea:	cc                   	int3
  48a0eb:	cc                   	int3
  48a0ec:	cc                   	int3
  48a0ed:	cc                   	int3
  48a0ee:	cc                   	int3
  48a0ef:	cc                   	int3
  48a0f0:	cc                   	int3
  48a0f1:	cc                   	int3
  48a0f2:	cc                   	int3
  48a0f3:	cc                   	int3
  48a0f4:	cc                   	int3
  48a0f5:	cc                   	int3
  48a0f6:	cc                   	int3
  48a0f7:	cc                   	int3
  48a0f8:	cc                   	int3
  48a0f9:	cc                   	int3
  48a0fa:	cc                   	int3
  48a0fb:	cc                   	int3
  48a0fc:	cc                   	int3
  48a0fd:	cc                   	int3
  48a0fe:	cc                   	int3
  48a0ff:	cc                   	int3
  48a100:	cc                   	int3
  48a101:	cc                   	int3
  48a102:	cc                   	int3
  48a103:	cc                   	int3
  48a104:	cc                   	int3
  48a105:	cc                   	int3
  48a106:	cc                   	int3
  48a107:	cc                   	int3
  48a108:	cc                   	int3
  48a109:	cc                   	int3
  48a10a:	cc                   	int3
  48a10b:	cc                   	int3
  48a10c:	cc                   	int3
  48a10d:	cc                   	int3
  48a10e:	cc                   	int3
  48a10f:	cc                   	int3
  48a110:	cc                   	int3
  48a111:	cc                   	int3
  48a112:	cc                   	int3
  48a113:	cc                   	int3
  48a114:	cc                   	int3
  48a115:	cc                   	int3
  48a116:	cc                   	int3
  48a117:	cc                   	int3
  48a118:	cc                   	int3
  48a119:	cc                   	int3
  48a11a:	cc                   	int3
  48a11b:	cc                   	int3
  48a11c:	cc                   	int3
  48a11d:	cc                   	int3
  48a11e:	cc                   	int3
  48a11f:	cc                   	int3
  48a120:	cc                   	int3
  48a121:	cc                   	int3
  48a122:	cc                   	int3
  48a123:	cc                   	int3
  48a124:	cc                   	int3
  48a125:	cc                   	int3
  48a126:	cc                   	int3
  48a127:	cc                   	int3
  48a128:	cc                   	int3
  48a129:	cc                   	int3
  48a12a:	cc                   	int3
  48a12b:	cc                   	int3
  48a12c:	cc                   	int3
  48a12d:	cc                   	int3
  48a12e:	cc                   	int3
  48a12f:	cc                   	int3
  48a130:	cc                   	int3
  48a131:	cc                   	int3
  48a132:	cc                   	int3
  48a133:	cc                   	int3
  48a134:	cc                   	int3
  48a135:	cc                   	int3
  48a136:	cc                   	int3
  48a137:	cc                   	int3
  48a138:	cc                   	int3
  48a139:	cc                   	int3
  48a13a:	cc                   	int3
  48a13b:	cc                   	int3
  48a13c:	cc                   	int3
  48a13d:	cc                   	int3
  48a13e:	cc                   	int3
  48a13f:	cc                   	int3
  48a140:	cc                   	int3
  48a141:	cc                   	int3
  48a142:	cc                   	int3
  48a143:	cc                   	int3
  48a144:	cc                   	int3
  48a145:	cc                   	int3
  48a146:	cc                   	int3
  48a147:	cc                   	int3
  48a148:	cc                   	int3
  48a149:	cc                   	int3
  48a14a:	cc                   	int3
  48a14b:	cc                   	int3
  48a14c:	cc                   	int3
  48a14d:	cc                   	int3
  48a14e:	cc                   	int3
  48a14f:	cc                   	int3
  48a150:	cc                   	int3
  48a151:	cc                   	int3
  48a152:	cc                   	int3
  48a153:	cc                   	int3
  48a154:	cc                   	int3
  48a155:	cc                   	int3
  48a156:	cc                   	int3
  48a157:	cc                   	int3
  48a158:	cc                   	int3
  48a159:	cc                   	int3
  48a15a:	cc                   	int3
  48a15b:	cc                   	int3
  48a15c:	cc                   	int3
  48a15d:	cc                   	int3
  48a15e:	cc                   	int3
  48a15f:	cc                   	int3
  48a160:	cc                   	int3
  48a161:	cc                   	int3
  48a162:	cc                   	int3
  48a163:	cc                   	int3
  48a164:	cc                   	int3
  48a165:	cc                   	int3
  48a166:	cc                   	int3
  48a167:	cc                   	int3
  48a168:	cc                   	int3
  48a169:	cc                   	int3
  48a16a:	cc                   	int3
  48a16b:	cc                   	int3
  48a16c:	cc                   	int3
  48a16d:	cc                   	int3
  48a16e:	cc                   	int3
  48a16f:	cc                   	int3
