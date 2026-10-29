
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00468e00 <.text+0x67e00>:
  468e00:	83 ec 2c             	sub    esp,0x2c
  468e03:	53                   	push   ebx
  468e04:	56                   	push   esi
  468e05:	8b 35 c0 61 56 00    	mov    esi,DWORD PTR ds:0x5661c0
  468e0b:	85 f6                	test   esi,esi
  468e0d:	0f 84 90 03 00 00    	je     0x4691a3
  468e13:	a1 d0 aa 4d 00       	mov    eax,ds:0x4daad0
  468e18:	85 c0                	test   eax,eax
  468e1a:	0f 8e 83 03 00 00    	jle    0x4691a3
  468e20:	83 3d 14 59 56 00 05 	cmp    DWORD PTR ds:0x565914,0x5
  468e27:	74 69                	je     0x468e92
  468e29:	83 fe 02             	cmp    esi,0x2
  468e2c:	74 64                	je     0x468e92
  468e2e:	d9 05 88 60 56 00    	fld    DWORD PTR ds:0x566088
  468e34:	d8 05 24 8d 57 00    	fadd   DWORD PTR ds:0x578d24
  468e3a:	5e                   	pop    esi
  468e3b:	c7 05 dc 5f 56 00 00 	mov    DWORD PTR ds:0x565fdc,0x0
  468e42:	00 00 00 
  468e45:	c7 05 48 6b 56 00 00 	mov    DWORD PTR ds:0x566b48,0x0
  468e4c:	00 00 00 
  468e4f:	c7 05 78 5c 56 00 00 	mov    DWORD PTR ds:0x565c78,0x0
  468e56:	00 00 00 
  468e59:	c7 05 48 5d 56 00 00 	mov    DWORD PTR ds:0x565d48,0x0
  468e60:	00 00 00 
  468e63:	5b                   	pop    ebx
  468e64:	d9 1d 24 8d 57 00    	fstp   DWORD PTR ds:0x578d24
  468e6a:	d9 05 8c 60 56 00    	fld    DWORD PTR ds:0x56608c
  468e70:	d8 05 28 8d 57 00    	fadd   DWORD PTR ds:0x578d28
  468e76:	d9 1d 28 8d 57 00    	fstp   DWORD PTR ds:0x578d28
  468e7c:	d9 05 90 60 56 00    	fld    DWORD PTR ds:0x566090
  468e82:	d8 05 2c 8d 57 00    	fadd   DWORD PTR ds:0x578d2c
  468e88:	d9 1d 2c 8d 57 00    	fstp   DWORD PTR ds:0x578d2c
  468e8e:	83 c4 2c             	add    esp,0x2c
  468e91:	c3                   	ret
  468e92:	d9 05 f4 aa 4d 00    	fld    DWORD PTR ds:0x4daaf4
  468e98:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  468e9e:	d9 05 c4 8d 57 00    	fld    DWORD PTR ds:0x578dc4
  468ea4:	33 c0                	xor    eax,eax
  468ea6:	8b 0d 7c cc 62 00    	mov    ecx,DWORD PTR ds:0x62cc7c
  468eac:	d8 c9                	fmul   st,st(1)
  468eae:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  468eb2:	8b 15 7c ac 62 00    	mov    edx,DWORD PTR ds:0x62ac7c
  468eb8:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  468ebc:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  468ec0:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  468ec4:	8b 0d cc 8d 57 00    	mov    ecx,DWORD PTR ds:0x578dcc
  468eca:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
  468ece:	a1 c4 8d 57 00       	mov    eax,ds:0x578dc4
  468ed3:	89 4c 24 08          	mov    DWORD PTR [esp+0x8],ecx
  468ed7:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  468edb:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  468edf:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  468ee3:	d9 05 c8 8d 57 00    	fld    DWORD PTR ds:0x578dc8
  468ee9:	d8 c9                	fmul   st,st(1)
  468eeb:	d8 44 24 20          	fadd   DWORD PTR [esp+0x20]
  468eef:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  468ef3:	d9 05 cc 8d 57 00    	fld    DWORD PTR ds:0x578dcc
  468ef9:	d8 c9                	fmul   st,st(1)
  468efb:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  468eff:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  468f03:	dd d8                	fstp   st(0)
  468f05:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  468f09:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  468f0d:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  468f11:	d8 4c 24 0c          	fmul   DWORD PTR [esp+0xc]
  468f15:	de c1                	faddp  st(1),st
  468f17:	d9 05 c8 8d 57 00    	fld    DWORD PTR ds:0x578dc8
  468f1d:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  468f21:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  468f25:	d8 4c 24 0c          	fmul   DWORD PTR [esp+0xc]
  468f29:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  468f2d:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  468f31:	de e9                	fsubp  st(1),st
  468f33:	d9 c0                	fld    st(0)
  468f35:	d8 c9                	fmul   st,st(1)
  468f37:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  468f3b:	d8 4c 24 2c          	fmul   DWORD PTR [esp+0x2c]
  468f3f:	de c1                	faddp  st(1),st
  468f41:	d9 c2                	fld    st(2)
  468f43:	d8 cb                	fmul   st,st(3)
  468f45:	de c1                	faddp  st(1),st
  468f47:	d9 fa                	fsqrt
  468f49:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  468f4f:	df e0                	fnstsw ax
  468f51:	f6 c4 41             	test   ah,0x41
  468f54:	75 1c                	jne    0x468f72
  468f56:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  468f5c:	d9 ca                	fxch   st(2)
  468f5e:	d8 ca                	fmul   st,st(2)
  468f60:	d9 ca                	fxch   st(2)
  468f62:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  468f66:	d8 c9                	fmul   st,st(1)
  468f68:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  468f6c:	d9 c9                	fxch   st(1)
  468f6e:	d8 c9                	fmul   st,st(1)
  468f70:	d9 c9                	fxch   st(1)
  468f72:	dd d8                	fstp   st(0)
  468f74:	d9 05 f8 aa 4d 00    	fld    DWORD PTR ds:0x4daaf8
  468f7a:	d8 0d d0 8d 57 00    	fmul   DWORD PTR ds:0x578dd0
  468f80:	d9 c2                	fld    st(2)
  468f82:	d8 c9                	fmul   st,st(1)
  468f84:	8b 1d e0 8d 57 00    	mov    ebx,DWORD PTR ds:0x578de0
  468f8a:	85 db                	test   ebx,ebx
  468f8c:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  468f90:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  468f94:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  468f98:	d8 c9                	fmul   st,st(1)
  468f9a:	d8 44 24 20          	fadd   DWORD PTR [esp+0x20]
  468f9e:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  468fa2:	d9 c1                	fld    st(1)
  468fa4:	d8 c9                	fmul   st,st(1)
  468fa6:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  468faa:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  468fae:	dd d8                	fstp   st(0)
  468fb0:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  468fb6:	dc 0d 18 78 4c 00    	fmul   QWORD PTR ds:0x4c7818
  468fbc:	d9 ca                	fxch   st(2)
  468fbe:	d8 ca                	fmul   st,st(2)
  468fc0:	d8 05 c4 8d 57 00    	fadd   DWORD PTR ds:0x578dc4
  468fc6:	d9 1d c4 8d 57 00    	fstp   DWORD PTR ds:0x578dc4
  468fcc:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  468fd0:	d8 ca                	fmul   st,st(2)
  468fd2:	d8 05 c8 8d 57 00    	fadd   DWORD PTR ds:0x578dc8
  468fd8:	d9 1d c8 8d 57 00    	fstp   DWORD PTR ds:0x578dc8
  468fde:	d8 c9                	fmul   st,st(1)
  468fe0:	d8 05 cc 8d 57 00    	fadd   DWORD PTR ds:0x578dcc
  468fe6:	d9 1d cc 8d 57 00    	fstp   DWORD PTR ds:0x578dcc
  468fec:	dd d8                	fstp   st(0)
  468fee:	74 2e                	je     0x46901e
  468ff0:	a1 74 6c 56 00       	mov    eax,ds:0x566c74
  468ff5:	85 c0                	test   eax,eax
  468ff7:	74 25                	je     0x46901e
  468ff9:	8b 93 9c 01 00 00    	mov    edx,DWORD PTR [ebx+0x19c]
  468fff:	d9 82 0c 03 00 00    	fld    DWORD PTR [edx+0x30c]
  469005:	d9 05 c4 6b 56 00    	fld    DWORD PTR ds:0x566bc4
  46900b:	d8 d9                	fcomp  st(1)
  46900d:	df e0                	fnstsw ax
  46900f:	f6 c4 41             	test   ah,0x41
  469012:	74 0e                	je     0x469022
  469014:	dd d8                	fstp   st(0)
  469016:	d9 05 c4 6b 56 00    	fld    DWORD PTR ds:0x566bc4
  46901c:	eb 04                	jmp    0x469022
  46901e:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  469022:	d9 05 24 8d 57 00    	fld    DWORD PTR ds:0x578d24
  469028:	d8 44 24 1c          	fadd   DWORD PTR [esp+0x1c]
  46902c:	d9 1d 24 8d 57 00    	fstp   DWORD PTR ds:0x578d24
  469032:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  469038:	d8 c1                	fadd   st,st(1)
  46903a:	d9 1d 28 8d 57 00    	fstp   DWORD PTR ds:0x578d28
  469040:	dd d8                	fstp   st(0)
  469042:	d9 05 2c 8d 57 00    	fld    DWORD PTR ds:0x578d2c
  469048:	d8 44 24 24          	fadd   DWORD PTR [esp+0x24]
  46904c:	d9 1d 2c 8d 57 00    	fstp   DWORD PTR ds:0x578d2c
  469052:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  469056:	d9 44 24 24          	fld    DWORD PTR [esp+0x24]
  46905a:	d9 f3                	fpatan
  46905c:	dc 0d 30 76 4c 00    	fmul   QWORD PTR ds:0x4c7630
  469062:	dc 0d 40 76 4c 00    	fmul   QWORD PTR ds:0x4c7640
  469068:	e8 d3 9f 04 00       	call   0x4b3040
  46906d:	b9 00 80 ff ff       	mov    ecx,0xffff8000
  469072:	2b c8                	sub    ecx,eax
  469074:	66 a1 1e 8d 57 00    	mov    ax,ds:0x578d1e
  46907a:	66 2b c8             	sub    cx,ax
  46907d:	0f bf d1             	movsx  edx,cx
  469080:	89 54 24 14          	mov    DWORD PTR [esp+0x14],edx
  469084:	33 c9                	xor    ecx,ecx
  469086:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  46908a:	66 8b c8             	mov    cx,ax
  46908d:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  469091:	dc 0d 18 78 4c 00    	fmul   QWORD PTR ds:0x4c7818
  469097:	db 44 24 14          	fild   DWORD PTR [esp+0x14]
  46909b:	de c1                	faddp  st(1),st
  46909d:	e8 9e 9f 04 00       	call   0x4b3040
  4690a2:	83 fe 02             	cmp    esi,0x2
  4690a5:	66 a3 1e 8d 57 00    	mov    ds:0x578d1e,ax
  4690ab:	0f 85 27 01 00 00    	jne    0x4691d8
  4690b1:	57                   	push   edi
  4690b2:	8b bb 9c 01 00 00    	mov    edi,DWORD PTR [ebx+0x19c]
  4690b8:	c7 44 24 1c 00 00 00 	mov    DWORD PTR [esp+0x1c],0x0
  4690bf:	00 
  4690c0:	8b 97 1c 03 00 00    	mov    edx,DWORD PTR [edi+0x31c]
  4690c6:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  4690ca:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  4690ce:	d8 0d d4 8d 57 00    	fmul   DWORD PTR ds:0x578dd4
  4690d4:	e8 67 9f 04 00       	call   0x4b3040
  4690d9:	d9 05 d0 8d 57 00    	fld    DWORD PTR ds:0x578dd0
  4690df:	d8 35 f0 aa 4d 00    	fdiv   DWORD PTR ds:0x4daaf0
  4690e5:	8b f0                	mov    esi,eax
  4690e7:	8b 87 14 03 00 00    	mov    eax,DWORD PTR [edi+0x314]
  4690ed:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  4690f1:	c7 44 24 1c 00 00 00 	mov    DWORD PTR [esp+0x1c],0x0
  4690f8:	00 
  4690f9:	da 4c 24 18          	fimul  DWORD PTR [esp+0x18]
  4690fd:	e8 3e 9f 04 00       	call   0x4b3040
  469102:	0f bf c8             	movsx  ecx,ax
  469105:	0f bf d6             	movsx  edx,si
  469108:	0f af ca             	imul   ecx,edx
  46910b:	85 c9                	test   ecx,ecx
  46910d:	5f                   	pop    edi
  46910e:	0f 8f 95 00 00 00    	jg     0x4691a9
  469114:	03 c6                	add    eax,esi
  469116:	66 a3 20 8d 57 00    	mov    ds:0x578d20,ax
  46911c:	c7 83 0c 01 00 00 00 	mov    DWORD PTR [ebx+0x10c],0x0
  469123:	00 00 00 
  469126:	a1 e0 8d 57 00       	mov    eax,ds:0x578de0
  46912b:	c7 80 88 01 00 00 00 	mov    DWORD PTR [eax+0x188],0x3f800000
  469132:	00 80 3f 
  469135:	8b 0d e0 8d 57 00    	mov    ecx,DWORD PTR ds:0x578de0
  46913b:	c7 81 44 01 00 00 12 	mov    DWORD PTR [ecx+0x144],0x12
  469142:	00 00 00 
  469145:	8b 15 e0 8d 57 00    	mov    edx,DWORD PTR ds:0x578de0
  46914b:	a1 24 8d 57 00       	mov    eax,ds:0x578d24
  469150:	81 c2 78 01 00 00    	add    edx,0x178
  469156:	89 02                	mov    DWORD PTR [edx],eax
  469158:	8b 0d 28 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d28
  46915e:	89 4a 04             	mov    DWORD PTR [edx+0x4],ecx
  469161:	a1 2c 8d 57 00       	mov    eax,ds:0x578d2c
  469166:	89 42 08             	mov    DWORD PTR [edx+0x8],eax
  469169:	8b 0d e0 8d 57 00    	mov    ecx,DWORD PTR ds:0x578de0
  46916f:	66                   	data16
