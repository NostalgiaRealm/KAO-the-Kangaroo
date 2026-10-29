
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

10006be0 <.text+0x5be0>:
10006be0:	81 ec 90 04 00 00    	sub    esp,0x490
10006be6:	53                   	push   ebx
10006be7:	55                   	push   ebp
10006be8:	56                   	push   esi
10006be9:	57                   	push   edi
10006bea:	6a 14                	push   0x14
10006bec:	68 00 10 00 00       	push   0x1000
10006bf1:	8d 44 24 2c          	lea    eax,[esp+0x2c]
10006bf5:	33 ed                	xor    ebp,ebp
10006bf7:	68 07 10 10 00       	push   0x101007
10006bfc:	50                   	push   eax
10006bfd:	89 6c 24 20          	mov    DWORD PTR [esp+0x20],ebp
10006c01:	89 6c 24 28          	mov    DWORD PTR [esp+0x28],ebp
10006c05:	e8 32 a4 ff ff       	call   0x1000103c
10006c0a:	8b 9c 24 bc 04 00 00 	mov    ebx,DWORD PTR [esp+0x4bc]
10006c11:	a1 34 ed 0b 10       	mov    eax,ds:0x100bed34
10006c16:	b9 08 00 00 00       	mov    ecx,0x8
10006c1b:	8d 7c 24 7c          	lea    edi,[esp+0x7c]
10006c1f:	8b 73 10             	mov    esi,DWORD PTR [ebx+0x10]
10006c22:	8b 53 1c             	mov    edx,DWORD PTR [ebx+0x1c]
10006c25:	c1 e6 05             	shl    esi,0x5
10006c28:	81 c6 34 5d 02 10    	add    esi,0x10025d34
10006c2e:	83 c4 10             	add    esp,0x10
10006c31:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
10006c33:	8b 4b 18             	mov    ecx,DWORD PTR [ebx+0x18]
10006c36:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
10006c3a:	55                   	push   ebp
10006c3b:	8d 54 24 28          	lea    edx,[esp+0x28]
10006c3f:	89 ac 24 a0 00 00 00 	mov    DWORD PTR [esp+0xa0],ebp
10006c46:	89 4c 24 34          	mov    DWORD PTR [esp+0x34],ecx
10006c4a:	8b 08                	mov    ecx,DWORD PTR [eax]
10006c4c:	53                   	push   ebx
10006c4d:	52                   	push   edx
10006c4e:	50                   	push   eax
10006c4f:	ff 51 18             	call   DWORD PTR [ecx+0x18]
10006c52:	3b c5                	cmp    eax,ebp
10006c54:	74 1a                	je     0x10006c70
10006c56:	8b 0d 30 e1 0d 10    	mov    ecx,DWORD PTR ds:0x100de130
10006c5c:	50                   	push   eax
10006c5d:	8d 71 0c             	lea    esi,[ecx+0xc]
10006c60:	e8 90 a4 ff ff       	call   0x100010f5
10006c65:	50                   	push   eax
10006c66:	68 80 e8 01 10       	push   0x1001e880
10006c6b:	ff 16                	call   DWORD PTR [esi]
10006c6d:	83 c4 0c             	add    esp,0xc
10006c70:	8b 53 10             	mov    edx,DWORD PTR [ebx+0x10]
10006c73:	c1 e2 05             	shl    edx,0x5
10006c76:	83 ba 40 5d 02 10 08 	cmp    DWORD PTR [edx+0x10025d40],0x8
10006c7d:	0f 85 95 00 00 00    	jne    0x10006d18
10006c83:	b9 00 01 00 00       	mov    ecx,0x100
10006c88:	33 c0                	xor    eax,eax
10006c8a:	8d bc 24 a0 00 00 00 	lea    edi,[esp+0xa0]
10006c91:	8d ac 24 a1 00 00 00 	lea    ebp,[esp+0xa1]
10006c98:	f3 ab                	rep stos DWORD PTR es:[edi],eax
10006c9a:	8b 8c 24 a8 04 00 00 	mov    ecx,DWORD PTR [esp+0x4a8]
10006ca1:	8d bc 24 a0 00 00 00 	lea    edi,[esp+0xa0]
10006ca8:	2b f9                	sub    edi,ecx
10006caa:	2b e9                	sub    ebp,ecx
10006cac:	8d 41 01             	lea    eax,[ecx+0x1]
10006caf:	8d b4 24 a0 00 00 00 	lea    esi,[esp+0xa0]
10006cb6:	b9 00 01 00 00       	mov    ecx,0x100
10006cbb:	8a 50 01             	mov    dl,BYTE PTR [eax+0x1]
10006cbe:	83 c0 04             	add    eax,0x4
10006cc1:	88 16                	mov    BYTE PTR [esi],dl
10006cc3:	8a 50 fc             	mov    dl,BYTE PTR [eax-0x4]
10006cc6:	88 54 07 fc          	mov    BYTE PTR [edi+eax*1-0x4],dl
10006cca:	8a 50 fb             	mov    dl,BYTE PTR [eax-0x5]
10006ccd:	88 54 28 fc          	mov    BYTE PTR [eax+ebp*1-0x4],dl
10006cd1:	83 c6 04             	add    esi,0x4
10006cd4:	49                   	dec    ecx
10006cd5:	75 e4                	jne    0x10006cbb
10006cd7:	a1 34 ed 0b 10       	mov    eax,ds:0x100bed34
10006cdc:	8d 54 24 10          	lea    edx,[esp+0x10]
10006ce0:	6a 00                	push   0x0
10006ce2:	52                   	push   edx
10006ce3:	8b 08                	mov    ecx,DWORD PTR [eax]
10006ce5:	8d 94 24 a8 00 00 00 	lea    edx,[esp+0xa8]
10006cec:	52                   	push   edx
10006ced:	6a 4c                	push   0x4c
10006cef:	50                   	push   eax
10006cf0:	ff 51 14             	call   DWORD PTR [ecx+0x14]
10006cf3:	8b 03                	mov    eax,DWORD PTR [ebx]
10006cf5:	8b 54 24 10          	mov    edx,DWORD PTR [esp+0x10]
10006cf9:	52                   	push   edx
10006cfa:	50                   	push   eax
10006cfb:	8b 08                	mov    ecx,DWORD PTR [eax]
10006cfd:	ff 51 7c             	call   DWORD PTR [ecx+0x7c]
10006d00:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
10006d04:	85 c0                	test   eax,eax
10006d06:	74 0e                	je     0x10006d16
10006d08:	8b 08                	mov    ecx,DWORD PTR [eax]
10006d0a:	50                   	push   eax
10006d0b:	ff 51 08             	call   DWORD PTR [ecx+0x8]
10006d0e:	c7 44 24 10 00 00 00 	mov    DWORD PTR [esp+0x10],0x0
10006d15:	00 
10006d16:	33 ed                	xor    ebp,ebp
10006d18:	8b 03                	mov    eax,DWORD PTR [ebx]
10006d1a:	8d 4b 04             	lea    ecx,[ebx+0x4]
10006d1d:	51                   	push   ecx
10006d1e:	68 a0 84 01 10       	push   0x100184a0
10006d23:	8b 10                	mov    edx,DWORD PTR [eax]
10006d25:	50                   	push   eax
10006d26:	ff 12                	call   DWORD PTR [edx]
10006d28:	3b c5                	cmp    eax,ebp
10006d2a:	74 11                	je     0x10006d3d
10006d2c:	8b 15 30 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de130
10006d32:	68 5c e8 01 10       	push   0x1001e85c
10006d37:	ff 52 0c             	call   DWORD PTR [edx+0xc]
10006d3a:	83 c4 04             	add    esp,0x4
10006d3d:	a1 bc 5c 02 10       	mov    eax,ds:0x10025cbc
10006d42:	8d 0c 40             	lea    ecx,[eax+eax*2]
10006d45:	c1 e1 06             	shl    ecx,0x6
10006d48:	2b c8                	sub    ecx,eax
10006d4a:	c1 e1 04             	shl    ecx,0x4
10006d4d:	03 c8                	add    ecx,eax
10006d4f:	39 2c 8d d4 8d 02 10 	cmp    DWORD PTR [ecx*4+0x10028dd4],ebp
10006d56:	74 42                	je     0x10006d9a
10006d58:	8b 53 10             	mov    edx,DWORD PTR [ebx+0x10]
10006d5b:	89 6c 24 1c          	mov    DWORD PTR [esp+0x1c],ebp
10006d5f:	c1 e2 05             	shl    edx,0x5
10006d62:	89 6c 24 20          	mov    DWORD PTR [esp+0x20],ebp
10006d66:	83 ba 40 5d 02 10 08 	cmp    DWORD PTR [edx+0x10025d40],0x8
10006d6d:	74 08                	je     0x10006d77
10006d6f:	c7 44 24 20 ff ff ff 	mov    DWORD PTR [esp+0x20],0xffffff
10006d76:	00 
10006d77:	8b 03                	mov    eax,DWORD PTR [ebx]
10006d79:	8d 54 24 1c          	lea    edx,[esp+0x1c]
10006d7d:	52                   	push   edx
10006d7e:	6a 08                	push   0x8
10006d80:	8b 08                	mov    ecx,DWORD PTR [eax]
10006d82:	50                   	push   eax
10006d83:	ff 51 74             	call   DWORD PTR [ecx+0x74]
10006d86:	3b c5                	cmp    eax,ebp
10006d88:	74 10                	je     0x10006d9a
10006d8a:	a1 30 e1 0d 10       	mov    eax,ds:0x100de130
10006d8f:	68 40 e8 01 10       	push   0x1001e840
10006d94:	ff 50 0c             	call   DWORD PTR [eax+0xc]
10006d97:	83 c4 04             	add    esp,0x4
10006d9a:	55                   	push   ebp
10006d9b:	55                   	push   ebp
10006d9c:	8d 4c 24 2c          	lea    ecx,[esp+0x2c]
10006da0:	55                   	push   ebp
10006da1:	51                   	push   ecx
10006da2:	e8 95 a2 ff ff       	call   0x1000103c
10006da7:	8b 03                	mov    eax,DWORD PTR [ebx]
10006da9:	83 c4 10             	add    esp,0x10
10006dac:	8d 4c 24 24          	lea    ecx,[esp+0x24]
10006db0:	8b 10                	mov    edx,DWORD PTR [eax]
10006db2:	55                   	push   ebp
10006db3:	6a 01                	push   0x1
10006db5:	51                   	push   ecx
10006db6:	55                   	push   ebp
10006db7:	50                   	push   eax
10006db8:	ff 52 64             	call   DWORD PTR [edx+0x64]
10006dbb:	3b c5                	cmp    eax,ebp
10006dbd:	0f 84 bc 00 00 00    	je     0x10006e7f
10006dc3:	55                   	push   ebp
10006dc4:	68 00 18 00 00       	push   0x1800
10006dc9:	8d 54 24 2c          	lea    edx,[esp+0x2c]
10006dcd:	68 07 10 00 00       	push   0x1007
10006dd2:	52                   	push   edx
10006dd3:	c7 44 24 28 01 00 00 	mov    DWORD PTR [esp+0x28],0x1
10006dda:	00 
10006ddb:	e8 5c a2 ff ff       	call   0x1000103c
10006de0:	8b 73 10             	mov    esi,DWORD PTR [ebx+0x10]
10006de3:	8b 43 18             	mov    eax,DWORD PTR [ebx+0x18]
10006de6:	c1 e6 05             	shl    esi,0x5
10006de9:	81 c6 34 5d 02 10    	add    esi,0x10025d34
10006def:	b9 08 00 00 00       	mov    ecx,0x8
10006df4:	8d 7c 24 7c          	lea    edi,[esp+0x7c]
10006df8:	83 c4 10             	add    esp,0x10
10006dfb:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
10006dfd:	8b 4b 1c             	mov    ecx,DWORD PTR [ebx+0x1c]
10006e00:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
10006e04:	a1 34 ed 0b 10       	mov    eax,ds:0x100bed34
10006e09:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
10006e0d:	8d 4c 24 14          	lea    ecx,[esp+0x14]
10006e11:	55                   	push   ebp
10006e12:	8b 10                	mov    edx,DWORD PTR [eax]
10006e14:	51                   	push   ecx
10006e15:	8d 4c 24 2c          	lea    ecx,[esp+0x2c]
10006e19:	51                   	push   ecx
10006e1a:	50                   	push   eax
10006e1b:	ff 52 18             	call   DWORD PTR [edx+0x18]
10006e1e:	3b c5                	cmp    eax,ebp
10006e20:	74 1a                	je     0x10006e3c
10006e22:	8b 15 30 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de130
10006e28:	50                   	push   eax
10006e29:	8d 72 0c             	lea    esi,[edx+0xc]
10006e2c:	e8 c4 a2 ff ff       	call   0x100010f5
10006e31:	50                   	push   eax
10006e32:	68 20 e8 01 10       	push   0x1001e820
10006e37:	ff 16                	call   DWORD PTR [esi]
10006e39:	83 c4 0c             	add    esp,0xc
10006e3c:	55                   	push   ebp
10006e3d:	55                   	push   ebp
10006e3e:	8d 44 24 2c          	lea    eax,[esp+0x2c]
10006e42:	55                   	push   ebp
10006e43:	50                   	push   eax
10006e44:	e8 f3 a1 ff ff       	call   0x1000103c
10006e49:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
10006e4d:	83 c4 10             	add    esp,0x10
10006e50:	8d 54 24 24          	lea    edx,[esp+0x24]
10006e54:	8b 08                	mov    ecx,DWORD PTR [eax]
10006e56:	55                   	push   ebp
10006e57:	6a 01                	push   0x1
10006e59:	52                   	push   edx
10006e5a:	55                   	push   ebp
10006e5b:	50                   	push   eax
10006e5c:	ff 51 64             	call   DWORD PTR [ecx+0x64]
10006e5f:	8b f0                	mov    esi,eax
10006e61:	3b f5                	cmp    esi,ebp
10006e63:	74 1a                	je     0x10006e7f
10006e65:	a1 30 e1 0d 10       	mov    eax,ds:0x100de130
10006e6a:	56                   	push   esi
10006e6b:	8d 78 0c             	lea    edi,[eax+0xc]
10006e6e:	e8 82 a2 ff ff       	call   0x100010f5
10006e73:	50                   	push   eax
10006e74:	56                   	push   esi
10006e75:	68 f4 e7 01 10       	push   0x1001e7f4
10006e7a:	ff 17                	call   DWORD PTR [edi]
10006e7c:	83 c4 10             	add    esp,0x10
10006e7f:	39 6b 20             	cmp    DWORD PTR [ebx+0x20],ebp
10006e82:	74 53                	je     0x10006ed7
10006e84:	8b 4b 10             	mov    ecx,DWORD PTR [ebx+0x10]
10006e87:	c1 e1 05             	shl    ecx,0x5
10006e8a:	39 a9 40 5d 02 10    	cmp    DWORD PTR [ecx+0x10025d40],ebp
10006e90:	74 45                	je     0x10006ed7
10006e92:	8b b4 24 a8 04 00 00 	mov    esi,DWORD PTR [esp+0x4a8]
10006e99:	3b f5                	cmp    esi,ebp
10006e9b:	74 3a                	je     0x10006ed7
10006e9d:	8d 7b 28             	lea    edi,[ebx+0x28]
10006ea0:	83 c6 02             	add    esi,0x2
10006ea3:	bd 00 01 00 00       	mov    ebp,0x100
10006ea8:	8b 53 10             	mov    edx,DWORD PTR [ebx+0x10]
10006eab:	6a 01                	push   0x1
10006ead:	66 0f b6 46 fe       	movzx  ax,BYTE PTR [esi-0x2]
10006eb2:	66 0f b6 4e ff       	movzx  cx,BYTE PTR [esi-0x1]
10006eb7:	52                   	push   edx
10006eb8:	6a 00                	push   0x0
10006eba:	66 0f b6 16          	movzx  dx,BYTE PTR [esi]
10006ebe:	50                   	push   eax
10006ebf:	51                   	push   ecx
10006ec0:	52                   	push   edx
10006ec1:	e8 d4 a2 ff ff       	call   0x1000119a
10006ec6:	66 89 07             	mov    WORD PTR [edi],ax
10006ec9:	83 c4 18             	add    esp,0x18
10006ecc:	83 c7 02             	add    edi,0x2
10006ecf:	83 c6 04             	add    esi,0x4
10006ed2:	4d                   	dec    ebp
10006ed3:	75 d3                	jne    0x10006ea8
10006ed5:	33 ed                	xor    ebp,ebp
10006ed7:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
10006edb:	8b 8c 24 a8 04 00 00 	mov    ecx,DWORD PTR [esp+0x4a8]
10006ee2:	8b 94 24 a4 04 00 00 	mov    edx,DWORD PTR [esp+0x4a4]
10006ee9:	50                   	push   eax
10006eea:	8b 44 24 4c          	mov    eax,DWORD PTR [esp+0x4c]
10006eee:	53                   	push   ebx
10006eef:	51                   	push   ecx
10006ef0:	52                   	push   edx
10006ef1:	50                   	push   eax
10006ef2:	e8 b8 a1 ff ff       	call   0x100010af
10006ef7:	8b 7c 24 2c          	mov    edi,DWORD PTR [esp+0x2c]
10006efb:	83 c4 14             	add    esp,0x14
10006efe:	3b fd                	cmp    edi,ebp
10006f00:	75 0e                	jne    0x10006f10
10006f02:	8b 03                	mov    eax,DWORD PTR [ebx]
10006f04:	55                   	push   ebp
10006f05:	50                   	push   eax
10006f06:	8b 08                	mov    ecx,DWORD PTR [eax]
10006f08:	ff 91 80 00 00 00    	call   DWORD PTR [ecx+0x80]
10006f0e:	eb 4f                	jmp    0x10006f5f
10006f10:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
10006f14:	55                   	push   ebp
10006f15:	50                   	push   eax
10006f16:	8b 10                	mov    edx,DWORD PTR [eax]
10006f18:	ff 92 80 00 00 00    	call   DWORD PTR [edx+0x80]
10006f1e:	8b 03                	mov    eax,DWORD PTR [ebx]
10006f20:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
10006f24:	55                   	push   ebp
10006f25:	68 00 00 00 01       	push   0x1000000
10006f2a:	8b 08                	mov    ecx,DWORD PTR [eax]
10006f2c:	55                   	push   ebp
10006f2d:	52                   	push   edx
10006f2e:	55                   	push   ebp
10006f2f:	50                   	push   eax
10006f30:	ff 51 14             	call   DWORD PTR [ecx+0x14]
10006f33:	3b c5                	cmp    eax,ebp
10006f35:	74 1a                	je     0x10006f51
10006f37:	8b 0d 30 e1 0d 10    	mov    ecx,DWORD PTR ds:0x100de130
10006f3d:	50                   	push   eax
10006f3e:	8d 71 0c             	lea    esi,[ecx+0xc]
10006f41:	e8 af a1 ff ff       	call   0x100010f5
10006f46:	50                   	push   eax
10006f47:	68 e4 e7 01 10       	push   0x1001e7e4
10006f4c:	ff 16                	call   DWORD PTR [esi]
10006f4e:	83 c4 0c             	add    esp,0xc
10006f51:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
10006f55:	3b c5                	cmp    eax,ebp
10006f57:	74 06                	je     0x10006f5f
10006f59:	8b 10                	mov    edx,DWORD PTR [eax]
10006f5b:	50                   	push   eax
10006f5c:	ff 52 08             	call   DWORD PTR [edx+0x8]
10006f5f:	33 c0                	xor    eax,eax
10006f61:	3b fd                	cmp    edi,ebp
10006f63:	0f 94 c0             	sete   al
10006f66:	5f                   	pop    edi
10006f67:	5e                   	pop    esi
10006f68:	89 43 24             	mov    DWORD PTR [ebx+0x24],eax
10006f6b:	5d                   	pop    ebp
10006f6c:	5b                   	pop    ebx
10006f6d:	81 c4 90 04 00 00    	add    esp,0x490
10006f73:	c3                   	ret
10006f74:	90                   	nop
10006f75:	90                   	nop
10006f76:	90                   	nop
10006f77:	90                   	nop
10006f78:	90                   	nop
10006f79:	90                   	nop
10006f7a:	90                   	nop
10006f7b:	90                   	nop
10006f7c:	90                   	nop
10006f7d:	90                   	nop
10006f7e:	90                   	nop
10006f7f:	90                   	nop
10006f80:	cc                   	int3
10006f81:	cc                   	int3
10006f82:	cc                   	int3
10006f83:	cc                   	int3
10006f84:	cc                   	int3
10006f85:	cc                   	int3
10006f86:	cc                   	int3
10006f87:	cc                   	int3
10006f88:	cc                   	int3
10006f89:	cc                   	int3
10006f8a:	cc                   	int3
10006f8b:	cc                   	int3
10006f8c:	cc                   	int3
10006f8d:	cc                   	int3
10006f8e:	cc                   	int3
10006f8f:	cc                   	int3
10006f90:	cc                   	int3
10006f91:	cc                   	int3
10006f92:	cc                   	int3
10006f93:	cc                   	int3
10006f94:	cc                   	int3
10006f95:	cc                   	int3
10006f96:	cc                   	int3
10006f97:	cc                   	int3
10006f98:	cc                   	int3
10006f99:	cc                   	int3
10006f9a:	cc                   	int3
10006f9b:	cc                   	int3
10006f9c:	cc                   	int3
10006f9d:	cc                   	int3
10006f9e:	cc                   	int3
10006f9f:	cc                   	int3
10006fa0:	cc                   	int3
10006fa1:	cc                   	int3
10006fa2:	cc                   	int3
10006fa3:	cc                   	int3
10006fa4:	cc                   	int3
10006fa5:	cc                   	int3
10006fa6:	cc                   	int3
10006fa7:	cc                   	int3
10006fa8:	cc                   	int3
10006fa9:	cc                   	int3
10006faa:	cc                   	int3
10006fab:	cc                   	int3
10006fac:	cc                   	int3
10006fad:	cc                   	int3
10006fae:	cc                   	int3
10006faf:	cc                   	int3
10006fb0:	cc                   	int3
10006fb1:	cc                   	int3
10006fb2:	cc                   	int3
10006fb3:	cc                   	int3
10006fb4:	cc                   	int3
10006fb5:	cc                   	int3
10006fb6:	cc                   	int3
10006fb7:	cc                   	int3
10006fb8:	cc                   	int3
10006fb9:	cc                   	int3
10006fba:	cc                   	int3
10006fbb:	cc                   	int3
10006fbc:	cc                   	int3
10006fbd:	cc                   	int3
10006fbe:	cc                   	int3
10006fbf:	cc                   	int3
10006fc0:	cc                   	int3
10006fc1:	cc                   	int3
10006fc2:	cc                   	int3
10006fc3:	cc                   	int3
10006fc4:	cc                   	int3
10006fc5:	cc                   	int3
10006fc6:	cc                   	int3
10006fc7:	cc                   	int3
10006fc8:	cc                   	int3
10006fc9:	cc                   	int3
10006fca:	cc                   	int3
10006fcb:	cc                   	int3
10006fcc:	cc                   	int3
10006fcd:	cc                   	int3
10006fce:	cc                   	int3
10006fcf:	cc                   	int3
10006fd0:	cc                   	int3
10006fd1:	cc                   	int3
10006fd2:	cc                   	int3
10006fd3:	cc                   	int3
10006fd4:	cc                   	int3
10006fd5:	cc                   	int3
10006fd6:	cc                   	int3
10006fd7:	cc                   	int3
10006fd8:	cc                   	int3
10006fd9:	cc                   	int3
10006fda:	cc                   	int3
10006fdb:	cc                   	int3
10006fdc:	cc                   	int3
10006fdd:	cc                   	int3
10006fde:	cc                   	int3
10006fdf:	cc                   	int3
10006fe0:	cc                   	int3
10006fe1:	cc                   	int3
10006fe2:	cc                   	int3
10006fe3:	cc                   	int3
10006fe4:	cc                   	int3
10006fe5:	cc                   	int3
10006fe6:	cc                   	int3
10006fe7:	cc                   	int3
10006fe8:	cc                   	int3
10006fe9:	cc                   	int3
10006fea:	cc                   	int3
10006feb:	cc                   	int3
10006fec:	cc                   	int3
10006fed:	cc                   	int3
10006fee:	cc                   	int3
10006fef:	cc                   	int3
10006ff0:	cc                   	int3
10006ff1:	cc                   	int3
10006ff2:	cc                   	int3
10006ff3:	cc                   	int3
10006ff4:	cc                   	int3
10006ff5:	cc                   	int3
10006ff6:	cc                   	int3
10006ff7:	cc                   	int3
10006ff8:	cc                   	int3
10006ff9:	cc                   	int3
10006ffa:	cc                   	int3
10006ffb:	cc                   	int3
10006ffc:	cc                   	int3
10006ffd:	cc                   	int3
10006ffe:	cc                   	int3
10006fff:	cc                   	int3
10007000:	cc                   	int3
10007001:	cc                   	int3
10007002:	cc                   	int3
10007003:	cc                   	int3
10007004:	cc                   	int3
10007005:	cc                   	int3
10007006:	cc                   	int3
10007007:	cc                   	int3
10007008:	cc                   	int3
10007009:	cc                   	int3
1000700a:	cc                   	int3
1000700b:	cc                   	int3
1000700c:	cc                   	int3
1000700d:	cc                   	int3
1000700e:	cc                   	int3
1000700f:	cc                   	int3
