
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047cd00 <.text+0x7bd00>:
  47cd00:	55                   	push   ebp
  47cd01:	56                   	push   esi
  47cd02:	8b 74 24 0c          	mov    esi,DWORD PTR [esp+0xc]
  47cd06:	57                   	push   edi
  47cd07:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
  47cd0b:	33 ed                	xor    ebp,ebp
  47cd0d:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  47cd10:	f6 47 48 01          	test   BYTE PTR [edi+0x48],0x1
  47cd14:	74 46                	je     0x47cd5c
  47cd16:	e8 ab 4a f8 ff       	call   0x4017c6
  47cd1b:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  47cd1e:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  47cd21:	d8 c9                	fmul   st,st(1)
  47cd23:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  47cd26:	d9 1e                	fstp   DWORD PTR [esi]
  47cd28:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  47cd2b:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  47cd2e:	d8 c9                	fmul   st,st(1)
  47cd30:	d8 47 10             	fadd   DWORD PTR [edi+0x10]
  47cd33:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  47cd36:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  47cd39:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  47cd3c:	d8 c9                	fmul   st,st(1)
  47cd3e:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  47cd41:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47cd44:	dd d8                	fstp   st(0)
  47cd46:	e8 7b 4a f8 ff       	call   0x4017c6
  47cd4b:	dc 05 70 71 4c 00    	fadd   QWORD PTR ds:0x4c7170
  47cd51:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  47cd54:	8b 47 10             	mov    eax,DWORD PTR [edi+0x10]
  47cd57:	89 46 04             	mov    DWORD PTR [esi+0x4],eax
  47cd5a:	eb 4b                	jmp    0x47cda7
  47cd5c:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  47cd5f:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  47cd62:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  47cd66:	e8 5b 4a f8 ff       	call   0x4017c6
  47cd6b:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  47cd6f:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  47cd72:	d9 1e                	fstp   DWORD PTR [esi]
  47cd74:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  47cd77:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  47cd7a:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  47cd7d:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  47cd80:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  47cd84:	e8 3d 4a f8 ff       	call   0x4017c6
  47cd89:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  47cd8d:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  47cd90:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  47cd93:	e8 2e 4a f8 ff       	call   0x4017c6
  47cd98:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  47cd9e:	dc 05 70 71 4c 00    	fadd   QWORD PTR ds:0x4c7170
  47cda4:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  47cda7:	89 6e 0c             	mov    DWORD PTR [esi+0xc],ebp
  47cdaa:	e8 17 4a f8 ff       	call   0x4017c6
  47cdaf:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  47cdb5:	89 6e 14             	mov    DWORD PTR [esi+0x14],ebp
  47cdb8:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  47cdbb:	89 6e 1c             	mov    DWORD PTR [esi+0x1c],ebp
  47cdbe:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  47cdc1:	dc 05 b8 73 4c 00    	fadd   QWORD PTR ds:0x4c73b8
  47cdc7:	dc c0                	fadd   st(0),st
  47cdc9:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  47cdcc:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  47cdcf:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  47cdd2:	d9 e1                	fabs
  47cdd4:	dc 1d 20 70 4c 00    	fcomp  QWORD PTR ds:0x4c7020
  47cdda:	df e0                	fnstsw ax
  47cddc:	f6 c4 01             	test   ah,0x1
  47cddf:	74 0d                	je     0x47cdee
  47cde1:	68 08 e0 4d 00       	push   0x4de008
  47cde6:	e8 f9 53 f8 ff       	call   0x4021e4
  47cdeb:	83 c4 04             	add    esp,0x4
  47cdee:	e8 d3 49 f8 ff       	call   0x4017c6
  47cdf3:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  47cdf9:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  47cdfc:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  47cdff:	d9 e1                	fabs
  47ce01:	d8 76 10             	fdiv   DWORD PTR [esi+0x10]
  47ce04:	d9 c9                	fxch   st(1)
  47ce06:	de c1                	faddp  st(1),st
  47ce08:	e8 33 62 03 00       	call   0x4b3040
  47ce0d:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  47ce10:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47ce13:	8b 57 44             	mov    edx,DWORD PTR [edi+0x44]
  47ce16:	83 f8 ff             	cmp    eax,0xffffffff
  47ce19:	89 56 44             	mov    DWORD PTR [esi+0x44],edx
  47ce1c:	89 6e 40             	mov    DWORD PTR [esi+0x40],ebp
  47ce1f:	75 26                	jne    0x47ce47
  47ce21:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47ce28:	a1 00 cc 58 00       	mov    eax,ds:0x58cc00
  47ce2d:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  47ce30:	50                   	push   eax
  47ce31:	51                   	push   ecx
  47ce32:	e8 46 5b f8 ff       	call   0x40297d
  47ce37:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47ce3a:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  47ce3d:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  47ce40:	83 c4 08             	add    esp,0x8
  47ce43:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  47ce47:	5f                   	pop    edi
  47ce48:	5e                   	pop    esi
  47ce49:	5d                   	pop    ebp
  47ce4a:	c3                   	ret
  47ce4b:	90                   	nop
  47ce4c:	90                   	nop
  47ce4d:	90                   	nop
  47ce4e:	90                   	nop
  47ce4f:	90                   	nop
  47ce50:	cc                   	int3
  47ce51:	cc                   	int3
  47ce52:	cc                   	int3
  47ce53:	cc                   	int3
  47ce54:	cc                   	int3
  47ce55:	cc                   	int3
  47ce56:	cc                   	int3
  47ce57:	cc                   	int3
  47ce58:	cc                   	int3
  47ce59:	cc                   	int3
  47ce5a:	cc                   	int3
  47ce5b:	cc                   	int3
  47ce5c:	cc                   	int3
  47ce5d:	cc                   	int3
  47ce5e:	cc                   	int3
  47ce5f:	cc                   	int3
  47ce60:	cc                   	int3
  47ce61:	cc                   	int3
  47ce62:	cc                   	int3
  47ce63:	cc                   	int3
  47ce64:	cc                   	int3
  47ce65:	cc                   	int3
  47ce66:	cc                   	int3
  47ce67:	cc                   	int3
  47ce68:	cc                   	int3
  47ce69:	cc                   	int3
  47ce6a:	cc                   	int3
  47ce6b:	cc                   	int3
  47ce6c:	cc                   	int3
  47ce6d:	cc                   	int3
  47ce6e:	cc                   	int3
  47ce6f:	cc                   	int3
  47ce70:	cc                   	int3
  47ce71:	cc                   	int3
  47ce72:	cc                   	int3
  47ce73:	cc                   	int3
  47ce74:	cc                   	int3
  47ce75:	cc                   	int3
  47ce76:	cc                   	int3
  47ce77:	cc                   	int3
  47ce78:	cc                   	int3
  47ce79:	cc                   	int3
  47ce7a:	cc                   	int3
  47ce7b:	cc                   	int3
  47ce7c:	cc                   	int3
  47ce7d:	cc                   	int3
  47ce7e:	cc                   	int3
  47ce7f:	cc                   	int3
  47ce80:	cc                   	int3
  47ce81:	cc                   	int3
  47ce82:	cc                   	int3
  47ce83:	cc                   	int3
  47ce84:	cc                   	int3
  47ce85:	cc                   	int3
  47ce86:	cc                   	int3
  47ce87:	cc                   	int3
  47ce88:	cc                   	int3
  47ce89:	cc                   	int3
  47ce8a:	cc                   	int3
  47ce8b:	cc                   	int3
  47ce8c:	cc                   	int3
  47ce8d:	cc                   	int3
  47ce8e:	cc                   	int3
  47ce8f:	cc                   	int3
  47ce90:	cc                   	int3
  47ce91:	cc                   	int3
  47ce92:	cc                   	int3
  47ce93:	cc                   	int3
  47ce94:	cc                   	int3
  47ce95:	cc                   	int3
  47ce96:	cc                   	int3
  47ce97:	cc                   	int3
  47ce98:	cc                   	int3
  47ce99:	cc                   	int3
  47ce9a:	cc                   	int3
  47ce9b:	cc                   	int3
  47ce9c:	cc                   	int3
  47ce9d:	cc                   	int3
  47ce9e:	cc                   	int3
  47ce9f:	cc                   	int3
  47cea0:	cc                   	int3
  47cea1:	cc                   	int3
  47cea2:	cc                   	int3
  47cea3:	cc                   	int3
  47cea4:	cc                   	int3
  47cea5:	cc                   	int3
  47cea6:	cc                   	int3
  47cea7:	cc                   	int3
  47cea8:	cc                   	int3
  47cea9:	cc                   	int3
  47ceaa:	cc                   	int3
  47ceab:	cc                   	int3
  47ceac:	cc                   	int3
  47cead:	cc                   	int3
  47ceae:	cc                   	int3
  47ceaf:	cc                   	int3
  47ceb0:	83 ec 2c             	sub    esp,0x2c
  47ceb3:	53                   	push   ebx
  47ceb4:	56                   	push   esi
  47ceb5:	8b 74 24 38          	mov    esi,DWORD PTR [esp+0x38]
  47ceb9:	57                   	push   edi
  47ceba:	8b 06                	mov    eax,DWORD PTR [esi]
  47cebc:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  47cebf:	3b c1                	cmp    eax,ecx
  47cec1:	7d 37                	jge    0x47cefa
  47cec3:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47cec9:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  47cecf:	3b ca                	cmp    ecx,edx
  47ced1:	7e 27                	jle    0x47cefa
  47ced3:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  47ced6:	8d 04 40             	lea    eax,[eax+eax*2]
  47ced9:	c1 e0 05             	shl    eax,0x5
  47cedc:	8d 56 1c             	lea    edx,[esi+0x1c]
  47cedf:	03 c7                	add    eax,edi
  47cee1:	52                   	push   edx
  47cee2:	50                   	push   eax
  47cee3:	e8 33 58 f8 ff       	call   0x40271b
  47cee8:	8b 06                	mov    eax,DWORD PTR [esi]
  47ceea:	83 c4 08             	add    esp,0x8
  47ceed:	40                   	inc    eax
  47ceee:	c7 86 94 00 00 00 00 	mov    DWORD PTR [esi+0x94],0x0
  47cef5:	00 00 00 
  47cef8:	89 06                	mov    DWORD PTR [esi],eax
  47cefa:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  47cf00:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  47cf06:	8b 06                	mov    eax,DWORD PTR [esi]
  47cf08:	42                   	inc    edx
  47cf09:	33 db                	xor    ebx,ebx
  47cf0b:	41                   	inc    ecx
  47cf0c:	3b c3                	cmp    eax,ebx
  47cf0e:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  47cf14:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  47cf1a:	89 5c 24 0c          	mov    DWORD PTR [esp+0xc],ebx
  47cf1e:	0f 86 71 02 00 00    	jbe    0x47d195
  47cf24:	55                   	push   ebp
  47cf25:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  47cf29:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  47cf2c:	8b c3                	mov    eax,ebx
  47cf2e:	03 c7                	add    eax,edi
  47cf30:	d9 00                	fld    DWORD PTR [eax]
  47cf32:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  47cf35:	d9 18                	fstp   DWORD PTR [eax]
  47cf37:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47cf3a:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47cf3d:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47cf40:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47cf43:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47cf46:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47cf49:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47cf4c:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47cf4f:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47cf52:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47cf55:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47cf58:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47cf5b:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47cf5e:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47cf61:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47cf64:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  47cf67:	42                   	inc    edx
  47cf68:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  47cf6b:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47cf6e:	8b 54 0b 48          	mov    edx,DWORD PTR [ebx+ecx*1+0x48]
  47cf72:	8d 04 0b             	lea    eax,[ebx+ecx*1]
  47cf75:	8b 4c 0b 4c          	mov    ecx,DWORD PTR [ebx+ecx*1+0x4c]
  47cf79:	3b d1                	cmp    edx,ecx
  47cf7b:	7e 0d                	jle    0x47cf8a
  47cf7d:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  47cf80:	51                   	push   ecx
  47cf81:	50                   	push   eax
  47cf82:	e8 94 57 f8 ff       	call   0x40271b
  47cf87:	83 c4 08             	add    esp,0x8
  47cf8a:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47cf8d:	d9 44 13 40          	fld    DWORD PTR [ebx+edx*1+0x40]
  47cf91:	8d 0c 13             	lea    ecx,[ebx+edx*1]
  47cf94:	dc 1d 30 72 4c 00    	fcomp  QWORD PTR ds:0x4c7230
  47cf9a:	8b c1                	mov    eax,ecx
  47cf9c:	8b 28                	mov    ebp,DWORD PTR [eax]
  47cf9e:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  47cfa1:	89 54 24 34          	mov    DWORD PTR [esp+0x34],edx
  47cfa5:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47cfa8:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
  47cfac:	df e0                	fnstsw ax
  47cfae:	f6 c4 01             	test   ah,0x1
  47cfb1:	75 09                	jne    0x47cfbc
  47cfb3:	c7 41 40 00 00 80 3f 	mov    DWORD PTR [ecx+0x40],0x3f800000
  47cfba:	eb 0c                	jmp    0x47cfc8
  47cfbc:	d9 41 40             	fld    DWORD PTR [ecx+0x40]
  47cfbf:	dc 05 90 72 4c 00    	fadd   QWORD PTR ds:0x4c7290
  47cfc5:	d9 59 40             	fstp   DWORD PTR [ecx+0x40]
  47cfc8:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47cfcb:	33 d2                	xor    edx,edx
  47cfcd:	8b 44 0b 48          	mov    eax,DWORD PTR [ebx+ecx*1+0x48]
  47cfd1:	8d 3c 0b             	lea    edi,[ebx+ecx*1]
  47cfd4:	89 44 24 40          	mov    DWORD PTR [esp+0x40],eax
  47cfd8:	8b 4e 64             	mov    ecx,DWORD PTR [esi+0x64]
  47cfdb:	db 44 24 40          	fild   DWORD PTR [esp+0x40]
  47cfdf:	db 47 4c             	fild   DWORD PTR [edi+0x4c]
  47cfe2:	3b ca                	cmp    ecx,edx
  47cfe4:	d8 f9                	fdivr  st,st(1)
  47cfe6:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47cfec:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47cff2:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  47cff6:	75 6e                	jne    0x47d066
  47cff8:	8b 4e 5c             	mov    ecx,DWORD PTR [esi+0x5c]
  47cffb:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  47cfff:	d9 47 3c             	fld    DWORD PTR [edi+0x3c]
  47d002:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  47d008:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  47d00c:	33 c9                	xor    ecx,ecx
  47d00e:	8a e8                	mov    ch,al
  47d010:	8b 47 54             	mov    eax,DWORD PTR [edi+0x54]
  47d013:	de c1                	faddp  st(1),st
  47d015:	da 4c 24 20          	fimul  DWORD PTR [esp+0x20]
  47d019:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  47d01f:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  47d023:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  47d027:	8d 78 0c             	lea    edi,[eax+0xc]
  47d02a:	0f 94 c2             	sete   dl
  47d02d:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  47d031:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  47d034:	80 e2 01             	and    dl,0x1
  47d037:	89 2f                	mov    DWORD PTR [edi],ebp
  47d039:	8b 6c 24 34          	mov    ebp,DWORD PTR [esp+0x34]
  47d03d:	80 e1 ef             	and    cl,0xef
  47d040:	dc 0d 80 71 4c 00    	fmul   QWORD PTR ds:0x4c7180
  47d046:	c0 e2 04             	shl    dl,0x4
  47d049:	0a d1                	or     dl,cl
  47d04b:	89 6f 04             	mov    DWORD PTR [edi+0x4],ebp
  47d04e:	8b 6c 24 38          	mov    ebp,DWORD PTR [esp+0x38]
  47d052:	80 ca 0c             	or     dl,0xc
  47d055:	dc 05 b0 72 4c 00    	fadd   QWORD PTR ds:0x4c72b0
  47d05b:	89 6f 08             	mov    DWORD PTR [edi+0x8],ebp
  47d05e:	88 50 3f             	mov    BYTE PTR [eax+0x3f],dl
  47d061:	e9 e0 00 00 00       	jmp    0x47d146
  47d066:	dd d8                	fstp   st(0)
  47d068:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  47d06c:	dc 0d b8 79 4c 00    	fmul   QWORD PTR ds:0x4c79b8
  47d072:	8b 4e 5c             	mov    ecx,DWORD PTR [esi+0x5c]
  47d075:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  47d079:	89 4c 24 28          	mov    DWORD PTR [esp+0x28],ecx
  47d07d:	25 ff 03 00 00       	and    eax,0x3ff
  47d082:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47d088:	d9 47 3c             	fld    DWORD PTR [edi+0x3c]
  47d08b:	d8 0d 18 71 4c 00    	fmul   DWORD PTR ds:0x4c7118
  47d091:	c1 e0 06             	shl    eax,0x6
  47d094:	de c9                	fmulp  st(1),st
  47d096:	8b d8                	mov    ebx,eax
  47d098:	dc 05 a8 79 4c 00    	fadd   QWORD PTR ds:0x4c79a8
  47d09e:	df 6c 24 28          	fild   QWORD PTR [esp+0x28]
  47d0a2:	de c9                	fmulp  st(1),st
  47d0a4:	dc 0d 80 71 4c 00    	fmul   QWORD PTR ds:0x4c7180
  47d0aa:	dc 05 a0 72 4c 00    	fadd   QWORD PTR ds:0x4c72a0
  47d0b0:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  47d0b4:	d9 46 3c             	fld    DWORD PTR [esi+0x3c]
  47d0b7:	d8 66 30             	fsub   DWORD PTR [esi+0x30]
  47d0ba:	d9 46 34             	fld    DWORD PTR [esi+0x34]
  47d0bd:	d8 66 28             	fsub   DWORD PTR [esi+0x28]
  47d0c0:	d9 f3                	fpatan
  47d0c2:	dc 0d 98 79 4c 00    	fmul   QWORD PTR ds:0x4c7998
  47d0c8:	dc 2d 98 70 4c 00    	fsubr  QWORD PTR ds:0x4c7098
  47d0ce:	d9 54 24 18          	fst    DWORD PTR [esp+0x18]
  47d0d2:	d8 05 94 79 4c 00    	fadd   DWORD PTR ds:0x4c7994
  47d0d8:	dd 05 98 70 4c 00    	fld    QWORD PTR ds:0x4c7098
  47d0de:	e8 67 60 03 00       	call   0x4b314a
  47d0e3:	dc 0d 90 76 4c 00    	fmul   QWORD PTR ds:0x4c7690
  47d0e9:	e8 52 5f 03 00       	call   0x4b3040
  47d0ee:	8b 4f 54             	mov    ecx,DWORD PTR [edi+0x54]
  47d0f1:	8b 7c 24 34          	mov    edi,DWORD PTR [esp+0x34]
  47d0f5:	25 ff ff 00 00       	and    eax,0xffff
  47d0fa:	81 fb 00 00 ff ff    	cmp    ebx,0xffff0000
  47d100:	8d 51 0c             	lea    edx,[ecx+0xc]
  47d103:	66 89 41 3a          	mov    WORD PTR [ecx+0x3a],ax
  47d107:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  47d10b:	89 2a                	mov    DWORD PTR [edx],ebp
  47d10d:	66 89 59 3c          	mov    WORD PTR [ecx+0x3c],bx
  47d111:	8b 5c 24 14          	mov    ebx,DWORD PTR [esp+0x14]
  47d115:	66 c7 41 38 00 00    	mov    WORD PTR [ecx+0x38],0x0
  47d11b:	89 7a 04             	mov    DWORD PTR [edx+0x4],edi
  47d11e:	8b 7c 24 38          	mov    edi,DWORD PTR [esp+0x38]
  47d122:	89 7a 08             	mov    DWORD PTR [edx+0x8],edi
  47d125:	0f 94 c2             	sete   dl
  47d128:	80 e2 01             	and    dl,0x1
  47d12b:	d0 e2                	shl    dl,1
  47d12d:	3d 00 00 ff ff       	cmp    eax,0xffff0000
  47d132:	0f 94 c0             	sete   al
  47d135:	24 01                	and    al,0x1
  47d137:	0a d0                	or     dl,al
  47d139:	8a 41 3f             	mov    al,BYTE PTR [ecx+0x3f]
  47d13c:	c0 e2 03             	shl    dl,0x3
  47d13f:	24 e3                	and    al,0xe3
  47d141:	0a d0                	or     dl,al
  47d143:	88 51 3f             	mov    BYTE PTR [ecx+0x3f],dl
  47d146:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47d149:	8b 44 0b 54          	mov    eax,DWORD PTR [ebx+ecx*1+0x54]
  47d14d:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  47d150:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  47d153:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47d156:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  47d15a:	d8 4c 13 40          	fmul   DWORD PTR [ebx+edx*1+0x40]
  47d15e:	8d 3c 13             	lea    edi,[ebx+edx*1]
  47d161:	e8 da 5e 03 00       	call   0x4b3040
  47d166:	8b 4f 44             	mov    ecx,DWORD PTR [edi+0x44]
  47d169:	8b 57 54             	mov    edx,DWORD PTR [edi+0x54]
  47d16c:	c1 e0 18             	shl    eax,0x18
  47d16f:	81 e1 ff ff ff 00    	and    ecx,0xffffff
  47d175:	83 c3 60             	add    ebx,0x60
  47d178:	0b c1                	or     eax,ecx
  47d17a:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  47d17e:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  47d181:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  47d185:	8b 0e                	mov    ecx,DWORD PTR [esi]
  47d187:	40                   	inc    eax
  47d188:	3b c1                	cmp    eax,ecx
  47d18a:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  47d18e:	0f 82 95 fd ff ff    	jb     0x47cf29
  47d194:	5d                   	pop    ebp
  47d195:	5f                   	pop    edi
  47d196:	5e                   	pop    esi
  47d197:	5b                   	pop    ebx
  47d198:	83 c4 2c             	add    esp,0x2c
  47d19b:	c3                   	ret
  47d19c:	90                   	nop
  47d19d:	90                   	nop
  47d19e:	90                   	nop
  47d19f:	90                   	nop
  47d1a0:	cc                   	int3
  47d1a1:	cc                   	int3
  47d1a2:	cc                   	int3
  47d1a3:	cc                   	int3
  47d1a4:	cc                   	int3
  47d1a5:	cc                   	int3
  47d1a6:	cc                   	int3
  47d1a7:	cc                   	int3
  47d1a8:	cc                   	int3
  47d1a9:	cc                   	int3
  47d1aa:	cc                   	int3
  47d1ab:	cc                   	int3
  47d1ac:	cc                   	int3
  47d1ad:	cc                   	int3
  47d1ae:	cc                   	int3
  47d1af:	cc                   	int3
  47d1b0:	cc                   	int3
  47d1b1:	cc                   	int3
  47d1b2:	cc                   	int3
  47d1b3:	cc                   	int3
  47d1b4:	cc                   	int3
  47d1b5:	cc                   	int3
  47d1b6:	cc                   	int3
  47d1b7:	cc                   	int3
  47d1b8:	cc                   	int3
  47d1b9:	cc                   	int3
  47d1ba:	cc                   	int3
  47d1bb:	cc                   	int3
  47d1bc:	cc                   	int3
  47d1bd:	cc                   	int3
  47d1be:	cc                   	int3
  47d1bf:	cc                   	int3
  47d1c0:	cc                   	int3
  47d1c1:	cc                   	int3
  47d1c2:	cc                   	int3
  47d1c3:	cc                   	int3
  47d1c4:	cc                   	int3
  47d1c5:	cc                   	int3
  47d1c6:	cc                   	int3
  47d1c7:	cc                   	int3
  47d1c8:	cc                   	int3
  47d1c9:	cc                   	int3
  47d1ca:	cc                   	int3
  47d1cb:	cc                   	int3
  47d1cc:	cc                   	int3
  47d1cd:	cc                   	int3
  47d1ce:	cc                   	int3
  47d1cf:	cc                   	int3
  47d1d0:	cc                   	int3
  47d1d1:	cc                   	int3
  47d1d2:	cc                   	int3
  47d1d3:	cc                   	int3
  47d1d4:	cc                   	int3
  47d1d5:	cc                   	int3
  47d1d6:	cc                   	int3
  47d1d7:	cc                   	int3
  47d1d8:	cc                   	int3
  47d1d9:	cc                   	int3
  47d1da:	cc                   	int3
  47d1db:	cc                   	int3
  47d1dc:	cc                   	int3
  47d1dd:	cc                   	int3
  47d1de:	cc                   	int3
  47d1df:	cc                   	int3
  47d1e0:	cc                   	int3
  47d1e1:	cc                   	int3
  47d1e2:	cc                   	int3
  47d1e3:	cc                   	int3
  47d1e4:	cc                   	int3
  47d1e5:	cc                   	int3
  47d1e6:	cc                   	int3
  47d1e7:	cc                   	int3
  47d1e8:	cc                   	int3
  47d1e9:	cc                   	int3
  47d1ea:	cc                   	int3
  47d1eb:	cc                   	int3
  47d1ec:	cc                   	int3
  47d1ed:	cc                   	int3
  47d1ee:	cc                   	int3
  47d1ef:	cc                   	int3
  47d1f0:	cc                   	int3
  47d1f1:	cc                   	int3
  47d1f2:	cc                   	int3
  47d1f3:	cc                   	int3
  47d1f4:	cc                   	int3
  47d1f5:	cc                   	int3
  47d1f6:	cc                   	int3
  47d1f7:	cc                   	int3
  47d1f8:	cc                   	int3
  47d1f9:	cc                   	int3
  47d1fa:	cc                   	int3
  47d1fb:	cc                   	int3
  47d1fc:	cc                   	int3
  47d1fd:	cc                   	int3
  47d1fe:	cc                   	int3
  47d1ff:	cc                   	int3
  47d200:	cc                   	int3
  47d201:	cc                   	int3
  47d202:	cc                   	int3
  47d203:	cc                   	int3
  47d204:	cc                   	int3
  47d205:	cc                   	int3
  47d206:	cc                   	int3
  47d207:	cc                   	int3
  47d208:	cc                   	int3
  47d209:	cc                   	int3
  47d20a:	cc                   	int3
  47d20b:	cc                   	int3
  47d20c:	cc                   	int3
  47d20d:	cc                   	int3
  47d20e:	cc                   	int3
  47d20f:	cc                   	int3
  47d210:	cc                   	int3
  47d211:	cc                   	int3
  47d212:	cc                   	int3
  47d213:	cc                   	int3
  47d214:	cc                   	int3
  47d215:	cc                   	int3
  47d216:	cc                   	int3
  47d217:	cc                   	int3
  47d218:	cc                   	int3
  47d219:	cc                   	int3
  47d21a:	cc                   	int3
  47d21b:	cc                   	int3
  47d21c:	cc                   	int3
  47d21d:	cc                   	int3
  47d21e:	cc                   	int3
  47d21f:	cc                   	int3
  47d220:	cc                   	int3
  47d221:	cc                   	int3
  47d222:	cc                   	int3
  47d223:	cc                   	int3
  47d224:	cc                   	int3
  47d225:	cc                   	int3
  47d226:	cc                   	int3
  47d227:	cc                   	int3
  47d228:	cc                   	int3
  47d229:	cc                   	int3
  47d22a:	cc                   	int3
  47d22b:	cc                   	int3
  47d22c:	cc                   	int3
  47d22d:	cc                   	int3
  47d22e:	cc                   	int3
  47d22f:	cc                   	int3
  47d230:	cc                   	int3
  47d231:	cc                   	int3
  47d232:	cc                   	int3
  47d233:	cc                   	int3
  47d234:	cc                   	int3
  47d235:	cc                   	int3
  47d236:	cc                   	int3
  47d237:	cc                   	int3
  47d238:	cc                   	int3
  47d239:	cc                   	int3
  47d23a:	cc                   	int3
  47d23b:	cc                   	int3
  47d23c:	cc                   	int3
  47d23d:	cc                   	int3
  47d23e:	cc                   	int3
  47d23f:	cc                   	int3
  47d240:	cc                   	int3
  47d241:	cc                   	int3
  47d242:	cc                   	int3
  47d243:	cc                   	int3
  47d244:	cc                   	int3
  47d245:	cc                   	int3
  47d246:	cc                   	int3
  47d247:	cc                   	int3
  47d248:	cc                   	int3
  47d249:	cc                   	int3
  47d24a:	cc                   	int3
  47d24b:	cc                   	int3
  47d24c:	cc                   	int3
  47d24d:	cc                   	int3
  47d24e:	cc                   	int3
  47d24f:	cc                   	int3
  47d250:	cc                   	int3
  47d251:	cc                   	int3
  47d252:	cc                   	int3
  47d253:	cc                   	int3
  47d254:	cc                   	int3
  47d255:	cc                   	int3
  47d256:	cc                   	int3
  47d257:	cc                   	int3
  47d258:	cc                   	int3
  47d259:	cc                   	int3
  47d25a:	cc                   	int3
  47d25b:	cc                   	int3
  47d25c:	cc                   	int3
  47d25d:	cc                   	int3
  47d25e:	cc                   	int3
  47d25f:	cc                   	int3
