
.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0044fc00 <.text+0x4ec00>:
  44fc00:	83 ec 10             	sub    esp,0x10
  44fc03:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  44fc07:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  44fc0b:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]
  44fc0f:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
  44fc13:	56                   	push   esi
  44fc14:	8b 74 24 20          	mov    esi,DWORD PTR [esp+0x20]
  44fc18:	d9 c0                	fld    st(0)
  44fc1a:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  44fc1e:	8d 46 04             	lea    eax,[esi+0x4]
  44fc21:	2b ce                	sub    ecx,esi
  44fc23:	be 03 00 00 00       	mov    esi,0x3
  44fc28:	d9 c0                	fld    st(0)
  44fc2a:	dc c0                	fadd   st(0),st
  44fc2c:	d9 c2                	fld    st(2)
  44fc2e:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  44fc34:	d9 c1                	fld    st(1)
  44fc36:	d8 e1                	fsub   st,st(1)
  44fc38:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  44fc3e:	d9 5c 24 04          	fstp   DWORD PTR [esp+0x4]
  44fc42:	d8 e1                	fsub   st,st(1)
  44fc44:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  44fc48:	dd d8                	fstp   st(0)
  44fc4a:	d9 c0                	fld    st(0)
  44fc4c:	d9 c2                	fld    st(2)
  44fc4e:	dc c0                	fadd   st(0),st
  44fc50:	de e9                	fsubp  st(1),st
  44fc52:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  44fc56:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  44fc5a:	de e1                	fsubrp st(1),st
  44fc5c:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  44fc60:	d8 4c 01 18          	fmul   DWORD PTR [ecx+eax*1+0x18]
  44fc64:	d9 c1                	fld    st(1)
  44fc66:	d8 48 0c             	fmul   DWORD PTR [eax+0xc]
  44fc69:	83 c0 04             	add    eax,0x4
  44fc6c:	83 c2 04             	add    edx,0x4
  44fc6f:	4e                   	dec    esi
  44fc70:	de c1                	faddp  st(1),st
  44fc72:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44fc76:	d8 48 fc             	fmul   DWORD PTR [eax-0x4]
  44fc79:	de c1                	faddp  st(1),st
  44fc7b:	d9 44 24 04          	fld    DWORD PTR [esp+0x4]
  44fc7f:	d8 4c 01 fc          	fmul   DWORD PTR [ecx+eax*1-0x4]
  44fc83:	de c1                	faddp  st(1),st
  44fc85:	d9 5a fc             	fstp   DWORD PTR [edx-0x4]
  44fc88:	75 d2                	jne    0x44fc5c
  44fc8a:	dd d8                	fstp   st(0)
  44fc8c:	5e                   	pop    esi
  44fc8d:	83 c4 10             	add    esp,0x10
  44fc90:	c3                   	ret


.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0044fe20 <.text+0x4ee20>:
  44fe20:	51                   	push   ecx
  44fe21:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  44fe25:	d8 44 24 10          	fadd   DWORD PTR [esp+0x10]
  44fe29:	d9 54 24 00          	fst    DWORD PTR [esp+0x0]
  44fe2d:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  44fe33:	df e0                	fnstsw ax
  44fe35:	f6 c4 40             	test   ah,0x40
  44fe38:	74 06                	je     0x44fe40
  44fe3a:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44fe3e:	59                   	pop    ecx
  44fe3f:	c3                   	ret
  44fe40:	d9 44 24 00          	fld    DWORD PTR [esp+0x0]
  44fe44:	dc 1d 70 70 4c 00    	fcomp  QWORD PTR ds:0x4c7070
  44fe4a:	df e0                	fnstsw ax
  44fe4c:	f6 c4 41             	test   ah,0x41
  44fe4f:	75 18                	jne    0x44fe69
  44fe51:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  44fe55:	d8 74 24 00          	fdiv   DWORD PTR [esp+0x0]
  44fe59:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  44fe5d:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  44fe61:	d8 74 24 00          	fdiv   DWORD PTR [esp+0x0]
  44fe65:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  44fe69:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  44fe6d:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  44fe73:	d8 64 24 10          	fsub   DWORD PTR [esp+0x10]
  44fe77:	dc 3d 70 70 4c 00    	fdivr  QWORD PTR ds:0x4c7070
  44fe7d:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44fe81:	d8 5c 24 0c          	fcomp  DWORD PTR [esp+0xc]
  44fe85:	df e0                	fnstsw ax
  44fe87:	f6 c4 01             	test   ah,0x1
  44fe8a:	74 0e                	je     0x44fe9a
  44fe8c:	d8 74 24 0c          	fdiv   DWORD PTR [esp+0xc]
  44fe90:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  44fe94:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  44fe98:	59                   	pop    ecx
  44fe99:	c3                   	ret
  44fe9a:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44fe9e:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  44fea2:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  44fea8:	de d9                	fcompp
  44feaa:	df e0                	fnstsw ax
  44feac:	f6 c4 41             	test   ah,0x41
  44feaf:	75 0e                	jne    0x44febf
  44feb1:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44feb5:	dc c0                	fadd   st(0),st
  44feb7:	d8 64 24 0c          	fsub   DWORD PTR [esp+0xc]
  44febb:	de c9                	fmulp  st(1),st
  44febd:	59                   	pop    ecx
  44febe:	c3                   	ret
  44febf:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  44fec3:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  44fec9:	d9 c9                	fxch   st(1)
  44fecb:	d8 74 24 10          	fdiv   DWORD PTR [esp+0x10]
  44fecf:	d8 c9                	fmul   st,st(1)
  44fed1:	d8 c9                	fmul   st,st(1)
  44fed3:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  44fed9:	d9 c9                	fxch   st(1)
  44fedb:	dd d8                	fstp   st(0)
  44fedd:	59                   	pop    ecx
  44fede:	c3                   	ret
  44fedf:	90                   	nop
  44fee0:	cc                   	int3
  44fee1:	cc                   	int3
  44fee2:	cc                   	int3
  44fee3:	cc                   	int3
  44fee4:	cc                   	int3
  44fee5:	cc                   	int3
  44fee6:	cc                   	int3
  44fee7:	cc                   	int3
  44fee8:	cc                   	int3
  44fee9:	cc                   	int3
  44feea:	cc                   	int3
  44feeb:	cc                   	int3
  44feec:	cc                   	int3
  44feed:	cc                   	int3
  44feee:	cc                   	int3
  44feef:	cc                   	int3
  44fef0:	cc                   	int3
  44fef1:	cc                   	int3
  44fef2:	cc                   	int3
  44fef3:	cc                   	int3
  44fef4:	cc                   	int3
  44fef5:	cc                   	int3
  44fef6:	cc                   	int3
  44fef7:	cc                   	int3
  44fef8:	cc                   	int3
  44fef9:	cc                   	int3
  44fefa:	cc                   	int3
  44fefb:	cc                   	int3
  44fefc:	cc                   	int3
  44fefd:	cc                   	int3
  44fefe:	cc                   	int3
  44feff:	cc                   	int3
  44ff00:	cc                   	int3
  44ff01:	cc                   	int3
  44ff02:	cc                   	int3
  44ff03:	cc                   	int3
  44ff04:	cc                   	int3
  44ff05:	cc                   	int3
  44ff06:	cc                   	int3
  44ff07:	cc                   	int3
  44ff08:	cc                   	int3
  44ff09:	cc                   	int3
  44ff0a:	cc                   	int3
  44ff0b:	cc                   	int3
  44ff0c:	cc                   	int3
  44ff0d:	cc                   	int3
  44ff0e:	cc                   	int3
  44ff0f:	cc                   	int3
  44ff10:	8b 4c 24 0c          	mov    ecx,DWORD PTR [esp+0xc]
  44ff14:	8b 44 24 08          	mov    eax,DWORD PTR [esp+0x8]
  44ff18:	8b 54 24 04          	mov    edx,DWORD PTR [esp+0x4]
  44ff1c:	d9 41 04             	fld    DWORD PTR [ecx+0x4]
  44ff1f:	d8 60 04             	fsub   DWORD PTR [eax+0x4]
  44ff22:	d9 1a                	fstp   DWORD PTR [edx]
  44ff24:	d9 41 08             	fld    DWORD PTR [ecx+0x8]
  44ff27:	d8 60 08             	fsub   DWORD PTR [eax+0x8]
  44ff2a:	d9 5a 04             	fstp   DWORD PTR [edx+0x4]
  44ff2d:	d9 41 0c             	fld    DWORD PTR [ecx+0xc]
  44ff30:	d8 60 0c             	fsub   DWORD PTR [eax+0xc]
  44ff33:	d9 5a 08             	fstp   DWORD PTR [edx+0x8]
  44ff36:	c3                   	ret
  44ff37:	90                   	nop
  44ff38:	90                   	nop
  44ff39:	90                   	nop
  44ff3a:	90                   	nop
  44ff3b:	90                   	nop
  44ff3c:	90                   	nop
  44ff3d:	90                   	nop
  44ff3e:	90                   	nop
  44ff3f:	90                   	nop
  44ff40:	cc                   	int3
  44ff41:	cc                   	int3
  44ff42:	cc                   	int3
  44ff43:	cc                   	int3
  44ff44:	cc                   	int3
  44ff45:	cc                   	int3
  44ff46:	cc                   	int3
  44ff47:	cc                   	int3
  44ff48:	cc                   	int3
  44ff49:	cc                   	int3
  44ff4a:	cc                   	int3
  44ff4b:	cc                   	int3
  44ff4c:	cc                   	int3
  44ff4d:	cc                   	int3
  44ff4e:	cc                   	int3
  44ff4f:	cc                   	int3


.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0044ff50 <.text+0x4ef50>:
  44ff50:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  44ff54:	83 ec 08             	sub    esp,0x8
  44ff57:	53                   	push   ebx
  44ff58:	8b 5c 24 1c          	mov    ebx,DWORD PTR [esp+0x1c]
  44ff5c:	55                   	push   ebp
  44ff5d:	56                   	push   esi
  44ff5e:	57                   	push   edi
  44ff5f:	8b 7c 24 20          	mov    edi,DWORD PTR [esp+0x20]
  44ff63:	53                   	push   ebx
  44ff64:	6a 3c                	push   0x3c
  44ff66:	50                   	push   eax
  44ff67:	57                   	push   edi
  44ff68:	e8 93 01 00 00       	call   0x450100
  44ff6d:	8d 0c 40             	lea    ecx,[eax+eax*2]
  44ff70:	83 c4 10             	add    esp,0x10
  44ff73:	ba 00 00 00 00       	mov    edx,0x0
  44ff78:	8d 0c 89             	lea    ecx,[ecx+ecx*4]
  44ff7b:	8d 34 8f             	lea    esi,[edi+ecx*4]
  44ff7e:	8b 0c 8f             	mov    ecx,DWORD PTR [edi+ecx*4]
  44ff81:	2b d9                	sub    ebx,ecx
  44ff83:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  44ff87:	75 04                	jne    0x44ff8d
  44ff89:	3b ca                	cmp    ecx,edx
  44ff8b:	74 07                	je     0x44ff94
  44ff8d:	83 7c 24 30 02       	cmp    DWORD PTR [esp+0x30],0x2
  44ff92:	75 1f                	jne    0x44ffb3
  44ff94:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  44ff98:	83 c6 04             	add    esi,0x4
  44ff9b:	5f                   	pop    edi
  44ff9c:	8b 06                	mov    eax,DWORD PTR [esi]
  44ff9e:	89 02                	mov    DWORD PTR [edx],eax
  44ffa0:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  44ffa3:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  44ffa6:	8b 46 08             	mov    eax,DWORD PTR [esi+0x8]
  44ffa9:	5e                   	pop    esi
  44ffaa:	5d                   	pop    ebp
  44ffab:	89 42 08             	mov    DWORD PTR [edx+0x8],eax
  44ffae:	5b                   	pop    ebx
  44ffaf:	83 c4 08             	add    esp,0x8
  44ffb2:	c3                   	ret
  44ffb3:	8b 6c 24 24          	mov    ebp,DWORD PTR [esp+0x24]
  44ffb7:	4d                   	dec    ebp
  44ffb8:	3b c5                	cmp    eax,ebp
  44ffba:	75 35                	jne    0x44fff1
  44ffbc:	39 54 24 38          	cmp    DWORD PTR [esp+0x38],edx
  44ffc0:	74 d2                	je     0x44ff94
  44ffc2:	8b 06                	mov    eax,DWORD PTR [esi]
  44ffc4:	8d 0c 99             	lea    ecx,[ecx+ebx*4]
  44ffc7:	8b 5c 24 34          	mov    ebx,DWORD PTR [esp+0x34]
  44ffcb:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  44ffcf:	8b c8                	mov    ecx,eax
  44ffd1:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  44ffd5:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  44ffd9:	c1 e1 1e             	shl    ecx,0x1e
  44ffdc:	2b c8                	sub    ecx,eax
  44ffde:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  44ffe2:	03 cb                	add    ecx,ebx
  44ffe4:	c1 e1 02             	shl    ecx,0x2
  44ffe7:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  44ffeb:	da 74 24 10          	fidiv  DWORD PTR [esp+0x10]
  44ffef:	eb 2a                	jmp    0x45001b
  44fff1:	8d 44 40 03          	lea    eax,[eax+eax*2+0x3]
  44fff5:	8d 0c 99             	lea    ecx,[ecx+ebx*4]
  44fff8:	8b 1e                	mov    ebx,DWORD PTR [esi]
  44fffa:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  44fffe:	8d 04 80             	lea    eax,[eax+eax*4]
  450001:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  450005:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  450009:	8d 3c 87             	lea    edi,[edi+eax*4]
  45000c:	8b 07                	mov    eax,DWORD PTR [edi]
  45000e:	2b c3                	sub    eax,ebx
  450010:	c1 e0 02             	shl    eax,0x2
  450013:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  450017:	da 74 24 24          	fidiv  DWORD PTR [esp+0x24]
  45001b:	8b 44 24 30          	mov    eax,DWORD PTR [esp+0x30]
  45001f:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  450023:	3b c2                	cmp    eax,edx
  450025:	75 4e                	jne    0x450075
  450027:	8b 4f 34             	mov    ecx,DWORD PTR [edi+0x34]
  45002a:	8b 56 38             	mov    edx,DWORD PTR [esi+0x38]
  45002d:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
  450031:	51                   	push   ecx
  450032:	52                   	push   edx
  450033:	50                   	push   eax
  450034:	e8 e7 fd ff ff       	call   0x44fe20
  450039:	8b 4c 24 28          	mov    ecx,DWORD PTR [esp+0x28]
  45003d:	83 c4 0c             	add    esp,0xc
  450040:	d9 c0                	fld    st(0)
  450042:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  450048:	8d 47 04             	lea    eax,[edi+0x4]
  45004b:	2b f7                	sub    esi,edi
  45004d:	ba 03 00 00 00       	mov    edx,0x3
  450052:	d9 c0                	fld    st(0)
  450054:	d8 0c 06             	fmul   DWORD PTR [esi+eax*1]
  450057:	d9 c2                	fld    st(2)
  450059:	d8 08                	fmul   DWORD PTR [eax]
  45005b:	83 c0 04             	add    eax,0x4
  45005e:	83 c1 04             	add    ecx,0x4
  450061:	4a                   	dec    edx
  450062:	de c1                	faddp  st(1),st
  450064:	d9 59 fc             	fstp   DWORD PTR [ecx-0x4]
  450067:	75 e9                	jne    0x450052
  450069:	5f                   	pop    edi
  45006a:	5e                   	pop    esi
  45006b:	dd d8                	fstp   st(0)
  45006d:	5d                   	pop    ebp
  45006e:	5b                   	pop    ebx
  45006f:	dd d8                	fstp   st(0)
  450071:	83 c4 08             	add    esp,0x8
  450074:	c3                   	ret
  450075:	8b 4c 24 24          	mov    ecx,DWORD PTR [esp+0x24]
  450079:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  45007d:	51                   	push   ecx
  45007e:	57                   	push   edi
  45007f:	56                   	push   esi
  450080:	52                   	push   edx
  450081:	e8 fe 21 fb ff       	call   0x402284
  450086:	83 c4 10             	add    esp,0x10
  450089:	5f                   	pop    edi
  45008a:	5e                   	pop    esi
  45008b:	5d                   	pop    ebp
  45008c:	5b                   	pop    ebx
  45008d:	83 c4 08             	add    esp,0x8
