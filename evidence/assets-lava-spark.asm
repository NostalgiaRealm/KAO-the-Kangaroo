
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00482cd0 <.text+0x81cd0>:
  482cd0:	81 ec 04 01 00 00    	sub    esp,0x104
  482cd6:	53                   	push   ebx
  482cd7:	55                   	push   ebp
  482cd8:	8b ac 24 10 01 00 00 	mov    ebp,DWORD PTR [esp+0x110]
  482cdf:	33 db                	xor    ebx,ebx
  482ce1:	56                   	push   esi
  482ce2:	57                   	push   edi
  482ce3:	8b 8d 88 00 00 00    	mov    ecx,DWORD PTR [ebp+0x88]
  482ce9:	41                   	inc    ecx
  482cea:	89 8d 88 00 00 00    	mov    DWORD PTR [ebp+0x88],ecx
  482cf0:	8b 8d 98 00 00 00    	mov    ecx,DWORD PTR [ebp+0x98]
  482cf6:	83 f9 ff             	cmp    ecx,0xffffffff
  482cf9:	0f 84 b3 00 00 00    	je     0x482db2
  482cff:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  482d02:	50                   	push   eax
  482d03:	51                   	push   ecx
  482d04:	db 40 4c             	fild   DWORD PTR [eax+0x4c]
  482d07:	dc 3d 68 7a 4c 00    	fdivr  QWORD PTR ds:0x4c7a68
  482d0d:	da 48 48             	fimul  DWORD PTR [eax+0x48]
  482d10:	d9 fe                	fsin
  482d12:	d8 48 3c             	fmul   DWORD PTR [eax+0x3c]
  482d15:	dc 0d 18 7b 4c 00    	fmul   QWORD PTR ds:0x4c7b18
  482d1b:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  482d1f:	e8 0d e4 f7 ff       	call   0x401131
  482d24:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  482d27:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  482d2b:	33 d2                	xor    edx,edx
  482d2d:	83 c4 04             	add    esp,0x4
  482d30:	8b 40 44             	mov    eax,DWORD PTR [eax+0x44]
  482d33:	8b c8                	mov    ecx,eax
  482d35:	8a d4                	mov    dl,ah
  482d37:	81 e1 ff 00 00 00    	and    ecx,0xff
  482d3d:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  482d41:	d1 e1                	shl    ecx,1
  482d43:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  482d47:	33 c0                	xor    eax,eax
  482d49:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  482d4d:	8a 44 24 1e          	mov    al,BYTE PTR [esp+0x1e]
  482d51:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  482d55:	d1 e2                	shl    edx,1
  482d57:	d9 1c 24             	fstp   DWORD PTR [esp]
  482d5a:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  482d5e:	51                   	push   ecx
  482d5f:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  482d63:	d1 e0                	shl    eax,1
  482d65:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  482d69:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  482d6d:	d9 1c 24             	fstp   DWORD PTR [esp]
  482d70:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  482d74:	51                   	push   ecx
  482d75:	8b 8d 98 00 00 00    	mov    ecx,DWORD PTR [ebp+0x98]
  482d7b:	d9 1c 24             	fstp   DWORD PTR [esp]
  482d7e:	51                   	push   ecx
  482d7f:	e8 3c e6 f7 ff       	call   0x4013c0
  482d84:	8b 55 5c             	mov    edx,DWORD PTR [ebp+0x5c]
  482d87:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
  482d8b:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  482d8f:	8b 85 98 00 00 00    	mov    eax,DWORD PTR [ebp+0x98]
  482d95:	df 6c 24 20          	fild   QWORD PTR [esp+0x20]
  482d99:	83 c4 0c             	add    esp,0xc
  482d9c:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  482da0:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  482da6:	d9 1c 24             	fstp   DWORD PTR [esp]
  482da9:	50                   	push   eax
  482daa:	e8 72 ee f7 ff       	call   0x401c21
  482daf:	83 c4 08             	add    esp,0x8
  482db2:	8b 85 a0 00 00 00    	mov    eax,DWORD PTR [ebp+0xa0]
  482db8:	8d 0c c5 00 00 00 00 	lea    ecx,[eax*8+0x0]
  482dbf:	2b c8                	sub    ecx,eax
  482dc1:	c1 e1 05             	shl    ecx,0x5
  482dc4:	39 99 c0 d5 58 00    	cmp    DWORD PTR [ecx+0x58d5c0],ebx
  482dca:	74 11                	je     0x482ddd
  482dcc:	8d b1 c4 d5 58 00    	lea    esi,[ecx+0x58d5c4]
  482dd2:	b9 1a 00 00 00       	mov    ecx,0x1a
  482dd7:	8d 7c 24 44          	lea    edi,[esp+0x44]
  482ddb:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  482ddd:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  482de0:	89 9c 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],ebx
  482de7:	89 9c 24 84 00 00 00 	mov    DWORD PTR [esp+0x84],ebx
  482dee:	c7 84 24 88 00 00 00 	mov    DWORD PTR [esp+0x88],0xffffff
  482df5:	ff ff ff 00 
  482df9:	8b 11                	mov    edx,DWORD PTR [ecx]
  482dfb:	8d 74 24 44          	lea    esi,[esp+0x44]
  482dff:	89 54 24 44          	mov    DWORD PTR [esp+0x44],edx
  482e03:	8d bc 24 ac 00 00 00 	lea    edi,[esp+0xac]
  482e0a:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  482e0d:	89 54 24 48          	mov    DWORD PTR [esp+0x48],edx
  482e11:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  482e14:	89 4c 24 4c          	mov    DWORD PTR [esp+0x4c],ecx
  482e18:	b9 1a 00 00 00       	mov    ecx,0x1a
  482e1d:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  482e1f:	8d 34 c5 00 00 00 00 	lea    esi,[eax*8+0x0]
  482e26:	2b f0                	sub    esi,eax
  482e28:	c1 e6 05             	shl    esi,0x5
  482e2b:	89 74 24 18          	mov    DWORD PTR [esp+0x18],esi
  482e2f:	39 9e c0 d5 58 00    	cmp    DWORD PTR [esi+0x58d5c0],ebx
  482e35:	75 0e                	jne    0x482e45
  482e37:	50                   	push   eax
  482e38:	68 b4 df 4d 00       	push   0x4ddfb4
  482e3d:	e8 d8 ea f7 ff       	call   0x40191a
  482e42:	83 c4 08             	add    esp,0x8
  482e45:	8b 86 10 d6 58 00    	mov    eax,DWORD PTR [esi+0x58d610]
  482e4b:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  482e4f:	8d be c4 d5 58 00    	lea    edi,[esi+0x58d5c4]
  482e55:	b9 1a 00 00 00       	mov    ecx,0x1a
  482e5a:	8d b4 24 ac 00 00 00 	lea    esi,[esp+0xac]
  482e61:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  482e65:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  482e67:	89 82 10 d6 58 00    	mov    DWORD PTR [edx+0x58d610],eax
  482e6d:	8b 45 00             	mov    eax,DWORD PTR [ebp+0x0]
  482e70:	3b c3                	cmp    eax,ebx
  482e72:	0f 86 fd 02 00 00    	jbe    0x483175
  482e78:	33 f6                	xor    esi,esi
  482e7a:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  482e7d:	8b c6                	mov    eax,esi
  482e7f:	03 c2                	add    eax,edx
  482e81:	d9 00                	fld    DWORD PTR [eax]
  482e83:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  482e86:	d9 18                	fstp   DWORD PTR [eax]
  482e88:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  482e8b:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  482e8e:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  482e91:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  482e94:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  482e97:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  482e9a:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  482e9d:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  482ea0:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  482ea3:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  482ea6:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  482ea9:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  482eac:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  482eaf:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  482eb2:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  482eb5:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  482eb8:	41                   	inc    ecx
  482eb9:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  482ebc:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  482ebf:	03 c6                	add    eax,esi
  482ec1:	db 40 48             	fild   DWORD PTR [eax+0x48]
  482ec4:	da 70 4c             	fidiv  DWORD PTR [eax+0x4c]
  482ec7:	d8 0d 10 7b 4c 00    	fmul   DWORD PTR ds:0x4c7b10
  482ecd:	d9 fe                	fsin
  482ecf:	d8 48 34             	fmul   DWORD PTR [eax+0x34]
  482ed2:	d8 45 2c             	fadd   DWORD PTR [ebp+0x2c]
  482ed5:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  482ed8:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  482ede:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  482ee1:	89 4c 24 24          	mov    DWORD PTR [esp+0x24],ecx
  482ee5:	8b 3d 24 8d 57 00    	mov    edi,DWORD PTR ds:0x578d24
  482eeb:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  482eef:	d8 05 18 71 4c 00    	fadd   DWORD PTR ds:0x4c7118
  482ef5:	03 c6                	add    eax,esi
  482ef7:	89 7c 24 20          	mov    DWORD PTR [esp+0x20],edi
  482efb:	8b 15 2c 8d 57 00    	mov    edx,DWORD PTR ds:0x578d2c
  482f01:	89 54 24 28          	mov    DWORD PTR [esp+0x28],edx
  482f05:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  482f09:	d9 40 3c             	fld    DWORD PTR [eax+0x3c]
  482f0c:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  482f10:	d8 20                	fsub   DWORD PTR [eax]
  482f12:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  482f16:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  482f1a:	d8 60 04             	fsub   DWORD PTR [eax+0x4]
  482f1d:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  482f21:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  482f25:	d8 60 08             	fsub   DWORD PTR [eax+0x8]
  482f28:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  482f2c:	d8 05 6c 77 4c 00    	fadd   DWORD PTR ds:0x4c776c
  482f32:	d9 c0                	fld    st(0)
  482f34:	d8 c9                	fmul   st,st(1)
  482f36:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  482f3a:	d8 4c 24 34          	fmul   DWORD PTR [esp+0x34]
  482f3e:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  482f42:	d8 4c 24 30          	fmul   DWORD PTR [esp+0x30]
  482f46:	de c1                	faddp  st(1),st
  482f48:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  482f4c:	d8 4c 24 2c          	fmul   DWORD PTR [esp+0x2c]
  482f50:	de c1                	faddp  st(1),st
  482f52:	de d9                	fcompp
  482f54:	df e0                	fnstsw ax
  482f56:	f6 c4 41             	test   ah,0x41
  482f59:	dd d8                	fstp   st(0)
  482f5b:	74 76                	je     0x482fd3
  482f5d:	39 5d 58             	cmp    DWORD PTR [ebp+0x58],ebx
  482f60:	74 71                	je     0x482fd3
  482f62:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  482f69:	53                   	push   ebx
  482f6a:	6a 14                	push   0x14
  482f6c:	51                   	push   ecx
  482f6d:	e8 c1 e4 f7 ff       	call   0x401433
  482f72:	83 c4 0c             	add    esp,0xc
  482f75:	85 c0                	test   eax,eax
  482f77:	74 5a                	je     0x482fd3
  482f79:	8b 54 24 24          	mov    edx,DWORD PTR [esp+0x24]
  482f7d:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  482f81:	8d 4c 24 44          	lea    ecx,[esp+0x44]
  482f85:	53                   	push   ebx
  482f86:	51                   	push   ecx
  482f87:	6a 07                	push   0x7
  482f89:	89 7c 24 50          	mov    DWORD PTR [esp+0x50],edi
  482f8d:	89 54 24 54          	mov    DWORD PTR [esp+0x54],edx
  482f91:	89 44 24 58          	mov    DWORD PTR [esp+0x58],eax
  482f95:	c7 84 24 98 00 00 00 	mov    DWORD PTR [esp+0x98],0x63
  482f9c:	63 00 00 00 
  482fa0:	e8 6b 4a ff ff       	call   0x477a10
  482fa5:	83 c4 0c             	add    esp,0xc
  482fa8:	89 5d 58             	mov    DWORD PTR [ebp+0x58],ebx
  482fab:	53                   	push   ebx
  482fac:	53                   	push   ebx
  482fad:	68 00 00 80 44       	push   0x44800000
  482fb2:	68 00 00 00 44       	push   0x44000000
  482fb7:	68 24 8d 57 00       	push   0x578d24
  482fbc:	53                   	push   ebx
  482fbd:	68 04 e1 4d 00       	push   0x4de104
  482fc2:	e8 1f fa f7 ff       	call   0x4029e6
  482fc7:	83 c4 08             	add    esp,0x8
  482fca:	50                   	push   eax
  482fcb:	e8 10 e7 f7 ff       	call   0x4016e0
  482fd0:	83 c4 18             	add    esp,0x18
  482fd3:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  482fd6:	8b 4c 16 48          	mov    ecx,DWORD PTR [esi+edx*1+0x48]
  482fda:	8d 04 16             	lea    eax,[esi+edx*1]
  482fdd:	8b 54 16 4c          	mov    edx,DWORD PTR [esi+edx*1+0x4c]
  482fe1:	3b ca                	cmp    ecx,edx
  482fe3:	7c 14                	jl     0x482ff9
  482fe5:	39 5d 64             	cmp    DWORD PTR [ebp+0x64],ebx
  482fe8:	0f 85 7c 01 00 00    	jne    0x48316a
  482fee:	8d 55 1c             	lea    edx,[ebp+0x1c]
  482ff1:	52                   	push   edx
  482ff2:	50                   	push   eax
  482ff3:	ff 55 0c             	call   DWORD PTR [ebp+0xc]
  482ff6:	83 c4 08             	add    esp,0x8
  482ff9:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  482ffc:	db 44 06 48          	fild   DWORD PTR [esi+eax*1+0x48]
  483000:	8d 0c 06             	lea    ecx,[esi+eax*1]
  483003:	8b d1                	mov    edx,ecx
  483005:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  483008:	8b 3a                	mov    edi,DWORD PTR [edx]
  48300a:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
  48300d:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  483011:	8b 45 5c             	mov    eax,DWORD PTR [ebp+0x5c]
  483014:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  483017:	83 f8 01             	cmp    eax,0x1
  48301a:	89 54 24 40          	mov    DWORD PTR [esp+0x40],edx
  48301e:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  483024:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48302a:	75 1f                	jne    0x48304b
  48302c:	db 85 88 00 00 00    	fild   DWORD PTR [ebp+0x88]
  483032:	8b 45 54             	mov    eax,DWORD PTR [ebp+0x54]
  483035:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  483039:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  48303d:	da 74 24 10          	fidiv  DWORD PTR [esp+0x10]
  483041:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  483047:	d9 c9                	fxch   st(1)
  483049:	de c9                	fmulp  st(1),st
  48304b:	d8 15 0c 7b 4c 00    	fcom   DWORD PTR ds:0x4c7b0c
  483051:	df e0                	fnstsw ax
  483053:	f6 c4 41             	test   ah,0x41
  483056:	75 0c                	jne    0x483064
  483058:	dd d8                	fstp   st(0)
  48305a:	c7 44 24 1c 00 00 7f 	mov    DWORD PTR [esp+0x1c],0x437f0000
  483061:	43 
  483062:	eb 1f                	jmp    0x483083
  483064:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  48306a:	d9 54 24 1c          	fst    DWORD PTR [esp+0x1c]
  48306e:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  483074:	df e0                	fnstsw ax
  483076:	f6 c4 01             	test   ah,0x1
  483079:	74 08                	je     0x483083
  48307b:	c7 44 24 1c 00 00 00 	mov    DWORD PTR [esp+0x1c],0x0
  483082:	00 
  483083:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  483086:	dc 0d 50 73 4c 00    	fmul   QWORD PTR ds:0x4c7350
  48308c:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  48308f:	d9 51 1c             	fst    DWORD PTR [ecx+0x1c]
  483092:	d9 59 20             	fstp   DWORD PTR [ecx+0x20]
  483095:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  483098:	8b 44 0e 54          	mov    eax,DWORD PTR [esi+ecx*1+0x54]
  48309c:	89 18                	mov    DWORD PTR [eax],ebx
  48309e:	89 58 04             	mov    DWORD PTR [eax+0x4],ebx
  4830a1:	89 58 08             	mov    DWORD PTR [eax+0x8],ebx
  4830a4:	e8 1d e7 f7 ff       	call   0x4017c6
  4830a9:	dc 0d 28 79 4c 00    	fmul   QWORD PTR ds:0x4c7928
  4830af:	e8 8c ff 02 00       	call   0x4b3040
  4830b4:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  4830b7:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  4830bc:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  4830c0:	8b 4c 16 54          	mov    ecx,DWORD PTR [esi+edx*1+0x54]
  4830c4:	8d 51 0c             	lea    edx,[ecx+0xc]
  4830c7:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  4830cb:	0f 94 c0             	sete   al
  4830ce:	89 3a                	mov    DWORD PTR [edx],edi
  4830d0:	8b 7c 24 3c          	mov    edi,DWORD PTR [esp+0x3c]
  4830d4:	24 01                	and    al,0x1
  4830d6:	66 89 59 38          	mov    WORD PTR [ecx+0x38],bx
  4830da:	89 7a 04             	mov    DWORD PTR [edx+0x4],edi
  4830dd:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  4830e1:	c0 e0 04             	shl    al,0x4
  4830e4:	89 7a 08             	mov    DWORD PTR [edx+0x8],edi
  4830e7:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  4830ea:	80 e2 ef             	and    dl,0xef
  4830ed:	66 89 59 3a          	mov    WORD PTR [ecx+0x3a],bx
  4830f1:	0a c2                	or     al,dl
  4830f3:	0c 0c                	or     al,0xc
  4830f5:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  4830f8:	e8 43 ff 02 00       	call   0x4b3040
  4830fd:	8b 4d 14             	mov    ecx,DWORD PTR [ebp+0x14]
  483100:	c1 e0 18             	shl    eax,0x18
  483103:	8b 54 0e 54          	mov    edx,DWORD PTR [esi+ecx*1+0x54]
  483107:	0d ff ff ff 00       	or     eax,0xffffff
  48310c:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  48310f:	8b 45 14             	mov    eax,DWORD PTR [ebp+0x14]
  483112:	03 c6                	add    eax,esi
  483114:	8b 48 4c             	mov    ecx,DWORD PTR [eax+0x4c]
  483117:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  48311a:	83 e9 08             	sub    ecx,0x8
  48311d:	3b d1                	cmp    edx,ecx
  48311f:	75 27                	jne    0x483148
  483121:	53                   	push   ebx
  483122:	53                   	push   ebx
  483123:	68 00 80 96 44       	push   0x44968000
  483128:	8d 55 28             	lea    edx,[ebp+0x28]
  48312b:	68 00 00 00 44       	push   0x44000000
  483130:	52                   	push   edx
  483131:	53                   	push   ebx
  483132:	68 f0 e0 4d 00       	push   0x4de0f0
  483137:	e8 aa f8 f7 ff       	call   0x4029e6
  48313c:	83 c4 08             	add    esp,0x8
  48313f:	50                   	push   eax
  483140:	e8 9b e5 f7 ff       	call   0x4016e0
  483145:	83 c4 18             	add    esp,0x18
  483148:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  48314c:	8b 4d 00             	mov    ecx,DWORD PTR [ebp+0x0]
  48314f:	40                   	inc    eax
  483150:	83 c6 60             	add    esi,0x60
  483153:	3b c1                	cmp    eax,ecx
  483155:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  483159:	0f 82 1b fd ff ff    	jb     0x482e7a
  48315f:	5f                   	pop    edi
  483160:	5e                   	pop    esi
  483161:	5d                   	pop    ebp
  483162:	5b                   	pop    ebx
  483163:	81 c4 04 01 00 00    	add    esp,0x104
  483169:	c3                   	ret
  48316a:	6a 01                	push   0x1
  48316c:	55                   	push   ebp
  48316d:	e8 9d e3 f7 ff       	call   0x40150f
  483172:	83 c4 08             	add    esp,0x8
  483175:	5f                   	pop    edi
  483176:	5e                   	pop    esi
  483177:	5d                   	pop    ebp
  483178:	5b                   	pop    ebx
  483179:	81 c4 04 01 00 00    	add    esp,0x104
  48317f:	c3                   	ret
  483180:	cc                   	int3
  483181:	cc                   	int3
  483182:	cc                   	int3
  483183:	cc                   	int3
  483184:	cc                   	int3
  483185:	cc                   	int3
  483186:	cc                   	int3
  483187:	cc                   	int3
  483188:	cc                   	int3
  483189:	cc                   	int3
  48318a:	cc                   	int3
  48318b:	cc                   	int3
  48318c:	cc                   	int3
  48318d:	cc                   	int3
  48318e:	cc                   	int3
  48318f:	cc                   	int3
  483190:	cc                   	int3
  483191:	cc                   	int3
  483192:	cc                   	int3
  483193:	cc                   	int3
  483194:	cc                   	int3
  483195:	cc                   	int3
  483196:	cc                   	int3
  483197:	cc                   	int3
  483198:	cc                   	int3
  483199:	cc                   	int3
  48319a:	cc                   	int3
  48319b:	cc                   	int3
  48319c:	cc                   	int3
  48319d:	cc                   	int3
  48319e:	cc                   	int3
  48319f:	cc                   	int3
  4831a0:	cc                   	int3
  4831a1:	cc                   	int3
  4831a2:	cc                   	int3
  4831a3:	cc                   	int3
  4831a4:	cc                   	int3
  4831a5:	cc                   	int3
  4831a6:	cc                   	int3
  4831a7:	cc                   	int3
  4831a8:	cc                   	int3
  4831a9:	cc                   	int3
  4831aa:	cc                   	int3
  4831ab:	cc                   	int3
  4831ac:	cc                   	int3
  4831ad:	cc                   	int3
  4831ae:	cc                   	int3
  4831af:	cc                   	int3
  4831b0:	cc                   	int3
  4831b1:	cc                   	int3
  4831b2:	cc                   	int3
  4831b3:	cc                   	int3
  4831b4:	cc                   	int3
  4831b5:	cc                   	int3
  4831b6:	cc                   	int3
  4831b7:	cc                   	int3
  4831b8:	cc                   	int3
  4831b9:	cc                   	int3
  4831ba:	cc                   	int3
  4831bb:	cc                   	int3
  4831bc:	cc                   	int3
  4831bd:	cc                   	int3
  4831be:	cc                   	int3
  4831bf:	cc                   	int3
  4831c0:	cc                   	int3
  4831c1:	cc                   	int3
  4831c2:	cc                   	int3
  4831c3:	cc                   	int3
  4831c4:	cc                   	int3
  4831c5:	cc                   	int3
  4831c6:	cc                   	int3
  4831c7:	cc                   	int3
  4831c8:	cc                   	int3
  4831c9:	cc                   	int3
  4831ca:	cc                   	int3
  4831cb:	cc                   	int3
  4831cc:	cc                   	int3
  4831cd:	cc                   	int3
  4831ce:	cc                   	int3
  4831cf:	cc                   	int3
  4831d0:	cc                   	int3
  4831d1:	cc                   	int3
  4831d2:	cc                   	int3
  4831d3:	cc                   	int3
  4831d4:	cc                   	int3
  4831d5:	cc                   	int3
  4831d6:	cc                   	int3
  4831d7:	cc                   	int3
  4831d8:	cc                   	int3
  4831d9:	cc                   	int3
  4831da:	cc                   	int3
  4831db:	cc                   	int3
  4831dc:	cc                   	int3
  4831dd:	cc                   	int3
  4831de:	cc                   	int3
  4831df:	cc                   	int3
  4831e0:	cc                   	int3
  4831e1:	cc                   	int3
  4831e2:	cc                   	int3
  4831e3:	cc                   	int3
  4831e4:	cc                   	int3
  4831e5:	cc                   	int3
  4831e6:	cc                   	int3
  4831e7:	cc                   	int3
  4831e8:	cc                   	int3
  4831e9:	cc                   	int3
  4831ea:	cc                   	int3
  4831eb:	cc                   	int3
  4831ec:	cc                   	int3
  4831ed:	cc                   	int3
  4831ee:	cc                   	int3
  4831ef:	cc                   	int3
  4831f0:	cc                   	int3
  4831f1:	cc                   	int3
  4831f2:	cc                   	int3
  4831f3:	cc                   	int3
  4831f4:	cc                   	int3
  4831f5:	cc                   	int3
  4831f6:	cc                   	int3
  4831f7:	cc                   	int3
  4831f8:	cc                   	int3
  4831f9:	cc                   	int3
  4831fa:	cc                   	int3
  4831fb:	cc                   	int3
  4831fc:	cc                   	int3
  4831fd:	cc                   	int3
  4831fe:	cc                   	int3
  4831ff:	cc                   	int3
  483200:	cc                   	int3
  483201:	cc                   	int3
  483202:	cc                   	int3
  483203:	cc                   	int3
  483204:	cc                   	int3
  483205:	cc                   	int3
  483206:	cc                   	int3
  483207:	cc                   	int3
  483208:	cc                   	int3
  483209:	cc                   	int3
  48320a:	cc                   	int3
  48320b:	cc                   	int3
  48320c:	cc                   	int3
  48320d:	cc                   	int3
  48320e:	cc                   	int3
  48320f:	cc                   	int3
  483210:	cc                   	int3
  483211:	cc                   	int3
  483212:	cc                   	int3
  483213:	cc                   	int3
  483214:	cc                   	int3
  483215:	cc                   	int3
  483216:	cc                   	int3
  483217:	cc                   	int3
  483218:	cc                   	int3
  483219:	cc                   	int3
  48321a:	cc                   	int3
  48321b:	cc                   	int3
  48321c:	cc                   	int3
  48321d:	cc                   	int3
  48321e:	cc                   	int3
  48321f:	cc                   	int3
  483220:	cc                   	int3
  483221:	cc                   	int3
  483222:	cc                   	int3
  483223:	cc                   	int3
  483224:	cc                   	int3
  483225:	cc                   	int3
  483226:	cc                   	int3
  483227:	cc                   	int3
  483228:	cc                   	int3
  483229:	cc                   	int3
  48322a:	cc                   	int3
  48322b:	cc                   	int3
  48322c:	cc                   	int3
  48322d:	cc                   	int3
  48322e:	cc                   	int3
  48322f:	cc                   	int3
  483230:	cc                   	int3
  483231:	cc                   	int3
  483232:	cc                   	int3
  483233:	cc                   	int3
  483234:	cc                   	int3
  483235:	cc                   	int3
  483236:	cc                   	int3
  483237:	cc                   	int3
  483238:	cc                   	int3
  483239:	cc                   	int3
  48323a:	cc                   	int3
  48323b:	cc                   	int3
  48323c:	cc                   	int3
  48323d:	cc                   	int3
  48323e:	cc                   	int3
  48323f:	cc                   	int3
  483240:	cc                   	int3
  483241:	cc                   	int3
  483242:	cc                   	int3
  483243:	cc                   	int3
  483244:	cc                   	int3
  483245:	cc                   	int3
  483246:	cc                   	int3
  483247:	cc                   	int3
  483248:	cc                   	int3
  483249:	cc                   	int3
  48324a:	cc                   	int3
  48324b:	cc                   	int3
  48324c:	cc                   	int3
  48324d:	cc                   	int3
  48324e:	cc                   	int3
  48324f:	cc                   	int3
  483250:	cc                   	int3
  483251:	cc                   	int3
  483252:	cc                   	int3
  483253:	cc                   	int3
  483254:	cc                   	int3
  483255:	cc                   	int3
  483256:	cc                   	int3
  483257:	cc                   	int3
  483258:	cc                   	int3
  483259:	cc                   	int3
  48325a:	cc                   	int3
  48325b:	cc                   	int3
  48325c:	cc                   	int3
  48325d:	cc                   	int3
  48325e:	cc                   	int3
  48325f:	cc                   	int3
  483260:	cc                   	int3
  483261:	cc                   	int3
  483262:	cc                   	int3
  483263:	cc                   	int3
  483264:	cc                   	int3
  483265:	cc                   	int3
  483266:	cc                   	int3
  483267:	cc                   	int3
  483268:	cc                   	int3
  483269:	cc                   	int3
  48326a:	cc                   	int3
  48326b:	cc                   	int3
  48326c:	cc                   	int3
  48326d:	cc                   	int3
  48326e:	cc                   	int3
  48326f:	cc                   	int3
  483270:	cc                   	int3
  483271:	cc                   	int3
  483272:	cc                   	int3
  483273:	cc                   	int3
  483274:	cc                   	int3
  483275:	cc                   	int3
  483276:	cc                   	int3
  483277:	cc                   	int3
  483278:	cc                   	int3
  483279:	cc                   	int3
  48327a:	cc                   	int3
  48327b:	cc                   	int3
  48327c:	cc                   	int3
  48327d:	cc                   	int3
  48327e:	cc                   	int3
  48327f:	cc                   	int3
  483280:	cc                   	int3
  483281:	cc                   	int3
  483282:	cc                   	int3
  483283:	cc                   	int3
  483284:	cc                   	int3
  483285:	cc                   	int3
  483286:	cc                   	int3
  483287:	cc                   	int3
  483288:	cc                   	int3
  483289:	cc                   	int3
  48328a:	cc                   	int3
  48328b:	cc                   	int3
  48328c:	cc                   	int3
  48328d:	cc                   	int3
  48328e:	cc                   	int3
  48328f:	cc                   	int3
  483290:	cc                   	int3
  483291:	cc                   	int3
  483292:	cc                   	int3
  483293:	cc                   	int3
  483294:	cc                   	int3
  483295:	cc                   	int3
  483296:	cc                   	int3
  483297:	cc                   	int3
  483298:	cc                   	int3
  483299:	cc                   	int3
  48329a:	cc                   	int3
  48329b:	cc                   	int3
  48329c:	cc                   	int3
  48329d:	cc                   	int3
  48329e:	cc                   	int3
  48329f:	cc                   	int3
  4832a0:	cc                   	int3
  4832a1:	cc                   	int3
  4832a2:	cc                   	int3
  4832a3:	cc                   	int3
  4832a4:	cc                   	int3
  4832a5:	cc                   	int3
  4832a6:	cc                   	int3
  4832a7:	cc                   	int3
  4832a8:	cc                   	int3
  4832a9:	cc                   	int3
  4832aa:	cc                   	int3
  4832ab:	cc                   	int3
  4832ac:	cc                   	int3
  4832ad:	cc                   	int3
  4832ae:	cc                   	int3
  4832af:	cc                   	int3
