
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00481c20 <.text+0x80c20>:
  481c20:	83 ec 0c             	sub    esp,0xc
  481c23:	55                   	push   ebp
  481c24:	56                   	push   esi
  481c25:	8b 74 24 18          	mov    esi,DWORD PTR [esp+0x18]
  481c29:	57                   	push   edi
  481c2a:	8b 7c 24 20          	mov    edi,DWORD PTR [esp+0x20]
  481c2e:	33 ed                	xor    ebp,ebp
  481c30:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  481c33:	8b d6                	mov    edx,esi
  481c35:	8b 47 34             	mov    eax,DWORD PTR [edi+0x34]
  481c38:	c1 e0 02             	shl    eax,0x2
  481c3b:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  481c3f:	8b c8                	mov    ecx,eax
  481c41:	db 44 24 1c          	fild   DWORD PTR [esp+0x1c]
  481c45:	0f af c8             	imul   ecx,eax
  481c48:	d9 c0                	fld    st(0)
  481c4a:	d8 4f 24             	fmul   DWORD PTR [edi+0x24]
  481c4d:	d8 0f                	fmul   DWORD PTR [edi]
  481c4f:	d8 47 18             	fadd   DWORD PTR [edi+0x18]
  481c52:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  481c56:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  481c5a:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  481c5e:	d9 c0                	fld    st(0)
  481c60:	d8 4f 2c             	fmul   DWORD PTR [edi+0x2c]
  481c63:	d8 0f                	fmul   DWORD PTR [edi]
  481c65:	d8 47 20             	fadd   DWORD PTR [edi+0x20]
  481c68:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  481c6c:	d8 4f 28             	fmul   DWORD PTR [edi+0x28]
  481c6f:	db 44 24 1c          	fild   DWORD PTR [esp+0x1c]
  481c73:	d8 4f 08             	fmul   DWORD PTR [edi+0x8]
  481c76:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  481c7c:	de e9                	fsubp  st(1),st
  481c7e:	d8 4f 04             	fmul   DWORD PTR [edi+0x4]
  481c81:	d8 47 1c             	fadd   DWORD PTR [edi+0x1c]
  481c84:	89 02                	mov    DWORD PTR [edx],eax
  481c86:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  481c8a:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  481c8e:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
  481c92:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  481c95:	89 42 08             	mov    DWORD PTR [edx+0x8],eax
  481c98:	8b 57 24             	mov    edx,DWORD PTR [edi+0x24]
  481c9b:	8d 46 0c             	lea    eax,[esi+0xc]
  481c9e:	8b c8                	mov    ecx,eax
  481ca0:	89 11                	mov    DWORD PTR [ecx],edx
  481ca2:	8b 57 28             	mov    edx,DWORD PTR [edi+0x28]
  481ca5:	89 51 04             	mov    DWORD PTR [ecx+0x4],edx
  481ca8:	8b 57 2c             	mov    edx,DWORD PTR [edi+0x2c]
  481cab:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  481cae:	d9 00                	fld    DWORD PTR [eax]
  481cb0:	d8 0d 9c 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a9c
  481cb6:	d9 18                	fstp   DWORD PTR [eax]
  481cb8:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  481cbb:	d8 0d 9c 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a9c
  481cc1:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  481cc4:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  481cc7:	d8 0d 9c 7a 4c 00    	fmul   DWORD PTR ds:0x4c7a9c
  481ccd:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  481cd0:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  481cd3:	c7 46 1c cd cc 4c 3d 	mov    DWORD PTR [esi+0x1c],0x3d4ccccd
  481cda:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  481cdd:	e8 e4 fa f7 ff       	call   0x4017c6
  481ce2:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  481ce8:	d8 05 f4 74 4c 00    	fadd   DWORD PTR ds:0x4c74f4
  481cee:	e8 4d 13 03 00       	call   0x4b3040
  481cf3:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  481cf6:	e8 cb fa f7 ff       	call   0x4017c6
  481cfb:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  481d01:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  481d04:	c7 46 44 88 88 88 00 	mov    DWORD PTR [esi+0x44],0x888888
  481d0b:	83 f8 ff             	cmp    eax,0xffffffff
  481d0e:	dc 05 40 74 4c 00    	fadd   QWORD PTR ds:0x4c7440
  481d14:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  481d17:	75 26                	jne    0x481d3f
  481d19:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  481d20:	a1 00 cc 58 00       	mov    eax,ds:0x58cc00
  481d25:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  481d28:	50                   	push   eax
  481d29:	51                   	push   ecx
  481d2a:	e8 4e 0c f8 ff       	call   0x40297d
  481d2f:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  481d32:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  481d35:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  481d38:	83 c4 08             	add    esp,0x8
  481d3b:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  481d3f:	5f                   	pop    edi
  481d40:	5e                   	pop    esi
  481d41:	5d                   	pop    ebp
  481d42:	83 c4 0c             	add    esp,0xc
  481d45:	c3                   	ret
  481d46:	90                   	nop
  481d47:	90                   	nop
  481d48:	90                   	nop
  481d49:	90                   	nop
  481d4a:	90                   	nop
  481d4b:	90                   	nop
  481d4c:	90                   	nop
  481d4d:	90                   	nop
  481d4e:	90                   	nop
  481d4f:	90                   	nop
  481d50:	cc                   	int3
  481d51:	cc                   	int3
  481d52:	cc                   	int3
  481d53:	cc                   	int3
  481d54:	cc                   	int3
  481d55:	cc                   	int3
  481d56:	cc                   	int3
  481d57:	cc                   	int3
  481d58:	cc                   	int3
  481d59:	cc                   	int3
  481d5a:	cc                   	int3
  481d5b:	cc                   	int3
  481d5c:	cc                   	int3
  481d5d:	cc                   	int3
  481d5e:	cc                   	int3
  481d5f:	cc                   	int3
  481d60:	cc                   	int3
  481d61:	cc                   	int3
  481d62:	cc                   	int3
  481d63:	cc                   	int3
  481d64:	cc                   	int3
  481d65:	cc                   	int3
  481d66:	cc                   	int3
  481d67:	cc                   	int3
  481d68:	cc                   	int3
  481d69:	cc                   	int3
  481d6a:	cc                   	int3
  481d6b:	cc                   	int3
  481d6c:	cc                   	int3
  481d6d:	cc                   	int3
  481d6e:	cc                   	int3
  481d6f:	cc                   	int3
  481d70:	cc                   	int3
  481d71:	cc                   	int3
  481d72:	cc                   	int3
  481d73:	cc                   	int3
  481d74:	cc                   	int3
  481d75:	cc                   	int3
  481d76:	cc                   	int3
  481d77:	cc                   	int3
  481d78:	cc                   	int3
  481d79:	cc                   	int3
  481d7a:	cc                   	int3
  481d7b:	cc                   	int3
  481d7c:	cc                   	int3
  481d7d:	cc                   	int3
  481d7e:	cc                   	int3
  481d7f:	cc                   	int3
  481d80:	cc                   	int3
  481d81:	cc                   	int3
  481d82:	cc                   	int3
  481d83:	cc                   	int3
  481d84:	cc                   	int3
  481d85:	cc                   	int3
  481d86:	cc                   	int3
  481d87:	cc                   	int3
  481d88:	cc                   	int3
  481d89:	cc                   	int3
  481d8a:	cc                   	int3
  481d8b:	cc                   	int3
  481d8c:	cc                   	int3
  481d8d:	cc                   	int3
  481d8e:	cc                   	int3
  481d8f:	cc                   	int3
  481d90:	cc                   	int3
  481d91:	cc                   	int3
  481d92:	cc                   	int3
  481d93:	cc                   	int3
  481d94:	cc                   	int3
  481d95:	cc                   	int3
  481d96:	cc                   	int3
  481d97:	cc                   	int3
  481d98:	cc                   	int3
  481d99:	cc                   	int3
  481d9a:	cc                   	int3
  481d9b:	cc                   	int3
  481d9c:	cc                   	int3
  481d9d:	cc                   	int3
  481d9e:	cc                   	int3
  481d9f:	cc                   	int3
  481da0:	83 ec 10             	sub    esp,0x10
  481da3:	53                   	push   ebx
  481da4:	55                   	push   ebp
  481da5:	56                   	push   esi
  481da6:	8b 74 24 20          	mov    esi,DWORD PTR [esp+0x20]
  481daa:	33 ed                	xor    ebp,ebp
  481dac:	8b 06                	mov    eax,DWORD PTR [esi]
  481dae:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  481db1:	3b c1                	cmp    eax,ecx
  481db3:	7d 3a                	jge    0x481def
  481db5:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  481dbb:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  481dc1:	3b ca                	cmp    ecx,edx
  481dc3:	7e 2a                	jle    0x481def
  481dc5:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  481dcb:	8b 5e 14             	mov    ebx,DWORD PTR [esi+0x14]
  481dce:	89 56 50             	mov    DWORD PTR [esi+0x50],edx
  481dd1:	8d 14 40             	lea    edx,[eax+eax*2]
  481dd4:	c1 e2 05             	shl    edx,0x5
  481dd7:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  481dda:	03 d3                	add    edx,ebx
  481ddc:	51                   	push   ecx
  481ddd:	52                   	push   edx
  481dde:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  481de1:	8b 06                	mov    eax,DWORD PTR [esi]
  481de3:	83 c4 08             	add    esp,0x8
  481de6:	40                   	inc    eax
  481de7:	89 ae 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebp
  481ded:	89 06                	mov    DWORD PTR [esi],eax
  481def:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  481df5:	d9 46 4c             	fld    DWORD PTR [esi+0x4c]
  481df8:	42                   	inc    edx
  481df9:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  481dff:	e8 3c 12 03 00       	call   0x4b3040
  481e04:	85 c0                	test   eax,eax
  481e06:	75 09                	jne    0x481e11
  481e08:	8b 86 88 00 00 00    	mov    eax,DWORD PTR [esi+0x88]
  481e0e:	40                   	inc    eax
  481e0f:	eb 0e                	jmp    0x481e1f
  481e11:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  481e17:	d8 46 4c             	fadd   DWORD PTR [esi+0x4c]
  481e1a:	e8 21 12 03 00       	call   0x4b3040
  481e1f:	3d 80 00 00 00       	cmp    eax,0x80
  481e24:	89 86 88 00 00 00    	mov    DWORD PTR [esi+0x88],eax
  481e2a:	7e 12                	jle    0x481e3e
  481e2c:	6a 01                	push   0x1
  481e2e:	56                   	push   esi
  481e2f:	e8 db f6 f7 ff       	call   0x40150f
  481e34:	83 c4 08             	add    esp,0x8
  481e37:	5e                   	pop    esi
  481e38:	5d                   	pop    ebp
  481e39:	5b                   	pop    ebx
  481e3a:	83 c4 10             	add    esp,0x10
  481e3d:	c3                   	ret
  481e3e:	8b 06                	mov    eax,DWORD PTR [esi]
  481e40:	89 6c 24 0c          	mov    DWORD PTR [esp+0xc],ebp
  481e44:	3b c5                	cmp    eax,ebp
  481e46:	0f 86 72 01 00 00    	jbe    0x481fbe
  481e4c:	57                   	push   edi
  481e4d:	33 ff                	xor    edi,edi
  481e4f:	eb 02                	jmp    0x481e53
  481e51:	33 ed                	xor    ebp,ebp
  481e53:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  481e56:	8b c7                	mov    eax,edi
  481e58:	03 c1                	add    eax,ecx
  481e5a:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  481e5d:	d8 00                	fadd   DWORD PTR [eax]
  481e5f:	d9 18                	fstp   DWORD PTR [eax]
  481e61:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  481e64:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  481e67:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  481e6a:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  481e6d:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  481e70:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  481e73:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  481e76:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  481e79:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  481e7c:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  481e7f:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  481e82:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  481e85:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  481e88:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  481e8b:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  481e8e:	8b 58 48             	mov    ebx,DWORD PTR [eax+0x48]
  481e91:	43                   	inc    ebx
  481e92:	89 58 48             	mov    DWORD PTR [eax+0x48],ebx
  481e95:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  481e98:	03 c7                	add    eax,edi
  481e9a:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  481e9d:	8b 50 4c             	mov    edx,DWORD PTR [eax+0x4c]
  481ea0:	3b ca                	cmp    ecx,edx
  481ea2:	7e 14                	jle    0x481eb8
  481ea4:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  481eaa:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  481ead:	51                   	push   ecx
  481eae:	50                   	push   eax
  481eaf:	89 56 50             	mov    DWORD PTR [esi+0x50],edx
  481eb2:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  481eb5:	83 c4 08             	add    esp,0x8
  481eb8:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  481ebb:	db 44 17 48          	fild   DWORD PTR [edi+edx*1+0x48]
  481ebf:	8d 0c 17             	lea    ecx,[edi+edx*1]
  481ec2:	8b c1                	mov    eax,ecx
  481ec4:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  481ec8:	db 41 4c             	fild   DWORD PTR [ecx+0x4c]
  481ecb:	8b 10                	mov    edx,DWORD PTR [eax]
  481ecd:	d8 7c 24 24          	fdivr  DWORD PTR [esp+0x24]
  481ed1:	8b 58 04             	mov    ebx,DWORD PTR [eax+0x4]
  481ed4:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  481ed7:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  481edb:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  481ee1:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  481ee7:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  481eed:	dc 0d e8 78 4c 00    	fmul   QWORD PTR ds:0x4c78e8
  481ef3:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  481ef9:	de c9                	fmulp  st(1),st
  481efb:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  481f01:	df e0                	fnstsw ax
  481f03:	f6 c4 01             	test   ah,0x1
  481f06:	74 08                	je     0x481f10
  481f08:	dd d8                	fstp   st(0)
  481f0a:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  481f10:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  481f14:	d8 49 3c             	fmul   DWORD PTR [ecx+0x3c]
  481f17:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  481f1a:	d8 0d f4 74 4c 00    	fmul   DWORD PTR ds:0x4c74f4
  481f20:	d8 05 34 71 4c 00    	fadd   DWORD PTR ds:0x4c7134
  481f26:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  481f29:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  481f2c:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  481f2f:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  481f33:	89 28                	mov    DWORD PTR [eax],ebp
  481f35:	89 68 04             	mov    DWORD PTR [eax+0x4],ebp
  481f38:	89 68 08             	mov    DWORD PTR [eax+0x8],ebp
  481f3b:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  481f3e:	03 c7                	add    eax,edi
  481f40:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  481f43:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  481f46:	83 e1 7f             	and    ecx,0x7f
  481f49:	8d 68 0c             	lea    ebp,[eax+0xc]
  481f4c:	c1 e1 09             	shl    ecx,0x9
  481f4f:	89 55 00             	mov    DWORD PTR [ebp+0x0],edx
  481f52:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  481f56:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  481f5a:	89 5d 04             	mov    DWORD PTR [ebp+0x4],ebx
  481f5d:	89 55 08             	mov    DWORD PTR [ebp+0x8],edx
  481f60:	33 d2                	xor    edx,edx
  481f62:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  481f68:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  481f6c:	0f 94 c1             	sete   cl
  481f6f:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  481f73:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  481f76:	80 e1 01             	and    cl,0x1
  481f79:	80 e2 ef             	and    dl,0xef
  481f7c:	c0 e1 04             	shl    cl,0x4
  481f7f:	0a ca                	or     cl,dl
  481f81:	80 c9 0c             	or     cl,0xc
  481f84:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  481f87:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  481f8a:	8b 6c 07 44          	mov    ebp,DWORD PTR [edi+eax*1+0x44]
  481f8e:	8d 1c 07             	lea    ebx,[edi+eax*1]
  481f91:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  481f97:	e8 a4 10 03 00       	call   0x4b3040
  481f9c:	8b 4b 54             	mov    ecx,DWORD PTR [ebx+0x54]
  481f9f:	83 c7 60             	add    edi,0x60
  481fa2:	c1 e0 18             	shl    eax,0x18
  481fa5:	0b e8                	or     ebp,eax
  481fa7:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  481fab:	89 69 34             	mov    DWORD PTR [ecx+0x34],ebp
  481fae:	8b 0e                	mov    ecx,DWORD PTR [esi]
  481fb0:	40                   	inc    eax
  481fb1:	3b c1                	cmp    eax,ecx
  481fb3:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  481fb7:	0f 82 94 fe ff ff    	jb     0x481e51
  481fbd:	5f                   	pop    edi
  481fbe:	5e                   	pop    esi
  481fbf:	5d                   	pop    ebp
  481fc0:	5b                   	pop    ebx
  481fc1:	83 c4 10             	add    esp,0x10
  481fc4:	c3                   	ret
  481fc5:	90                   	nop
  481fc6:	90                   	nop
  481fc7:	90                   	nop
  481fc8:	90                   	nop
  481fc9:	90                   	nop
  481fca:	90                   	nop
  481fcb:	90                   	nop
  481fcc:	90                   	nop
  481fcd:	90                   	nop
  481fce:	90                   	nop
  481fcf:	90                   	nop
  481fd0:	cc                   	int3
  481fd1:	cc                   	int3
  481fd2:	cc                   	int3
  481fd3:	cc                   	int3
  481fd4:	cc                   	int3
  481fd5:	cc                   	int3
  481fd6:	cc                   	int3
  481fd7:	cc                   	int3
  481fd8:	cc                   	int3
  481fd9:	cc                   	int3
  481fda:	cc                   	int3
  481fdb:	cc                   	int3
  481fdc:	cc                   	int3
  481fdd:	cc                   	int3
  481fde:	cc                   	int3
  481fdf:	cc                   	int3
  481fe0:	cc                   	int3
  481fe1:	cc                   	int3
  481fe2:	cc                   	int3
  481fe3:	cc                   	int3
  481fe4:	cc                   	int3
  481fe5:	cc                   	int3
  481fe6:	cc                   	int3
  481fe7:	cc                   	int3
  481fe8:	cc                   	int3
  481fe9:	cc                   	int3
  481fea:	cc                   	int3
  481feb:	cc                   	int3
  481fec:	cc                   	int3
  481fed:	cc                   	int3
  481fee:	cc                   	int3
  481fef:	cc                   	int3
  481ff0:	cc                   	int3
  481ff1:	cc                   	int3
  481ff2:	cc                   	int3
  481ff3:	cc                   	int3
  481ff4:	cc                   	int3
  481ff5:	cc                   	int3
  481ff6:	cc                   	int3
  481ff7:	cc                   	int3
  481ff8:	cc                   	int3
  481ff9:	cc                   	int3
  481ffa:	cc                   	int3
  481ffb:	cc                   	int3
  481ffc:	cc                   	int3
  481ffd:	cc                   	int3
  481ffe:	cc                   	int3
  481fff:	cc                   	int3
  482000:	cc                   	int3
  482001:	cc                   	int3
  482002:	cc                   	int3
  482003:	cc                   	int3
  482004:	cc                   	int3
  482005:	cc                   	int3
  482006:	cc                   	int3
  482007:	cc                   	int3
  482008:	cc                   	int3
  482009:	cc                   	int3
  48200a:	cc                   	int3
  48200b:	cc                   	int3
  48200c:	cc                   	int3
  48200d:	cc                   	int3
  48200e:	cc                   	int3
  48200f:	cc                   	int3
  482010:	cc                   	int3
  482011:	cc                   	int3
  482012:	cc                   	int3
  482013:	cc                   	int3
  482014:	cc                   	int3
  482015:	cc                   	int3
  482016:	cc                   	int3
  482017:	cc                   	int3
  482018:	cc                   	int3
  482019:	cc                   	int3
  48201a:	cc                   	int3
  48201b:	cc                   	int3
  48201c:	cc                   	int3
  48201d:	cc                   	int3
  48201e:	cc                   	int3
  48201f:	cc                   	int3
  482020:	cc                   	int3
  482021:	cc                   	int3
  482022:	cc                   	int3
  482023:	cc                   	int3
  482024:	cc                   	int3
  482025:	cc                   	int3
  482026:	cc                   	int3
  482027:	cc                   	int3
  482028:	cc                   	int3
  482029:	cc                   	int3
  48202a:	cc                   	int3
  48202b:	cc                   	int3
  48202c:	cc                   	int3
  48202d:	cc                   	int3
  48202e:	cc                   	int3
  48202f:	cc                   	int3
  482030:	cc                   	int3
  482031:	cc                   	int3
  482032:	cc                   	int3
  482033:	cc                   	int3
  482034:	cc                   	int3
  482035:	cc                   	int3
  482036:	cc                   	int3
  482037:	cc                   	int3
  482038:	cc                   	int3
  482039:	cc                   	int3
  48203a:	cc                   	int3
  48203b:	cc                   	int3
  48203c:	cc                   	int3
  48203d:	cc                   	int3
  48203e:	cc                   	int3
  48203f:	cc                   	int3
  482040:	cc                   	int3
  482041:	cc                   	int3
  482042:	cc                   	int3
  482043:	cc                   	int3
  482044:	cc                   	int3
  482045:	cc                   	int3
  482046:	cc                   	int3
  482047:	cc                   	int3
  482048:	cc                   	int3
  482049:	cc                   	int3
  48204a:	cc                   	int3
  48204b:	cc                   	int3
  48204c:	cc                   	int3
  48204d:	cc                   	int3
  48204e:	cc                   	int3
  48204f:	cc                   	int3
  482050:	cc                   	int3
  482051:	cc                   	int3
  482052:	cc                   	int3
  482053:	cc                   	int3
  482054:	cc                   	int3
  482055:	cc                   	int3
  482056:	cc                   	int3
  482057:	cc                   	int3
  482058:	cc                   	int3
  482059:	cc                   	int3
  48205a:	cc                   	int3
  48205b:	cc                   	int3
  48205c:	cc                   	int3
  48205d:	cc                   	int3
  48205e:	cc                   	int3
  48205f:	cc                   	int3
