
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00480ba0 <.text+0x7fba0>:
  480ba0:	53                   	push   ebx
  480ba1:	55                   	push   ebp
  480ba2:	56                   	push   esi
  480ba3:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
  480ba7:	57                   	push   edi
  480ba8:	8b 7c 24 18          	mov    edi,DWORD PTR [esp+0x18]
  480bac:	33 ed                	xor    ebp,ebp
  480bae:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  480bb1:	8b 07                	mov    eax,DWORD PTR [edi]
  480bb3:	89 06                	mov    DWORD PTR [esi],eax
  480bb5:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  480bb8:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  480bbb:	8b 57 08             	mov    edx,DWORD PTR [edi+0x8]
  480bbe:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  480bc1:	e8 00 0c f8 ff       	call   0x4017c6
  480bc6:	dc 0d 48 72 4c 00    	fmul   QWORD PTR ds:0x4c7248
  480bcc:	dc 2d 40 77 4c 00    	fsubr  QWORD PTR ds:0x4c7740
  480bd2:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  480bd5:	e8 ec 0b f8 ff       	call   0x4017c6
  480bda:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  480be0:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  480be6:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  480be9:	e8 d8 0b f8 ff       	call   0x4017c6
  480bee:	dc 0d 48 72 4c 00    	fmul   QWORD PTR ds:0x4c7248
  480bf4:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  480bf7:	c7 46 1c 8f c2 f5 bd 	mov    DWORD PTR [esi+0x1c],0xbdf5c28f
  480bfe:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  480c01:	bb 01 00 00 00       	mov    ebx,0x1
  480c06:	dc 2d 40 77 4c 00    	fsubr  QWORD PTR ds:0x4c7740
  480c0c:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  480c0f:	39 5f 40             	cmp    DWORD PTR [edi+0x40],ebx
  480c12:	75 13                	jne    0x480c27
  480c14:	e8 ad 0b f8 ff       	call   0x4017c6
  480c19:	dc 0d a8 79 4c 00    	fmul   QWORD PTR ds:0x4c79a8
  480c1f:	d8 05 dc 71 4c 00    	fadd   DWORD PTR ds:0x4c71dc
  480c25:	eb 11                	jmp    0x480c38
  480c27:	e8 9a 0b f8 ff       	call   0x4017c6
  480c2c:	dc 0d b0 72 4c 00    	fmul   QWORD PTR ds:0x4c72b0
  480c32:	d8 05 84 76 4c 00    	fadd   DWORD PTR ds:0x4c7684
  480c38:	e8 03 24 03 00       	call   0x4b3040
  480c3d:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  480c40:	e8 81 0b f8 ff       	call   0x4017c6
  480c45:	dc 05 08 71 4c 00    	fadd   QWORD PTR ds:0x4c7108
  480c4b:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  480c4e:	83 7f 38 02          	cmp    DWORD PTR [edi+0x38],0x2
  480c52:	75 27                	jne    0x480c7b
  480c54:	e8 6d 0b f8 ff       	call   0x4017c6
  480c59:	d8 05 34 78 4c 00    	fadd   DWORD PTR ds:0x4c7834
  480c5f:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  480c62:	e8 5f 0b f8 ff       	call   0x4017c6
  480c67:	dc 0d 20 74 4c 00    	fmul   QWORD PTR ds:0x4c7420
  480c6d:	d8 05 74 72 4c 00    	fadd   DWORD PTR ds:0x4c7274
  480c73:	e8 c8 23 03 00       	call   0x4b3040
  480c78:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  480c7b:	8b 47 44             	mov    eax,DWORD PTR [edi+0x44]
  480c7e:	89 46 44             	mov    DWORD PTR [esi+0x44],eax
  480c81:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  480c84:	83 f8 ff             	cmp    eax,0xffffffff
  480c87:	75 48                	jne    0x480cd1
  480c89:	8b 47 38             	mov    eax,DWORD PTR [edi+0x38]
  480c8c:	3b c5                	cmp    eax,ebp
  480c8e:	75 0b                	jne    0x480c9b
  480c90:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  480c93:	8b 0d 38 cc 58 00    	mov    ecx,DWORD PTR ds:0x58cc38
  480c99:	eb 1d                	jmp    0x480cb8
  480c9b:	3b c3                	cmp    eax,ebx
  480c9d:	75 0b                	jne    0x480caa
  480c9f:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  480ca2:	8b 0d 4c cc 58 00    	mov    ecx,DWORD PTR ds:0x58cc4c
  480ca8:	eb 0e                	jmp    0x480cb8
  480caa:	83 f8 02             	cmp    eax,0x2
  480cad:	75 22                	jne    0x480cd1
  480caf:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  480cb2:	8b 0d 00 cc 58 00    	mov    ecx,DWORD PTR ds:0x58cc00
  480cb8:	8b 57 4c             	mov    edx,DWORD PTR [edi+0x4c]
  480cbb:	51                   	push   ecx
  480cbc:	52                   	push   edx
  480cbd:	e8 bb 1c f8 ff       	call   0x40297d
  480cc2:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  480cc5:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  480cc8:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  480ccb:	83 c4 08             	add    esp,0x8
  480cce:	88 58 3e             	mov    BYTE PTR [eax+0x3e],bl
  480cd1:	5f                   	pop    edi
  480cd2:	5e                   	pop    esi
  480cd3:	5d                   	pop    ebp
  480cd4:	5b                   	pop    ebx
  480cd5:	c3                   	ret
  480cd6:	90                   	nop
  480cd7:	90                   	nop
  480cd8:	90                   	nop
  480cd9:	90                   	nop
  480cda:	90                   	nop
  480cdb:	90                   	nop
  480cdc:	90                   	nop
  480cdd:	90                   	nop
  480cde:	90                   	nop
  480cdf:	90                   	nop
  480ce0:	cc                   	int3
  480ce1:	cc                   	int3
  480ce2:	cc                   	int3
  480ce3:	cc                   	int3
  480ce4:	cc                   	int3
  480ce5:	cc                   	int3
  480ce6:	cc                   	int3
  480ce7:	cc                   	int3
  480ce8:	cc                   	int3
  480ce9:	cc                   	int3
  480cea:	cc                   	int3
  480ceb:	cc                   	int3
  480cec:	cc                   	int3
  480ced:	cc                   	int3
  480cee:	cc                   	int3
  480cef:	cc                   	int3
  480cf0:	cc                   	int3
  480cf1:	cc                   	int3
  480cf2:	cc                   	int3
  480cf3:	cc                   	int3
  480cf4:	cc                   	int3
  480cf5:	cc                   	int3
  480cf6:	cc                   	int3
  480cf7:	cc                   	int3
  480cf8:	cc                   	int3
  480cf9:	cc                   	int3
  480cfa:	cc                   	int3
  480cfb:	cc                   	int3
  480cfc:	cc                   	int3
  480cfd:	cc                   	int3
  480cfe:	cc                   	int3
  480cff:	cc                   	int3
  480d00:	cc                   	int3
  480d01:	cc                   	int3
  480d02:	cc                   	int3
  480d03:	cc                   	int3
  480d04:	cc                   	int3
  480d05:	cc                   	int3
  480d06:	cc                   	int3
  480d07:	cc                   	int3
  480d08:	cc                   	int3
  480d09:	cc                   	int3
  480d0a:	cc                   	int3
  480d0b:	cc                   	int3
  480d0c:	cc                   	int3
  480d0d:	cc                   	int3
  480d0e:	cc                   	int3
  480d0f:	cc                   	int3
  480d10:	cc                   	int3
  480d11:	cc                   	int3
  480d12:	cc                   	int3
  480d13:	cc                   	int3
  480d14:	cc                   	int3
  480d15:	cc                   	int3
  480d16:	cc                   	int3
  480d17:	cc                   	int3
  480d18:	cc                   	int3
  480d19:	cc                   	int3
  480d1a:	cc                   	int3
  480d1b:	cc                   	int3
  480d1c:	cc                   	int3
  480d1d:	cc                   	int3
  480d1e:	cc                   	int3
  480d1f:	cc                   	int3
  480d20:	cc                   	int3
  480d21:	cc                   	int3
  480d22:	cc                   	int3
  480d23:	cc                   	int3
  480d24:	cc                   	int3
  480d25:	cc                   	int3
  480d26:	cc                   	int3
  480d27:	cc                   	int3
  480d28:	cc                   	int3
  480d29:	cc                   	int3
  480d2a:	cc                   	int3
  480d2b:	cc                   	int3
  480d2c:	cc                   	int3
  480d2d:	cc                   	int3
  480d2e:	cc                   	int3
  480d2f:	cc                   	int3
  480d30:	83 ec 34             	sub    esp,0x34
  480d33:	53                   	push   ebx
  480d34:	56                   	push   esi
  480d35:	8b 74 24 40          	mov    esi,DWORD PTR [esp+0x40]
  480d39:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  480d3f:	8b 86 98 00 00 00    	mov    eax,DWORD PTR [esi+0x98]
  480d45:	42                   	inc    edx
  480d46:	83 f8 ff             	cmp    eax,0xffffffff
  480d49:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  480d4f:	0f 84 82 00 00 00    	je     0x480dd7
  480d55:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  480d58:	51                   	push   ecx
  480d59:	50                   	push   eax
  480d5a:	e8 d2 03 f8 ff       	call   0x401131
  480d5f:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  480d62:	33 db                	xor    ebx,ebx
  480d64:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  480d68:	83 c4 04             	add    esp,0x4
  480d6b:	8b 42 44             	mov    eax,DWORD PTR [edx+0x44]
  480d6e:	33 d2                	xor    edx,edx
  480d70:	8b c8                	mov    ecx,eax
  480d72:	8a d4                	mov    dl,ah
  480d74:	81 e1 ff 00 00 00    	and    ecx,0xff
  480d7a:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  480d7e:	d1 e1                	shl    ecx,1
  480d80:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  480d84:	33 c0                	xor    eax,eax
  480d86:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  480d8a:	8a 44 24 46          	mov    al,BYTE PTR [esp+0x46]
  480d8e:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  480d92:	d1 e2                	shl    edx,1
  480d94:	d9 1c 24             	fstp   DWORD PTR [esp]
  480d97:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  480d9b:	51                   	push   ecx
  480d9c:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  480da0:	d1 e0                	shl    eax,1
  480da2:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  480da6:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  480daa:	d9 1c 24             	fstp   DWORD PTR [esp]
  480dad:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  480db1:	51                   	push   ecx
  480db2:	8b 8e 98 00 00 00    	mov    ecx,DWORD PTR [esi+0x98]
  480db8:	d9 1c 24             	fstp   DWORD PTR [esp]
  480dbb:	51                   	push   ecx
  480dbc:	e8 ff 05 f8 ff       	call   0x4013c0
  480dc1:	8b 96 98 00 00 00    	mov    edx,DWORD PTR [esi+0x98]
  480dc7:	68 00 00 c1 43       	push   0x43c10000
  480dcc:	52                   	push   edx
  480dcd:	e8 4f 0e f8 ff       	call   0x401c21
  480dd2:	83 c4 18             	add    esp,0x18
  480dd5:	eb 02                	jmp    0x480dd9
  480dd7:	33 db                	xor    ebx,ebx
  480dd9:	8b 06                	mov    eax,DWORD PTR [esi]
  480ddb:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  480dde:	3b c1                	cmp    eax,ecx
  480de0:	57                   	push   edi
  480de1:	7d 31                	jge    0x480e14
  480de3:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  480de9:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  480def:	3b ca                	cmp    ecx,edx
  480df1:	7c 21                	jl     0x480e14
  480df3:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  480df6:	8d 04 40             	lea    eax,[eax+eax*2]
  480df9:	c1 e0 05             	shl    eax,0x5
  480dfc:	8d 56 1c             	lea    edx,[esi+0x1c]
  480dff:	03 c7                	add    eax,edi
  480e01:	52                   	push   edx
  480e02:	50                   	push   eax
  480e03:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  480e06:	8b 06                	mov    eax,DWORD PTR [esi]
  480e08:	83 c4 08             	add    esp,0x8
  480e0b:	40                   	inc    eax
  480e0c:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  480e12:	89 06                	mov    DWORD PTR [esi],eax
  480e14:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  480e1a:	8b 06                	mov    eax,DWORD PTR [esi]
  480e1c:	41                   	inc    ecx
  480e1d:	3b c3                	cmp    eax,ebx
  480e1f:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  480e25:	89 5c 24 10          	mov    DWORD PTR [esp+0x10],ebx
  480e29:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  480e2d:	0f 86 cf 01 00 00    	jbe    0x481002
  480e33:	55                   	push   ebp
  480e34:	33 ed                	xor    ebp,ebp
  480e36:	eb 02                	jmp    0x480e3a
  480e38:	33 db                	xor    ebx,ebx
  480e3a:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  480e3d:	8b fd                	mov    edi,ebp
  480e3f:	03 f8                	add    edi,eax
  480e41:	d9 47 0c             	fld    DWORD PTR [edi+0xc]
  480e44:	d8 07                	fadd   DWORD PTR [edi]
  480e46:	8d 47 0c             	lea    eax,[edi+0xc]
  480e49:	8d 4f 18             	lea    ecx,[edi+0x18]
  480e4c:	51                   	push   ecx
  480e4d:	50                   	push   eax
  480e4e:	50                   	push   eax
  480e4f:	d9 1f                	fstp   DWORD PTR [edi]
  480e51:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  480e54:	d8 47 04             	fadd   DWORD PTR [edi+0x4]
  480e57:	d9 5f 04             	fstp   DWORD PTR [edi+0x4]
  480e5a:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  480e5d:	d8 47 08             	fadd   DWORD PTR [edi+0x8]
  480e60:	d9 5f 08             	fstp   DWORD PTR [edi+0x8]
  480e63:	e8 14 17 f8 ff       	call   0x40257c
  480e68:	8b 47 48             	mov    eax,DWORD PTR [edi+0x48]
  480e6b:	83 c4 0c             	add    esp,0xc
  480e6e:	40                   	inc    eax
  480e6f:	89 47 48             	mov    DWORD PTR [edi+0x48],eax
  480e72:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  480e75:	8b 4c 2a 48          	mov    ecx,DWORD PTR [edx+ebp*1+0x48]
  480e79:	8d 04 2a             	lea    eax,[edx+ebp*1]
  480e7c:	8b 54 2a 4c          	mov    edx,DWORD PTR [edx+ebp*1+0x4c]
  480e80:	3b ca                	cmp    ecx,edx
  480e82:	7e 13                	jle    0x480e97
  480e84:	39 9e dc 00 00 00    	cmp    DWORD PTR [esi+0xdc],ebx
  480e8a:	75 0b                	jne    0x480e97
  480e8c:	8d 56 1c             	lea    edx,[esi+0x1c]
  480e8f:	52                   	push   edx
  480e90:	50                   	push   eax
  480e91:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  480e94:	83 c4 08             	add    esp,0x8
  480e97:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  480e9a:	8d 0c 28             	lea    ecx,[eax+ebp*1]
  480e9d:	8b d1                	mov    edx,ecx
  480e9f:	8b 3a                	mov    edi,DWORD PTR [edx]
  480ea1:	8b 5a 04             	mov    ebx,DWORD PTR [edx+0x4]
  480ea4:	8b 42 08             	mov    eax,DWORD PTR [edx+0x8]
  480ea7:	8b 51 48             	mov    edx,DWORD PTR [ecx+0x48]
  480eaa:	89 54 24 48          	mov    DWORD PTR [esp+0x48],edx
  480eae:	89 44 24 40          	mov    DWORD PTR [esp+0x40],eax
  480eb2:	db 44 24 48          	fild   DWORD PTR [esp+0x48]
  480eb6:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  480eb9:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  480ebf:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  480ec5:	d9 54 24 10          	fst    DWORD PTR [esp+0x10]
  480ec9:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  480ecf:	df e0                	fnstsw ax
  480ed1:	f6 c4 01             	test   ah,0x1
  480ed4:	74 11                	je     0x480ee7
  480ed6:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  480eda:	c7 44 24 10 00 00 00 	mov    DWORD PTR [esp+0x10],0x0
  480ee1:	00 
  480ee2:	40                   	inc    eax
  480ee3:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  480ee7:	83 7e 54 02          	cmp    DWORD PTR [esi+0x54],0x2
  480eeb:	74 6d                	je     0x480f5a
  480eed:	d9 41 3c             	fld    DWORD PTR [ecx+0x3c]
  480ef0:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  480ef6:	db 44 24 48          	fild   DWORD PTR [esp+0x48]
  480efa:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  480f00:	de c1                	faddp  st(1),st
  480f02:	d9 5c 24 48          	fstp   DWORD PTR [esp+0x48]
  480f06:	e8 bb 08 f8 ff       	call   0x4017c6
  480f0b:	dc 0d 28 79 4c 00    	fmul   QWORD PTR ds:0x4c7928
  480f11:	e8 2a 21 03 00       	call   0x4b3040
  480f16:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  480f19:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  480f1d:	8b 4c 29 54          	mov    ecx,DWORD PTR [ecx+ebp*1+0x54]
  480f21:	8d 51 0c             	lea    edx,[ecx+0xc]
  480f24:	66 89 41 3c          	mov    WORD PTR [ecx+0x3c],ax
  480f28:	89 3a                	mov    DWORD PTR [edx],edi
  480f2a:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  480f2e:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  480f31:	89 7a 08             	mov    DWORD PTR [edx+0x8],edi
  480f34:	8a 51 3f             	mov    dl,BYTE PTR [ecx+0x3f]
  480f37:	33 ff                	xor    edi,edi
  480f39:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  480f3e:	0f 94 c0             	sete   al
  480f41:	24 01                	and    al,0x1
  480f43:	80 e2 ef             	and    dl,0xef
  480f46:	c0 e0 04             	shl    al,0x4
  480f49:	0a c2                	or     al,dl
  480f4b:	66 89 79 38          	mov    WORD PTR [ecx+0x38],di
  480f4f:	0c 0c                	or     al,0xc
  480f51:	66 89 79 3a          	mov    WORD PTR [ecx+0x3a],di
  480f55:	88 41 3f             	mov    BYTE PTR [ecx+0x3f],al
  480f58:	eb 4f                	jmp    0x480fa9
  480f5a:	db 44 24 48          	fild   DWORD PTR [esp+0x48]
  480f5e:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  480f61:	c1 e2 06             	shl    edx,0x6
  480f64:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  480f6a:	d8 41 3c             	fadd   DWORD PTR [ecx+0x3c]
  480f6d:	8d 48 0c             	lea    ecx,[eax+0xc]
  480f70:	66 89 50 3c          	mov    WORD PTR [eax+0x3c],dx
  480f74:	89 39                	mov    DWORD PTR [ecx],edi
  480f76:	8b 7c 24 40          	mov    edi,DWORD PTR [esp+0x40]
  480f7a:	89 59 04             	mov    DWORD PTR [ecx+0x4],ebx
  480f7d:	89 79 08             	mov    DWORD PTR [ecx+0x8],edi
  480f80:	33 c9                	xor    ecx,ecx
  480f82:	81 fa 00 00 ff ff    	cmp    edx,0xffff0000
  480f88:	66 89 48 38          	mov    WORD PTR [eax+0x38],cx
  480f8c:	0f 94 c2             	sete   dl
  480f8f:	66 89 48 3a          	mov    WORD PTR [eax+0x3a],cx
  480f93:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  480f96:	80 e2 01             	and    dl,0x1
  480f99:	80 e1 ef             	and    cl,0xef
  480f9c:	c0 e2 04             	shl    dl,0x4
  480f9f:	0a d1                	or     dl,cl
  480fa1:	80 ca 0c             	or     dl,0xc
  480fa4:	33 ff                	xor    edi,edi
  480fa6:	88 50 3f             	mov    BYTE PTR [eax+0x3f],dl
  480fa9:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  480fac:	8b 44 2a 54          	mov    eax,DWORD PTR [edx+ebp*1+0x54]
  480fb0:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  480fb3:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  480fb6:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  480fb9:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  480fbd:	8b 44 28 54          	mov    eax,DWORD PTR [eax+ebp*1+0x54]
  480fc1:	89 38                	mov    DWORD PTR [eax],edi
  480fc3:	89 78 04             	mov    DWORD PTR [eax+0x4],edi
  480fc6:	89 78 08             	mov    DWORD PTR [eax+0x8],edi
  480fc9:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  480fcc:	8b 5c 29 44          	mov    ebx,DWORD PTR [ecx+ebp*1+0x44]
  480fd0:	8d 3c 29             	lea    edi,[ecx+ebp*1]
  480fd3:	81 e3 ff ff ff 00    	and    ebx,0xffffff
  480fd9:	e8 62 20 03 00       	call   0x4b3040
  480fde:	8b 57 54             	mov    edx,DWORD PTR [edi+0x54]
  480fe1:	83 c5 60             	add    ebp,0x60
  480fe4:	c1 e0 18             	shl    eax,0x18
  480fe7:	0b d8                	or     ebx,eax
  480fe9:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  480fed:	89 5a 34             	mov    DWORD PTR [edx+0x34],ebx
  480ff0:	8b 0e                	mov    ecx,DWORD PTR [esi]
  480ff2:	40                   	inc    eax
  480ff3:	3b c1                	cmp    eax,ecx
  480ff5:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  480ff9:	0f 82 39 fe ff ff    	jb     0x480e38
  480fff:	33 db                	xor    ebx,ebx
  481001:	5d                   	pop    ebp
  481002:	8d 46 1c             	lea    eax,[esi+0x1c]
  481005:	8b c8                	mov    ecx,eax
  481007:	8b 11                	mov    edx,DWORD PTR [ecx]
  481009:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  48100d:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  481011:	d8 05 f0 74 4c 00    	fadd   DWORD PTR ds:0x4c74f0
  481017:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  48101a:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  48101e:	8b 10                	mov    edx,DWORD PTR [eax]
  481020:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  481023:	89 54 24 28          	mov    DWORD PTR [esp+0x28],edx
  481027:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  48102b:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  48102f:	d8 05 f0 74 4c 00    	fadd   DWORD PTR ds:0x4c74f0
  481035:	89 4c 24 24          	mov    DWORD PTR [esp+0x24],ecx
  481039:	8b 48 04             	mov    ecx,DWORD PTR [eax+0x4]
  48103c:	8b 50 08             	mov    edx,DWORD PTR [eax+0x8]
  48103f:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
  481043:	89 54 24 30          	mov    DWORD PTR [esp+0x30],edx
  481047:	8b 56 68             	mov    edx,DWORD PTR [esi+0x68]
  48104a:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  48104e:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  481052:	d8 05 f0 74 4c 00    	fadd   DWORD PTR ds:0x4c74f0
  481058:	8d 44 24 1c          	lea    eax,[esp+0x1c]
  48105c:	8d 4c 24 28          	lea    ecx,[esp+0x28]
  481060:	50                   	push   eax
  481061:	51                   	push   ecx
  481062:	52                   	push   edx
  481063:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  481067:	d9 44 24 34          	fld    DWORD PTR [esp+0x34]
  48106b:	d8 25 f0 74 4c 00    	fsub   DWORD PTR ds:0x4c74f0
  481071:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  481075:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  481079:	d8 25 f0 74 4c 00    	fsub   DWORD PTR ds:0x4c74f0
  48107f:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  481083:	d9 44 24 3c          	fld    DWORD PTR [esp+0x3c]
  481087:	d8 25 f0 74 4c 00    	fsub   DWORD PTR ds:0x4c74f0
  48108d:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  481091:	e8 64 00 f8 ff       	call   0x4010fa
  481096:	8b 86 dc 00 00 00    	mov    eax,DWORD PTR [esi+0xdc]
  48109c:	83 c4 0c             	add    esp,0xc
  48109f:	3b c3                	cmp    eax,ebx
  4810a1:	5f                   	pop    edi
  4810a2:	74 1b                	je     0x4810bf
  4810a4:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  4810a8:	8b 0e                	mov    ecx,DWORD PTR [esi]
  4810aa:	3b c1                	cmp    eax,ecx
  4810ac:	75 11                	jne    0x4810bf
  4810ae:	6a 01                	push   0x1
  4810b0:	56                   	push   esi
  4810b1:	89 9e d8 00 00 00    	mov    DWORD PTR [esi+0xd8],ebx
  4810b7:	e8 53 04 f8 ff       	call   0x40150f
  4810bc:	83 c4 08             	add    esp,0x8
  4810bf:	5e                   	pop    esi
  4810c0:	5b                   	pop    ebx
  4810c1:	83 c4 34             	add    esp,0x34
  4810c4:	c3                   	ret
  4810c5:	90                   	nop
  4810c6:	90                   	nop
  4810c7:	90                   	nop
  4810c8:	90                   	nop
  4810c9:	90                   	nop
  4810ca:	90                   	nop
  4810cb:	90                   	nop
  4810cc:	90                   	nop
  4810cd:	90                   	nop
  4810ce:	90                   	nop
  4810cf:	90                   	nop
  4810d0:	cc                   	int3
  4810d1:	cc                   	int3
  4810d2:	cc                   	int3
  4810d3:	cc                   	int3
  4810d4:	cc                   	int3
  4810d5:	cc                   	int3
  4810d6:	cc                   	int3
  4810d7:	cc                   	int3
  4810d8:	cc                   	int3
  4810d9:	cc                   	int3
  4810da:	cc                   	int3
  4810db:	cc                   	int3
  4810dc:	cc                   	int3
  4810dd:	cc                   	int3
  4810de:	cc                   	int3
  4810df:	cc                   	int3
  4810e0:	cc                   	int3
  4810e1:	cc                   	int3
  4810e2:	cc                   	int3
  4810e3:	cc                   	int3
  4810e4:	cc                   	int3
  4810e5:	cc                   	int3
  4810e6:	cc                   	int3
  4810e7:	cc                   	int3
  4810e8:	cc                   	int3
  4810e9:	cc                   	int3
  4810ea:	cc                   	int3
  4810eb:	cc                   	int3
  4810ec:	cc                   	int3
  4810ed:	cc                   	int3
  4810ee:	cc                   	int3
  4810ef:	cc                   	int3
  4810f0:	cc                   	int3
  4810f1:	cc                   	int3
  4810f2:	cc                   	int3
  4810f3:	cc                   	int3
  4810f4:	cc                   	int3
  4810f5:	cc                   	int3
  4810f6:	cc                   	int3
  4810f7:	cc                   	int3
  4810f8:	cc                   	int3
  4810f9:	cc                   	int3
  4810fa:	cc                   	int3
  4810fb:	cc                   	int3
  4810fc:	cc                   	int3
  4810fd:	cc                   	int3
  4810fe:	cc                   	int3
  4810ff:	cc                   	int3
  481100:	cc                   	int3
  481101:	cc                   	int3
  481102:	cc                   	int3
  481103:	cc                   	int3
  481104:	cc                   	int3
  481105:	cc                   	int3
  481106:	cc                   	int3
  481107:	cc                   	int3
  481108:	cc                   	int3
  481109:	cc                   	int3
  48110a:	cc                   	int3
  48110b:	cc                   	int3
  48110c:	cc                   	int3
  48110d:	cc                   	int3
  48110e:	cc                   	int3
  48110f:	cc                   	int3
  481110:	cc                   	int3
  481111:	cc                   	int3
  481112:	cc                   	int3
  481113:	cc                   	int3
  481114:	cc                   	int3
  481115:	cc                   	int3
  481116:	cc                   	int3
  481117:	cc                   	int3
  481118:	cc                   	int3
  481119:	cc                   	int3
  48111a:	cc                   	int3
  48111b:	cc                   	int3
  48111c:	cc                   	int3
  48111d:	cc                   	int3
  48111e:	cc                   	int3
  48111f:	cc                   	int3
  481120:	cc                   	int3
  481121:	cc                   	int3
  481122:	cc                   	int3
  481123:	cc                   	int3
  481124:	cc                   	int3
  481125:	cc                   	int3
  481126:	cc                   	int3
  481127:	cc                   	int3
  481128:	cc                   	int3
  481129:	cc                   	int3
  48112a:	cc                   	int3
  48112b:	cc                   	int3
  48112c:	cc                   	int3
  48112d:	cc                   	int3
  48112e:	cc                   	int3
  48112f:	cc                   	int3
  481130:	cc                   	int3
  481131:	cc                   	int3
  481132:	cc                   	int3
  481133:	cc                   	int3
  481134:	cc                   	int3
  481135:	cc                   	int3
  481136:	cc                   	int3
  481137:	cc                   	int3
  481138:	cc                   	int3
  481139:	cc                   	int3
  48113a:	cc                   	int3
  48113b:	cc                   	int3
  48113c:	cc                   	int3
  48113d:	cc                   	int3
  48113e:	cc                   	int3
  48113f:	cc                   	int3
  481140:	cc                   	int3
  481141:	cc                   	int3
  481142:	cc                   	int3
  481143:	cc                   	int3
  481144:	cc                   	int3
  481145:	cc                   	int3
  481146:	cc                   	int3
  481147:	cc                   	int3
  481148:	cc                   	int3
  481149:	cc                   	int3
  48114a:	cc                   	int3
  48114b:	cc                   	int3
  48114c:	cc                   	int3
  48114d:	cc                   	int3
  48114e:	cc                   	int3
  48114f:	cc                   	int3
  481150:	cc                   	int3
  481151:	cc                   	int3
  481152:	cc                   	int3
  481153:	cc                   	int3
  481154:	cc                   	int3
  481155:	cc                   	int3
  481156:	cc                   	int3
  481157:	cc                   	int3
  481158:	cc                   	int3
  481159:	cc                   	int3
  48115a:	cc                   	int3
  48115b:	cc                   	int3
  48115c:	cc                   	int3
  48115d:	cc                   	int3
  48115e:	cc                   	int3
  48115f:	cc                   	int3
  481160:	cc                   	int3
  481161:	cc                   	int3
  481162:	cc                   	int3
  481163:	cc                   	int3
  481164:	cc                   	int3
  481165:	cc                   	int3
  481166:	cc                   	int3
  481167:	cc                   	int3
  481168:	cc                   	int3
  481169:	cc                   	int3
  48116a:	cc                   	int3
  48116b:	cc                   	int3
  48116c:	cc                   	int3
  48116d:	cc                   	int3
  48116e:	cc                   	int3
  48116f:	cc                   	int3
  481170:	cc                   	int3
  481171:	cc                   	int3
  481172:	cc                   	int3
  481173:	cc                   	int3
  481174:	cc                   	int3
  481175:	cc                   	int3
  481176:	cc                   	int3
  481177:	cc                   	int3
  481178:	cc                   	int3
  481179:	cc                   	int3
  48117a:	cc                   	int3
  48117b:	cc                   	int3
  48117c:	cc                   	int3
  48117d:	cc                   	int3
  48117e:	cc                   	int3
  48117f:	cc                   	int3
  481180:	cc                   	int3
  481181:	cc                   	int3
  481182:	cc                   	int3
  481183:	cc                   	int3
  481184:	cc                   	int3
  481185:	cc                   	int3
  481186:	cc                   	int3
  481187:	cc                   	int3
  481188:	cc                   	int3
  481189:	cc                   	int3
  48118a:	cc                   	int3
  48118b:	cc                   	int3
  48118c:	cc                   	int3
  48118d:	cc                   	int3
  48118e:	cc                   	int3
  48118f:	cc                   	int3
  481190:	cc                   	int3
  481191:	cc                   	int3
  481192:	cc                   	int3
  481193:	cc                   	int3
  481194:	cc                   	int3
  481195:	cc                   	int3
  481196:	cc                   	int3
  481197:	cc                   	int3
  481198:	cc                   	int3
  481199:	cc                   	int3
  48119a:	cc                   	int3
  48119b:	cc                   	int3
  48119c:	cc                   	int3
  48119d:	cc                   	int3
  48119e:	cc                   	int3
  48119f:	cc                   	int3
  4811a0:	cc                   	int3
  4811a1:	cc                   	int3
  4811a2:	cc                   	int3
  4811a3:	cc                   	int3
  4811a4:	cc                   	int3
  4811a5:	cc                   	int3
  4811a6:	cc                   	int3
  4811a7:	cc                   	int3
  4811a8:	cc                   	int3
  4811a9:	cc                   	int3
  4811aa:	cc                   	int3
  4811ab:	cc                   	int3
  4811ac:	cc                   	int3
  4811ad:	cc                   	int3
  4811ae:	cc                   	int3
  4811af:	cc                   	int3
  4811b0:	cc                   	int3
  4811b1:	cc                   	int3
  4811b2:	cc                   	int3
  4811b3:	cc                   	int3
  4811b4:	cc                   	int3
  4811b5:	cc                   	int3
  4811b6:	cc                   	int3
  4811b7:	cc                   	int3
  4811b8:	cc                   	int3
  4811b9:	cc                   	int3
  4811ba:	cc                   	int3
  4811bb:	cc                   	int3
  4811bc:	cc                   	int3
  4811bd:	cc                   	int3
  4811be:	cc                   	int3
  4811bf:	cc                   	int3
