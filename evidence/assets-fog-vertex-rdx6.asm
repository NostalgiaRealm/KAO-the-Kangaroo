
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

10004ef0 <.text+0x3ef0>:
10004ef0:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10004ef5:	50                   	push   eax
10004ef6:	8b 08                	mov    ecx,DWORD PTR [eax]
10004ef8:	ff 51 28             	call   DWORD PTR [ecx+0x28]
10004efb:	85 c0                	test   eax,eax
10004efd:	74 1c                	je     0x10004f1b
10004eff:	8b 15 30 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de130
10004f05:	56                   	push   esi
10004f06:	50                   	push   eax
10004f07:	8d 72 0c             	lea    esi,[edx+0xc]
10004f0a:	e8 e6 c1 ff ff       	call   0x100010f5
10004f0f:	50                   	push   eax
10004f10:	68 f0 e4 01 10       	push   0x1001e4f0
10004f15:	ff 16                	call   DWORD PTR [esi]
10004f17:	83 c4 0c             	add    esp,0xc
10004f1a:	5e                   	pop    esi
10004f1b:	c3                   	ret
10004f1c:	90                   	nop
10004f1d:	90                   	nop
10004f1e:	90                   	nop
10004f1f:	90                   	nop
10004f20:	cc                   	int3
10004f21:	cc                   	int3
10004f22:	cc                   	int3
10004f23:	cc                   	int3
10004f24:	cc                   	int3
10004f25:	cc                   	int3
10004f26:	cc                   	int3
10004f27:	cc                   	int3
10004f28:	cc                   	int3
10004f29:	cc                   	int3
10004f2a:	cc                   	int3
10004f2b:	cc                   	int3
10004f2c:	cc                   	int3
10004f2d:	cc                   	int3
10004f2e:	cc                   	int3
10004f2f:	cc                   	int3
10004f30:	55                   	push   ebp
10004f31:	8b ec                	mov    ebp,esp
10004f33:	83 ec 2c             	sub    esp,0x2c
10004f36:	a1 68 e1 0d 10       	mov    eax,ds:0x100de168
10004f3b:	56                   	push   esi
10004f3c:	85 c0                	test   eax,eax
10004f3e:	0f 85 09 02 00 00    	jne    0x1000514d
10004f44:	53                   	push   ebx
10004f45:	8b 5d 0c             	mov    ebx,DWORD PTR [ebp+0xc]
10004f48:	85 db                	test   ebx,ebx
10004f4a:	0f 8e a5 01 00 00    	jle    0x100050f5
10004f50:	8b 45 08             	mov    eax,DWORD PTR [ebp+0x8]
10004f53:	ba 94 e1 0d 10       	mov    edx,0x100de194
10004f58:	57                   	push   edi
10004f59:	be 90 e1 0d 10       	mov    esi,0x100de190
10004f5e:	8b fa                	mov    edi,edx
10004f60:	2b f0                	sub    esi,eax
10004f62:	8d 48 18             	lea    ecx,[eax+0x18]
10004f65:	2b f8                	sub    edi,eax
10004f67:	89 5d f8             	mov    DWORD PTR [ebp-0x8],ebx
10004f6a:	8b 41 e8             	mov    eax,DWORD PTR [ecx-0x18]
10004f6d:	89 42 fc             	mov    DWORD PTR [edx-0x4],eax
10004f70:	8b 41 ec             	mov    eax,DWORD PTR [ecx-0x14]
10004f73:	89 02                	mov    DWORD PTR [edx],eax
10004f75:	d9 41 f4             	fld    DWORD PTR [ecx-0xc]
10004f78:	dc 0d 60 80 01 10    	fmul   QWORD PTR ds:0x10018060
10004f7e:	d8 05 40 e1 0d 10    	fadd   DWORD PTR ds:0x100de140
10004f84:	d9 52 04             	fst    DWORD PTR [edx+0x4]
10004f87:	d9 5a 08             	fstp   DWORD PTR [edx+0x8]
10004f8a:	8b 41 f8             	mov    eax,DWORD PTR [ecx-0x8]
10004f8d:	89 04 0e             	mov    DWORD PTR [esi+ecx*1],eax
10004f90:	8b 41 fc             	mov    eax,DWORD PTR [ecx-0x4]
10004f93:	89 04 0f             	mov    DWORD PTR [edi+ecx*1],eax
10004f96:	8b 01                	mov    eax,DWORD PTR [ecx]
10004f98:	89 42 0c             	mov    DWORD PTR [edx+0xc],eax
10004f9b:	8b 41 f0             	mov    eax,DWORD PTR [ecx-0x10]
10004f9e:	89 45 08             	mov    DWORD PTR [ebp+0x8],eax
10004fa1:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
10004fa6:	85 c0                	test   eax,eax
10004fa8:	74 4c                	je     0x10004ff6
10004faa:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
10004fad:	d8 1d 94 e9 0d 10    	fcomp  DWORD PTR ds:0x100de994
10004fb3:	df e0                	fnstsw ax
10004fb5:	f6 c4 01             	test   ah,0x1
10004fb8:	75 3c                	jne    0x10004ff6
10004fba:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
10004fbd:	d8 1d 68 e4 01 10    	fcomp  DWORD PTR ds:0x1001e468
10004fc3:	df e0                	fnstsw ax
10004fc5:	f6 c4 41             	test   ah,0x41
10004fc8:	75 04                	jne    0x10004fce
10004fca:	33 c0                	xor    eax,eax
10004fcc:	eb 2d                	jmp    0x10004ffb
10004fce:	d9 45 08             	fld    DWORD PTR [ebp+0x8]
10004fd1:	d8 25 94 e9 0d 10    	fsub   DWORD PTR ds:0x100de994
10004fd7:	d8 0d 90 e9 0d 10    	fmul   DWORD PTR ds:0x100de990
10004fdd:	d9 5d fc             	fstp   DWORD PTR [ebp-0x4]
10004fe0:	d9 45 fc             	fld    DWORD PTR [ebp-0x4]
10004fe3:	db 1d b8 ee 0d 10    	fistp  DWORD PTR ds:0x100deeb8
10004fe9:	b8 ff 00 00 00       	mov    eax,0xff
10004fee:	2b 05 b8 ee 0d 10    	sub    eax,DWORD PTR ds:0x100deeb8
10004ff4:	eb 05                	jmp    0x10004ffb
10004ff6:	b8 ff 00 00 00       	mov    eax,0xff
10004ffb:	83 3d 58 e1 0d 10 01 	cmp    DWORD PTR ds:0x100de158,0x1
10005002:	0f 85 d3 00 00 00    	jne    0x100050db
10005008:	8b 01                	mov    eax,DWORD PTR [ecx]
1000500a:	8b d8                	mov    ebx,eax
1000500c:	c1 eb 18             	shr    ebx,0x18
1000500f:	89 5d fc             	mov    DWORD PTR [ebp-0x4],ebx
10005012:	db 45 fc             	fild   DWORD PTR [ebp-0x4]
10005015:	c1 e8 10             	shr    eax,0x10
10005018:	25 ff 00 00 00       	and    eax,0xff
1000501d:	dc 0d 50 80 01 10    	fmul   QWORD PTR ds:0x10018050
10005023:	89 45 e4             	mov    DWORD PTR [ebp-0x1c],eax
10005026:	33 c0                	xor    eax,eax
10005028:	89 45 e8             	mov    DWORD PTR [ebp-0x18],eax
1000502b:	d9 5d fc             	fstp   DWORD PTR [ebp-0x4]
1000502e:	df 6d e4             	fild   QWORD PTR [ebp-0x1c]
10005031:	d8 4d fc             	fmul   DWORD PTR [ebp-0x4]
10005034:	d9 5d f4             	fstp   DWORD PTR [ebp-0xc]
10005037:	d9 45 f4             	fld    DWORD PTR [ebp-0xc]
1000503a:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
10005040:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
10005046:	8a 1d c8 ee 0d 10    	mov    bl,BYTE PTR ds:0x100deec8
1000504c:	89 45 e0             	mov    DWORD PTR [ebp-0x20],eax
1000504f:	88 5d f0             	mov    BYTE PTR [ebp-0x10],bl
10005052:	8b 19                	mov    ebx,DWORD PTR [ecx]
10005054:	c1 eb 08             	shr    ebx,0x8
10005057:	81 e3 ff 00 00 00    	and    ebx,0xff
1000505d:	89 5d dc             	mov    DWORD PTR [ebp-0x24],ebx
10005060:	df 6d dc             	fild   QWORD PTR [ebp-0x24]
10005063:	d8 4d fc             	fmul   DWORD PTR [ebp-0x4]
10005066:	d9 5d f4             	fstp   DWORD PTR [ebp-0xc]
10005069:	d9 45 f4             	fld    DWORD PTR [ebp-0xc]
1000506c:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
10005072:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
10005078:	8a 1d c8 ee 0d 10    	mov    bl,BYTE PTR ds:0x100deec8
1000507e:	89 45 d8             	mov    DWORD PTR [ebp-0x28],eax
10005081:	88 5d ec             	mov    BYTE PTR [ebp-0x14],bl
10005084:	8b 19                	mov    ebx,DWORD PTR [ecx]
10005086:	81 e3 ff 00 00 00    	and    ebx,0xff
1000508c:	89 5d d4             	mov    DWORD PTR [ebp-0x2c],ebx
1000508f:	df 6d d4             	fild   QWORD PTR [ebp-0x2c]
10005092:	d8 4d fc             	fmul   DWORD PTR [ebp-0x4]
10005095:	d9 5d f4             	fstp   DWORD PTR [ebp-0xc]
10005098:	d9 45 f4             	fld    DWORD PTR [ebp-0xc]
1000509b:	d8 25 30 e5 01 10    	fsub   DWORD PTR ds:0x1001e530
100050a1:	db 1d c8 ee 0d 10    	fistp  DWORD PTR ds:0x100deec8
100050a7:	8b 45 f0             	mov    eax,DWORD PTR [ebp-0x10]
100050aa:	8b 5d ec             	mov    ebx,DWORD PTR [ebp-0x14]
100050ad:	25 ff 00 00 00       	and    eax,0xff
100050b2:	81 e3 ff 00 00 00    	and    ebx,0xff
100050b8:	0d 00 ff ff ff       	or     eax,0xffffff00
100050bd:	c1 e0 08             	shl    eax,0x8
100050c0:	0b c3                	or     eax,ebx
100050c2:	8b 1d c8 ee 0d 10    	mov    ebx,DWORD PTR ds:0x100deec8
100050c8:	c1 e0 08             	shl    eax,0x8
100050cb:	81 e3 ff 00 00 00    	and    ebx,0xff
100050d1:	0b c3                	or     eax,ebx
100050d3:	8b 5d 0c             	mov    ebx,DWORD PTR [ebp+0xc]
100050d6:	89 42 0c             	mov    DWORD PTR [edx+0xc],eax
100050d9:	eb 06                	jmp    0x100050e1
100050db:	c1 e0 18             	shl    eax,0x18
100050de:	89 42 10             	mov    DWORD PTR [edx+0x10],eax
100050e1:	8b 45 f8             	mov    eax,DWORD PTR [ebp-0x8]
100050e4:	83 c2 20             	add    edx,0x20
100050e7:	83 c1 20             	add    ecx,0x20
100050ea:	48                   	dec    eax
100050eb:	89 45 f8             	mov    DWORD PTR [ebp-0x8],eax
100050ee:	0f 85 76 fe ff ff    	jne    0x10004f6a
100050f4:	5f                   	pop    edi
100050f5:	8b 0d 74 e1 0d 10    	mov    ecx,DWORD PTR ds:0x100de174
100050fb:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005100:	8d 54 19 ff          	lea    edx,[ecx+ebx*1-0x1]
10005104:	89 15 74 e1 0d 10    	mov    DWORD PTR ds:0x100de174,edx
1000510a:	8b 15 5c e1 0d 10    	mov    edx,DWORD PTR ds:0x100de15c
10005110:	f7 da                	neg    edx
10005112:	1b d2                	sbb    edx,edx
10005114:	8b 08                	mov    ecx,DWORD PTR [eax]
10005116:	83 e2 04             	and    edx,0x4
10005119:	83 ca 18             	or     edx,0x18
1000511c:	52                   	push   edx
1000511d:	53                   	push   ebx
1000511e:	68                   	.byte 0x68
1000511f:	90                   	nop
