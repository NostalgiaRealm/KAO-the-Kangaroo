
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00479e40 <.text+0x78e40>:
  479e40:	53                   	push   ebx
  479e41:	56                   	push   esi
  479e42:	8b 74 24 0c          	mov    esi,DWORD PTR [esp+0xc]
  479e46:	57                   	push   edi
  479e47:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
  479e4b:	33 db                	xor    ebx,ebx
  479e4d:	89 5e 48             	mov    DWORD PTR [esi+0x48],ebx
  479e50:	8b 07                	mov    eax,DWORD PTR [edi]
  479e52:	89 06                	mov    DWORD PTR [esi],eax
  479e54:	8b 4f 04             	mov    ecx,DWORD PTR [edi+0x4]
  479e57:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  479e5a:	8b 57 08             	mov    edx,DWORD PTR [edi+0x8]
  479e5d:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  479e60:	e8 61 79 f8 ff       	call   0x4017c6
  479e65:	dc 0d c8 78 4c 00    	fmul   QWORD PTR ds:0x4c78c8
  479e6b:	c7 46 10 00 00 80 3f 	mov    DWORD PTR [esi+0x10],0x3f800000
  479e72:	dc 2d b8 78 4c 00    	fsubr  QWORD PTR ds:0x4c78b8
  479e78:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  479e7b:	e8 46 79 f8 ff       	call   0x4017c6
  479e80:	dc 0d c8 78 4c 00    	fmul   QWORD PTR ds:0x4c78c8
  479e86:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  479e89:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  479e8c:	c7 46 1c 0a d7 23 bc 	mov    DWORD PTR [esi+0x1c],0xbc23d70a
  479e93:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  479e96:	dc 2d b8 78 4c 00    	fsubr  QWORD PTR ds:0x4c78b8
  479e9c:	83 f8 ff             	cmp    eax,0xffffffff
  479e9f:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  479ea2:	d9 47 30             	fld    DWORD PTR [edi+0x30]
  479ea5:	d8 0d f8 74 4c 00    	fmul   DWORD PTR ds:0x4c74f8
  479eab:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  479eae:	75 27                	jne    0x479ed7
  479eb0:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  479eb3:	50                   	push   eax
  479eb4:	e8 e8 8e f8 ff       	call   0x402da1
  479eb9:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  479ebc:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  479ebf:	c6 40 20 02          	mov    BYTE PTR [eax+0x20],0x2
  479ec3:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  479ec6:	83 c4 04             	add    esp,0x4
  479ec9:	c7 40 18 ff a0 a0 ff 	mov    DWORD PTR [eax+0x18],0xffa0a0ff
  479ed0:	c7 40 1c ff c8 c8 ff 	mov    DWORD PTR [eax+0x1c],0xffc8c8ff
  479ed7:	83 7e 54 fe          	cmp    DWORD PTR [esi+0x54],0xfffffffe
  479edb:	75 4c                	jne    0x479f29
  479edd:	33 c9                	xor    ecx,ecx
  479edf:	33 d2                	xor    edx,edx
  479ee1:	89 4e 0c             	mov    DWORD PTR [esi+0xc],ecx
  479ee4:	bb 01 00 00 00       	mov    ebx,0x1
  479ee9:	89 4e 10             	mov    DWORD PTR [esi+0x10],ecx
  479eec:	89 4e 14             	mov    DWORD PTR [esi+0x14],ecx
  479eef:	89 56 18             	mov    DWORD PTR [esi+0x18],edx
  479ef2:	89 56 1c             	mov    DWORD PTR [esi+0x1c],edx
  479ef5:	89 56 20             	mov    DWORD PTR [esi+0x20],edx
  479ef8:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  479efb:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  479efe:	d8 05 f8 74 4c 00    	fadd   DWORD PTR ds:0x4c74f8
  479f04:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  479f07:	a1 f4 cb 58 00       	mov    eax,ds:0x58cbf4
  479f0c:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  479f0f:	50                   	push   eax
  479f10:	51                   	push   ecx
  479f11:	e8 67 8a f8 ff       	call   0x40297d
  479f16:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  479f19:	c7 40 34 00 00 ff 80 	mov    DWORD PTR [eax+0x34],0x80ff0000
  479f20:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  479f23:	83 c4 08             	add    esp,0x8
  479f26:	88 5a 3e             	mov    BYTE PTR [edx+0x3e],bl
  479f29:	5f                   	pop    edi
  479f2a:	5e                   	pop    esi
  479f2b:	5b                   	pop    ebx
  479f2c:	c3                   	ret
  479f2d:	90                   	nop
  479f2e:	90                   	nop
  479f2f:	90                   	nop
  479f30:	cc                   	int3
  479f31:	cc                   	int3
  479f32:	cc                   	int3
  479f33:	cc                   	int3
  479f34:	cc                   	int3
  479f35:	cc                   	int3
  479f36:	cc                   	int3
  479f37:	cc                   	int3
  479f38:	cc                   	int3
  479f39:	cc                   	int3
  479f3a:	cc                   	int3
  479f3b:	cc                   	int3
  479f3c:	cc                   	int3
  479f3d:	cc                   	int3
  479f3e:	cc                   	int3
  479f3f:	cc                   	int3
  479f40:	cc                   	int3
  479f41:	cc                   	int3
  479f42:	cc                   	int3
  479f43:	cc                   	int3
  479f44:	cc                   	int3
  479f45:	cc                   	int3
  479f46:	cc                   	int3
  479f47:	cc                   	int3
  479f48:	cc                   	int3
  479f49:	cc                   	int3
  479f4a:	cc                   	int3
  479f4b:	cc                   	int3
  479f4c:	cc                   	int3
  479f4d:	cc                   	int3
  479f4e:	cc                   	int3
  479f4f:	cc                   	int3
  479f50:	cc                   	int3
  479f51:	cc                   	int3
  479f52:	cc                   	int3
  479f53:	cc                   	int3
  479f54:	cc                   	int3
  479f55:	cc                   	int3
  479f56:	cc                   	int3
  479f57:	cc                   	int3
  479f58:	cc                   	int3
  479f59:	cc                   	int3
  479f5a:	cc                   	int3
  479f5b:	cc                   	int3
  479f5c:	cc                   	int3
  479f5d:	cc                   	int3
  479f5e:	cc                   	int3
  479f5f:	cc                   	int3
  479f60:	cc                   	int3
  479f61:	cc                   	int3
  479f62:	cc                   	int3
  479f63:	cc                   	int3
  479f64:	cc                   	int3
  479f65:	cc                   	int3
  479f66:	cc                   	int3
  479f67:	cc                   	int3
  479f68:	cc                   	int3
  479f69:	cc                   	int3
  479f6a:	cc                   	int3
  479f6b:	cc                   	int3
  479f6c:	cc                   	int3
  479f6d:	cc                   	int3
  479f6e:	cc                   	int3
  479f6f:	cc                   	int3
  479f70:	83 ec 20             	sub    esp,0x20
  479f73:	55                   	push   ebp
  479f74:	56                   	push   esi
  479f75:	57                   	push   edi
  479f76:	8b 7c 24 30          	mov    edi,DWORD PTR [esp+0x30]
  479f7a:	8b b7 88 00 00 00    	mov    esi,DWORD PTR [edi+0x88]
  479f80:	8b 8f 84 00 00 00    	mov    ecx,DWORD PTR [edi+0x84]
  479f86:	46                   	inc    esi
  479f87:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  479f8b:	8b c6                	mov    eax,esi
  479f8d:	89 b7 88 00 00 00    	mov    DWORD PTR [edi+0x88],esi
  479f93:	3b c1                	cmp    eax,ecx
  479f95:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  479f99:	7c 12                	jl     0x479fad
  479f9b:	6a 01                	push   0x1
  479f9d:	57                   	push   edi
  479f9e:	e8 6c 75 f8 ff       	call   0x40150f
  479fa3:	83 c4 08             	add    esp,0x8
  479fa6:	5f                   	pop    edi
  479fa7:	5e                   	pop    esi
  479fa8:	5d                   	pop    ebp
  479fa9:	83 c4 20             	add    esp,0x20
  479fac:	c3                   	ret
  479fad:	db 44 24 30          	fild   DWORD PTR [esp+0x30]
  479fb1:	da 74 24 0c          	fidiv  DWORD PTR [esp+0xc]
  479fb5:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  479fbb:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  479fc1:	e8 7a 90 03 00       	call   0x4b3040
  479fc6:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  479fca:	8b 07                	mov    eax,DWORD PTR [edi]
  479fcc:	33 ed                	xor    ebp,ebp
  479fce:	3b c5                	cmp    eax,ebp
  479fd0:	89 6c 24 0c          	mov    DWORD PTR [esp+0xc],ebp
  479fd4:	0f 86 2e 01 00 00    	jbe    0x47a108
  479fda:	53                   	push   ebx
  479fdb:	8b 5f 14             	mov    ebx,DWORD PTR [edi+0x14]
  479fde:	8b f5                	mov    esi,ebp
  479fe0:	03 f3                	add    esi,ebx
  479fe2:	d9 06                	fld    DWORD PTR [esi]
  479fe4:	d8 46 0c             	fadd   DWORD PTR [esi+0xc]
  479fe7:	8d 46 0c             	lea    eax,[esi+0xc]
  479fea:	8d 4e 18             	lea    ecx,[esi+0x18]
  479fed:	51                   	push   ecx
  479fee:	50                   	push   eax
  479fef:	50                   	push   eax
  479ff0:	d9 1e                	fstp   DWORD PTR [esi]
  479ff2:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  479ff5:	d8 46 04             	fadd   DWORD PTR [esi+0x4]
  479ff8:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  479ffb:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  479ffe:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  47a001:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47a004:	e8 73 85 f8 ff       	call   0x40257c
  47a009:	8b 46 48             	mov    eax,DWORD PTR [esi+0x48]
  47a00c:	83 c4 0c             	add    esp,0xc
  47a00f:	40                   	inc    eax
  47a010:	89 46 48             	mov    DWORD PTR [esi+0x48],eax
  47a013:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47a016:	8d 04 2a             	lea    eax,[edx+ebp*1]
  47a019:	8b f0                	mov    esi,eax
  47a01b:	8b 58 58             	mov    ebx,DWORD PTR [eax+0x58]
  47a01e:	8b 0e                	mov    ecx,DWORD PTR [esi]
  47a020:	85 db                	test   ebx,ebx
  47a022:	8b 56 04             	mov    edx,DWORD PTR [esi+0x4]
  47a025:	8b 76 08             	mov    esi,DWORD PTR [esi+0x8]
  47a028:	89 74 24 2c          	mov    DWORD PTR [esp+0x2c],esi
  47a02c:	75 67                	jne    0x47a095
  47a02e:	8b f0                	mov    esi,eax
  47a030:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  47a033:	8b 1e                	mov    ebx,DWORD PTR [esi]
  47a035:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  47a039:	8b 5e 04             	mov    ebx,DWORD PTR [esi+0x4]
  47a03c:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  47a040:	8b d8                	mov    ebx,eax
  47a042:	8b 76 08             	mov    esi,DWORD PTR [esi+0x8]
  47a045:	83 c0 0c             	add    eax,0xc
  47a048:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  47a04c:	d8 05 78 72 4c 00    	fadd   DWORD PTR ds:0x4c7278
  47a052:	89 0b                	mov    DWORD PTR [ebx],ecx
  47a054:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  47a058:	89 53 04             	mov    DWORD PTR [ebx+0x4],edx
  47a05b:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  47a05f:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  47a063:	89 4b 08             	mov    DWORD PTR [ebx+0x8],ecx
  47a066:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  47a06a:	89 10                	mov    DWORD PTR [eax],edx
  47a06c:	89 48 04             	mov    DWORD PTR [eax+0x4],ecx
  47a06f:	89 70 08             	mov    DWORD PTR [eax+0x8],esi
  47a072:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47a075:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
  47a079:	8b 4c 2a 54          	mov    ecx,DWORD PTR [edx+ebp*1+0x54]
  47a07d:	c1 e0 18             	shl    eax,0x18
  47a080:	8b d0                	mov    edx,eax
  47a082:	81 ca ff a0 a0 00    	or     edx,0xa0a0ff
  47a088:	0d ff c8 c8 00       	or     eax,0xc8c8ff
  47a08d:	89 51 18             	mov    DWORD PTR [ecx+0x18],edx
  47a090:	89 41 1c             	mov    DWORD PTR [ecx+0x1c],eax
  47a093:	eb 5c                	jmp    0x47a0f1
  47a095:	db 87 88 00 00 00    	fild   DWORD PTR [edi+0x88]
  47a09b:	d8 48 3c             	fmul   DWORD PTR [eax+0x3c]
  47a09e:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  47a0a1:	d9 54 24 14          	fst    DWORD PTR [esp+0x14]
  47a0a5:	8b 5c 24 14          	mov    ebx,DWORD PTR [esp+0x14]
  47a0a9:	d9 58 1c             	fstp   DWORD PTR [eax+0x1c]
  47a0ac:	89 58 20             	mov    DWORD PTR [eax+0x20],ebx
  47a0af:	8b 47 14             	mov    eax,DWORD PTR [edi+0x14]
  47a0b2:	8b 44 28 54          	mov    eax,DWORD PTR [eax+ebp*1+0x54]
  47a0b6:	8d 58 0c             	lea    ebx,[eax+0xc]
  47a0b9:	66 c7 40 38 ff 3f    	mov    WORD PTR [eax+0x38],0x3fff
  47a0bf:	89 0b                	mov    DWORD PTR [ebx],ecx
  47a0c1:	33 c9                	xor    ecx,ecx
  47a0c3:	66 89 48 3a          	mov    WORD PTR [eax+0x3a],cx
  47a0c7:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  47a0cb:	89 53 04             	mov    DWORD PTR [ebx+0x4],edx
  47a0ce:	8b 4c 24 34          	mov    ecx,DWORD PTR [esp+0x34]
  47a0d2:	c1 e1 18             	shl    ecx,0x18
  47a0d5:	89 73 08             	mov    DWORD PTR [ebx+0x8],esi
  47a0d8:	8a 58 3f             	mov    bl,BYTE PTR [eax+0x3f]
  47a0db:	80 e3 e3             	and    bl,0xe3
  47a0de:	81 c9 aa 96 96 00    	or     ecx,0x9696aa
  47a0e4:	88 58 3f             	mov    BYTE PTR [eax+0x3f],bl
  47a0e7:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47a0ea:	8b 44 2a 54          	mov    eax,DWORD PTR [edx+ebp*1+0x54]
  47a0ee:	89 48 34             	mov    DWORD PTR [eax+0x34],ecx
  47a0f1:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  47a0f5:	8b 0f                	mov    ecx,DWORD PTR [edi]
  47a0f7:	40                   	inc    eax
  47a0f8:	83 c5 60             	add    ebp,0x60
  47a0fb:	3b c1                	cmp    eax,ecx
  47a0fd:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  47a101:	0f 82 d4 fe ff ff    	jb     0x479fdb
  47a107:	5b                   	pop    ebx
  47a108:	5f                   	pop    edi
  47a109:	5e                   	pop    esi
  47a10a:	5d                   	pop    ebp
  47a10b:	83 c4 20             	add    esp,0x20
  47a10e:	c3                   	ret
  47a10f:	90                   	nop
  47a110:	cc                   	int3
  47a111:	cc                   	int3
  47a112:	cc                   	int3
  47a113:	cc                   	int3
  47a114:	cc                   	int3
  47a115:	cc                   	int3
  47a116:	cc                   	int3
  47a117:	cc                   	int3
  47a118:	cc                   	int3
  47a119:	cc                   	int3
  47a11a:	cc                   	int3
  47a11b:	cc                   	int3
  47a11c:	cc                   	int3
  47a11d:	cc                   	int3
  47a11e:	cc                   	int3
  47a11f:	cc                   	int3
  47a120:	cc                   	int3
  47a121:	cc                   	int3
  47a122:	cc                   	int3
  47a123:	cc                   	int3
  47a124:	cc                   	int3
  47a125:	cc                   	int3
  47a126:	cc                   	int3
  47a127:	cc                   	int3
  47a128:	cc                   	int3
  47a129:	cc                   	int3
  47a12a:	cc                   	int3
  47a12b:	cc                   	int3
  47a12c:	cc                   	int3
  47a12d:	cc                   	int3
  47a12e:	cc                   	int3
  47a12f:	cc                   	int3
  47a130:	cc                   	int3
  47a131:	cc                   	int3
  47a132:	cc                   	int3
  47a133:	cc                   	int3
  47a134:	cc                   	int3
  47a135:	cc                   	int3
  47a136:	cc                   	int3
  47a137:	cc                   	int3
  47a138:	cc                   	int3
  47a139:	cc                   	int3
  47a13a:	cc                   	int3
  47a13b:	cc                   	int3
  47a13c:	cc                   	int3
  47a13d:	cc                   	int3
  47a13e:	cc                   	int3
  47a13f:	cc                   	int3
  47a140:	cc                   	int3
  47a141:	cc                   	int3
  47a142:	cc                   	int3
  47a143:	cc                   	int3
  47a144:	cc                   	int3
  47a145:	cc                   	int3
  47a146:	cc                   	int3
  47a147:	cc                   	int3
  47a148:	cc                   	int3
  47a149:	cc                   	int3
  47a14a:	cc                   	int3
  47a14b:	cc                   	int3
  47a14c:	cc                   	int3
  47a14d:	cc                   	int3
  47a14e:	cc                   	int3
  47a14f:	cc                   	int3
  47a150:	cc                   	int3
  47a151:	cc                   	int3
  47a152:	cc                   	int3
  47a153:	cc                   	int3
  47a154:	cc                   	int3
  47a155:	cc                   	int3
  47a156:	cc                   	int3
  47a157:	cc                   	int3
  47a158:	cc                   	int3
  47a159:	cc                   	int3
  47a15a:	cc                   	int3
  47a15b:	cc                   	int3
  47a15c:	cc                   	int3
  47a15d:	cc                   	int3
  47a15e:	cc                   	int3
  47a15f:	cc                   	int3
  47a160:	cc                   	int3
  47a161:	cc                   	int3
  47a162:	cc                   	int3
  47a163:	cc                   	int3
  47a164:	cc                   	int3
  47a165:	cc                   	int3
  47a166:	cc                   	int3
  47a167:	cc                   	int3
  47a168:	cc                   	int3
  47a169:	cc                   	int3
  47a16a:	cc                   	int3
  47a16b:	cc                   	int3
  47a16c:	cc                   	int3
  47a16d:	cc                   	int3
  47a16e:	cc                   	int3
  47a16f:	cc                   	int3
  47a170:	cc                   	int3
  47a171:	cc                   	int3
  47a172:	cc                   	int3
  47a173:	cc                   	int3
  47a174:	cc                   	int3
  47a175:	cc                   	int3
  47a176:	cc                   	int3
  47a177:	cc                   	int3
  47a178:	cc                   	int3
  47a179:	cc                   	int3
  47a17a:	cc                   	int3
  47a17b:	cc                   	int3
  47a17c:	cc                   	int3
  47a17d:	cc                   	int3
  47a17e:	cc                   	int3
  47a17f:	cc                   	int3
  47a180:	83 ec 10             	sub    esp,0x10
  47a183:	33 c0                	xor    eax,eax
  47a185:	b9 c0 d5 58 00       	mov    ecx,0x58d5c0
  47a18a:	53                   	push   ebx
  47a18b:	55                   	push   ebp
  47a18c:	56                   	push   esi
  47a18d:	57                   	push   edi
  47a18e:	83 39 00             	cmp    DWORD PTR [ecx],0x0
  47a191:	0f 84 41 01 00 00    	je     0x47a2d8
  47a197:	81 c1 e0 00 00 00    	add    ecx,0xe0
  47a19d:	40                   	inc    eax
  47a19e:	81 f9 c0 95 5a 00    	cmp    ecx,0x5a95c0
  47a1a4:	7c e8                	jl     0x47a18e
  47a1a6:	68 24 df 4d 00       	push   0x4ddf24
  47a1ab:	e8 34 80 f8 ff       	call   0x4021e4
  47a1b0:	c7 44 24 14 ff ff ff 	mov    DWORD PTR [esp+0x14],0xffffffff
  47a1b7:	ff 
  47a1b8:	83 c4 04             	add    esp,0x4
  47a1bb:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
  47a1bf:	8b 94 24 8c 00 00 00 	mov    edx,DWORD PTR [esp+0x8c]
  47a1c6:	8b 02                	mov    eax,DWORD PTR [edx]
  47a1c8:	89 44 24 54          	mov    DWORD PTR [esp+0x54],eax
  47a1cc:	e8 f5 75 f8 ff       	call   0x4017c6
  47a1d1:	dc 0d 20 74 4c 00    	fmul   QWORD PTR ds:0x4c7420
  47a1d7:	d8 05 78 72 4c 00    	fadd   DWORD PTR ds:0x4c7278
  47a1dd:	e8 5e 8e 03 00       	call   0x4b3040
  47a1e2:	6a 00                	push   0x0
  47a1e4:	8d 48 ff             	lea    ecx,[eax-0x1]
  47a1e7:	6a 00                	push   0x0
  47a1e9:	51                   	push   ecx
  47a1ea:	8d 1c f5 00 00 00 00 	lea    ebx,[esi*8+0x0]
  47a1f1:	6a 01                	push   0x1
  47a1f3:	68 81 1b 40 00       	push   0x401b81
  47a1f8:	2b de                	sub    ebx,esi
  47a1fa:	68 1d 2f 40 00       	push   0x402f1d
  47a1ff:	b9 1a 00 00 00       	mov    ecx,0x1a
  47a204:	c1 e3 05             	shl    ebx,0x5
  47a207:	83 ec 68             	sub    esp,0x68
  47a20a:	8d b4 24 a4 00 00 00 	lea    esi,[esp+0xa4]
  47a211:	8b fc                	mov    edi,esp
  47a213:	8d ab a8 d5 58 00    	lea    ebp,[ebx+0x58d5a8]
  47a219:	6a 00                	push   0x0
  47a21b:	50                   	push   eax
  47a21c:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  47a21e:	55                   	push   ebp
  47a21f:	e8 b0 71 f8 ff       	call   0x4013d4
  47a224:	c7 83 2c d6 58 00 0f 	mov    DWORD PTR [ebx+0x58d62c],0xf
  47a22b:	00 00 00 
  47a22e:	8b 93 bc d5 58 00    	mov    edx,DWORD PTR [ebx+0x58d5bc]
  47a234:	81 c4 8c 00 00 00    	add    esp,0x8c
  47a23a:	33 f6                	xor    esi,esi
  47a23c:	c7 42 54 fe ff ff ff 	mov    DWORD PTR [edx+0x54],0xfffffffe
  47a243:	8b 83 ac d5 58 00    	mov    eax,DWORD PTR [ebx+0x58d5ac]
  47a249:	85 c0                	test   eax,eax
  47a24b:	89 83 b0 d5 58 00    	mov    DWORD PTR [ebx+0x58d5b0],eax
  47a251:	7e 30                	jle    0x47a283
  47a253:	33 ff                	xor    edi,edi
  47a255:	8d 83 c4 d5 58 00    	lea    eax,[ebx+0x58d5c4]
  47a25b:	50                   	push   eax
  47a25c:	8b 83 bc d5 58 00    	mov    eax,DWORD PTR [ebx+0x58d5bc]
  47a262:	03 c7                	add    eax,edi
  47a264:	50                   	push   eax
  47a265:	ff 93 b4 d5 58 00    	call   DWORD PTR [ebx+0x58d5b4]
  47a26b:	8b 45 00             	mov    eax,DWORD PTR [ebp+0x0]
  47a26e:	83 c4 08             	add    esp,0x8
  47a271:	40                   	inc    eax
  47a272:	46                   	inc    esi
  47a273:	89 45 00             	mov    DWORD PTR [ebp+0x0],eax
  47a276:	8b 83 b0 d5 58 00    	mov    eax,DWORD PTR [ebx+0x58d5b0]
  47a27c:	83 c7 60             	add    edi,0x60
  47a27f:	3b f0                	cmp    esi,eax
  47a281:	7c d2                	jl     0x47a255
  47a283:	8b 83 10 d6 58 00    	mov    eax,DWORD PTR [ebx+0x58d610]
  47a289:	8d 4c 24 24          	lea    ecx,[esp+0x24]
  47a28d:	8d 54 24 14          	lea    edx,[esp+0x14]
  47a291:	51                   	push   ecx
  47a292:	52                   	push   edx
  47a293:	50                   	push   eax
  47a294:	c7 44 24 20 80 08 80 	mov    DWORD PTR [esp+0x20],0xc7800880
  47a29b:	c7 
  47a29c:	c7 44 24 24 80 08 80 	mov    DWORD PTR [esp+0x24],0xc7800880
  47a2a3:	c7 
  47a2a4:	c7 44 24 28 80 08 80 	mov    DWORD PTR [esp+0x28],0xc7800880
  47a2ab:	c7 
  47a2ac:	c7 44 24 30 80 08 80 	mov    DWORD PTR [esp+0x30],0x47800880
  47a2b3:	47 
  47a2b4:	c7 44 24 34 80 08 80 	mov    DWORD PTR [esp+0x34],0x47800880
  47a2bb:	47 
  47a2bc:	c7 44 24 38 80 08 80 	mov    DWORD PTR [esp+0x38],0x47800880
  47a2c3:	47 
  47a2c4:	e8 31 6e f8 ff       	call   0x4010fa
  47a2c9:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
  47a2cd:	83 c4 0c             	add    esp,0xc
  47a2d0:	5f                   	pop    edi
  47a2d1:	5e                   	pop    esi
  47a2d2:	5d                   	pop    ebp
  47a2d3:	5b                   	pop    ebx
  47a2d4:	83 c4 10             	add    esp,0x10
  47a2d7:	c3                   	ret
  47a2d8:	8d 0c c5 00 00 00 00 	lea    ecx,[eax*8+0x0]
  47a2df:	2b                   	.byte 0x2b
