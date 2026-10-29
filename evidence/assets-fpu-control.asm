341634-  4b3046:	9b d9 7d fe          	fstcw  WORD PTR [ebp-0x2]
341635-  4b304a:	9b                   	fwait
341636-  4b304b:	66 8b 45 fe          	mov    ax,WORD PTR [ebp-0x2]
341637-  4b304f:	80 cc 0c             	or     ah,0xc
341638-  4b3052:	66 89 45 fc          	mov    WORD PTR [ebp-0x4],ax
341639:  4b3056:	d9 6d fc             	fldcw  WORD PTR [ebp-0x4]
341640-  4b3059:	df 7d f4             	fistp  QWORD PTR [ebp-0xc]
341641:  4b305c:	d9 6d fe             	fldcw  WORD PTR [ebp-0x2]
341642-  4b305f:	8b 45 f4             	mov    eax,DWORD PTR [ebp-0xc]
341643-  4b3062:	8b 55 f8             	mov    edx,DWORD PTR [ebp-0x8]
341644-  4b3065:	c9                   	leave
341645-  4b3066:	c3                   	ret
341646-  4b3067:	cc                   	int3
--
345872-  4b5bb0:	80 e7 fe             	and    bh,0xfe
345873-  4b5bb3:	b3 3f                	mov    bl,0x3f
345874-  4b5bb5:	eb 04                	jmp    0x4b5bbb
345875-  4b5bb7:	66 bb 3f 13          	mov    bx,0x133f
345876-  4b5bbb:	66 89 9d 5e ff ff ff 	mov    WORD PTR [ebp-0xa2],bx
345877:  4b5bc2:	d9 ad 5e ff ff ff    	fldcw  WORD PTR [ebp-0xa2]
345878-  4b5bc8:	bb 7d 07 4e 00       	mov    ebx,0x4e077d
345879-  4b5bcd:	d9 e5                	fxam
345880-  4b5bcf:	89 95 6c ff ff ff    	mov    DWORD PTR [ebp-0x94],edx
345881-  4b5bd5:	9b dd bd 60 ff ff ff 	fstsw  WORD PTR [ebp-0xa0]
345882-  4b5bdc:	c6 85 70 ff ff ff 00 	mov    BYTE PTR [ebp-0x90],0x0
--
345901-  4b5c17:	80 e7 fe             	and    bh,0xfe
345902-  4b5c1a:	b3 3f                	mov    bl,0x3f
345903-  4b5c1c:	eb 04                	jmp    0x4b5c22
345904-  4b5c1e:	66 bb 3f 13          	mov    bx,0x133f
345905-  4b5c22:	66 89 9d 5e ff ff ff 	mov    WORD PTR [ebp-0xa2],bx
345906:  4b5c29:	d9 ad 5e ff ff ff    	fldcw  WORD PTR [ebp-0xa2]
345907-  4b5c2f:	bb 7d 07 4e 00       	mov    ebx,0x4e077d
345908-  4b5c34:	d9 e5                	fxam
345909-  4b5c36:	89 95 6c ff ff ff    	mov    DWORD PTR [ebp-0x94],edx
345910-  4b5c3c:	9b dd bd 60 ff ff ff 	fstsw  WORD PTR [ebp-0xa0]
345911-  4b5c43:	c6 85 70 ff ff ff 00 	mov    BYTE PTR [ebp-0x90],0x0
--
346029-  4b5dab:	e8 91 7e 00 00       	call   0x4bdc41
346030-  4b5db0:	83 c4 0c             	add    esp,0xc
346031-  4b5db3:	dd 45 f8             	fld    QWORD PTR [ebp-0x8]
346032-  4b5db6:	66 81 7d 08 7f 02    	cmp    WORD PTR [ebp+0x8],0x27f
346033-  4b5dbc:	74 03                	je     0x4b5dc1
346034:  4b5dbe:	d9 6d 08             	fldcw  WORD PTR [ebp+0x8]
346035-  4b5dc1:	c9                   	leave
346036-  4b5dc2:	c3                   	ret
346037-  4b5dc3:	cc                   	int3
346038-  4b5dc4:	cc                   	int3
346039-  4b5dc5:	cc                   	int3
--
346060-  4b5de4:	c3                   	ret
346061-  4b5de5:	8b 54 24 04          	mov    edx,DWORD PTR [esp+0x4]
346062-  4b5de9:	81 e2 00 03 00 00    	and    edx,0x300
346063-  4b5def:	83 ca 7f             	or     edx,0x7f
346064-  4b5df2:	66 89 54 24 06       	mov    WORD PTR [esp+0x6],dx
346065:  4b5df7:	d9 6c 24 06          	fldcw  WORD PTR [esp+0x6]
346066-  4b5dfb:	c3                   	ret
346067-  4b5dfc:	a9 00 00 08 00       	test   eax,0x80000
346068-  4b5e01:	74 06                	je     0x4b5e09
346069-  4b5e03:	b8 07 00 00 00       	mov    eax,0x7
346070-  4b5e08:	c3                   	ret
--
346099-  4b5e68:	c3                   	ret
346100-  4b5e69:	8b 44 24 08          	mov    eax,DWORD PTR [esp+0x8]
346101-  4b5e6d:	c3                   	ret
346102-  4b5e6e:	66 81 3c 24 7f 02    	cmp    WORD PTR [esp],0x27f
346103-  4b5e74:	74 03                	je     0x4b5e79
346104:  4b5e76:	d9 2c 24             	fldcw  WORD PTR [esp]
346105-  4b5e79:	5a                   	pop    edx
346106-  4b5e7a:	c3                   	ret
346107-  4b5e7b:	66 8b 04 24          	mov    ax,WORD PTR [esp]
346108-  4b5e7f:	66 3d 7f 02          	cmp    ax,0x27f
346109-  4b5e83:	74 1e                	je     0x4b5ea3
--
346114-  4b5e92:	74 0c                	je     0x4b5ea0
346115-  4b5e94:	b8 08 00 00 00       	mov    eax,0x8
346116-  4b5e99:	e8 e9 fe ff ff       	call   0x4b5d87
346117-  4b5e9e:	5a                   	pop    edx
346118-  4b5e9f:	c3                   	ret
346119:  4b5ea0:	d9 2c 24             	fldcw  WORD PTR [esp]
346120-  4b5ea3:	5a                   	pop    edx
346121-  4b5ea4:	c3                   	ret
346122-  4b5ea5:	83 ec 08             	sub    esp,0x8
346123-  4b5ea8:	dd 14 24             	fst    QWORD PTR [esp]
346124-  4b5eab:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
--
346148-  4b5efc:	5a                   	pop    edx
346149-  4b5efd:	c3                   	ret
346150-  4b5efe:	e8 6d fe ff ff       	call   0x4b5d70
346151-  4b5f03:	5a                   	pop    edx
346152-  4b5f04:	c3                   	ret
346153:  4b5f05:	d9 2c 24             	fldcw  WORD PTR [esp]
346154-  4b5f08:	5a                   	pop    edx
346155-  4b5f09:	c3                   	ret
346156-  4b5f0a:	dd 05 4c 98 4c 00    	fld    QWORD PTR ds:0x4c984c
346157-  4b5f10:	d9 c9                	fxch   st(1)
346158-  4b5f12:	d9 fd                	fscale
--
346258-  4b6058:	66 83 e0 20          	and    ax,0x20
346259-  4b605c:	74 0c                	je     0x4b606a
346260-  4b605e:	c7 85 72 ff ff ff 08 	mov    DWORD PTR [ebp-0x8e],0x8
346261-  4b6065:	00 00 00 
346262-  4b6068:	eb 79                	jmp    0x4b60e3
346263:  4b606a:	d9 ad 5c ff ff ff    	fldcw  WORD PTR [ebp-0xa4]
346264-  4b6070:	9b                   	fwait
346265-  4b6071:	c3                   	ret
346266-  4b6072:	66 a1 56 7c 64 00    	mov    ax,ds:0x647c56
346267-  4b6078:	66 25 f0 7f          	and    ax,0x7ff0
346268-  4b607c:	66 0b c0             	or     ax,ax
--
346387-  4b61e2:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
346388-  4b61e6:	25 ff 7f 00 00       	and    eax,0x7fff
346389-  4b61eb:	74 67                	je     0x4b6254
346390-  4b61ed:	3d ff 7f 00 00       	cmp    eax,0x7fff
346391-  4b61f2:	74 60                	je     0x4b6254
346392:  4b61f4:	d9 7c 24 1c          	fnstcw WORD PTR [esp+0x1c]
346393-  4b61f8:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
346394-  4b61fc:	0d 3f 03 00 00       	or     eax,0x33f
346395-  4b6201:	25 ff f3 00 00       	and    eax,0xf3ff
346396-  4b6206:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
346397:  4b620a:	d9 6c 24 20          	fldcw  WORD PTR [esp+0x20]
346398-  4b620e:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
346399-  4b6212:	25 ff 7f 00 00       	and    eax,0x7fff
346400-  4b6217:	83 f8 01             	cmp    eax,0x1
346401-  4b621a:	74 17                	je     0x4b6233
346402-  4b621c:	d8 0d a0 07 4e 00    	fmul   DWORD PTR ds:0x4e07a0
346403-  4b6222:	d9 c9                	fxch   st(1)
346404-  4b6224:	d8 0d a0 07 4e 00    	fmul   DWORD PTR ds:0x4e07a0
346405-  4b622a:	d9 c9                	fxch   st(1)
346406:  4b622c:	d9 6c 24 1c          	fldcw  WORD PTR [esp+0x1c]
346407-  4b6230:	de f9                	fdivp  st(1),st
346408-  4b6232:	c3                   	ret
346409-  4b6233:	d8 0d a4 07 4e 00    	fmul   DWORD PTR ds:0x4e07a4
346410-  4b6239:	d9 c9                	fxch   st(1)
346411-  4b623b:	d8 0d a4 07 4e 00    	fmul   DWORD PTR ds:0x4e07a4
346412-  4b6241:	d9 c9                	fxch   st(1)
346413:  4b6243:	d9 6c 24 1c          	fldcw  WORD PTR [esp+0x1c]
346414-  4b6247:	de f9                	fdivp  st(1),st
346415-  4b6249:	c3                   	ret
346416-  4b624a:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
346417-  4b624e:	0b 44 24 08          	or     eax,DWORD PTR [esp+0x8]
346418-  4b6252:	75 03                	jne    0x4b6257
346419-  4b6254:	de f9                	fdivp  st(1),st
346420-  4b6256:	c3                   	ret
346421-  4b6257:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
346422-  4b625b:	25 ff 7f 00 00       	and    eax,0x7fff
346423-  4b6260:	75 f2                	jne    0x4b6254
346424:  4b6262:	d9 7c 24 1c          	fnstcw WORD PTR [esp+0x1c]
346425-  4b6266:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
346426-  4b626a:	0d 3f 03 00 00       	or     eax,0x33f
346427-  4b626f:	25 ff f3 00 00       	and    eax,0xf3ff
346428-  4b6274:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
346429:  4b6278:	d9 6c 24 20          	fldcw  WORD PTR [esp+0x20]
346430-  4b627c:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
346431-  4b6280:	25 ff 7f 00 00       	and    eax,0x7fff
346432-  4b6285:	74 11                	je     0x4b6298
346433-  4b6287:	3d ff 7f 00 00       	cmp    eax,0x7fff
346434-  4b628c:	74 32                	je     0x4b62c0
--
346444-  4b62a4:	d9 c0                	fld    st(0)
346445-  4b62a6:	d8 0d a8 07 4e 00    	fmul   DWORD PTR ds:0x4e07a8
346446-  4b62ac:	db 7c 24 04          	fstp   TBYTE PTR [esp+0x4]
346447-  4b62b0:	db 6c 24 10          	fld    TBYTE PTR [esp+0x10]
346448-  4b62b4:	d9 c9                	fxch   st(1)
346449:  4b62b6:	9b d9 6c 24 1c       	fldcw  WORD PTR [esp+0x1c]
346450-  4b62bb:	e9 f8 fe ff ff       	jmp    0x4b61b8
346451:  4b62c0:	d9 6c 24 1c          	fldcw  WORD PTR [esp+0x1c]
346452-  4b62c4:	de f9                	fdivp  st(1),st
346453-  4b62c6:	c3                   	ret
346454-  4b62c7:	83 ec 2c             	sub    esp,0x2c
346455-  4b62ca:	83 e0 3f             	and    eax,0x3f
346456-  4b62cd:	ff 24 85 ee 07 4e 00 	jmp    DWORD PTR [eax*4+0x4e07ee]
--
347125-  4b6a9c:	eb a2                	jmp    0x4b6a40
347126-  4b6a9e:	f7 c2 02 00 00 00    	test   edx,0x2
347127-  4b6aa4:	75 08                	jne    0x4b6aae
347128-  4b6aa6:	db 6c 24 10          	fld    TBYTE PTR [esp+0x10]
347129-  4b6aaa:	db 7c 24 1c          	fstp   TBYTE PTR [esp+0x1c]
347130:  4b6aae:	d9 7c 24 34          	fnstcw WORD PTR [esp+0x34]
347131-  4b6ab2:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
347132-  4b6ab6:	0d 3f 03 00 00       	or     eax,0x33f
347133-  4b6abb:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
347134:  4b6abf:	d9 6c 24 38          	fldcw  WORD PTR [esp+0x38]
347135-  4b6ac3:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
347136-  4b6ac7:	25 ff 7f 00 00       	and    eax,0x7fff
347137-  4b6acc:	8b 5c 24 30          	mov    ebx,DWORD PTR [esp+0x30]
347138-  4b6ad0:	81 e3 ff 7f 00 00    	and    ebx,0x7fff
347139-  4b6ad6:	2b d8                	sub    ebx,eax
--
347167-  4b6b2e:	db 6c 24 1c          	fld    TBYTE PTR [esp+0x1c]
347168-  4b6b32:	db 2d e4 07 4e 00    	fld    TBYTE PTR ds:0x4e07e4
347169-  4b6b38:	d9 f8                	fprem
347170-  4b6b3a:	dd d8                	fstp   st(0)
347171-  4b6b3c:	db 6c 24 28          	fld    TBYTE PTR [esp+0x28]
347172:  4b6b40:	d9 6c 24 34          	fldcw  WORD PTR [esp+0x34]
347173-  4b6b44:	81 e3 00 80 00 00    	and    ebx,0x8000
347174-  4b6b4a:	74 0e                	je     0x4b6b5a
347175-  4b6b4c:	d9 e0                	fchs
347176-  4b6b4e:	eb 0a                	jmp    0x4b6b5a
347177-  4b6b50:	db 6c 24 10          	fld    TBYTE PTR [esp+0x10]
--
347180-  4b6b5a:	f7 c2 03 00 00 00    	test   edx,0x3
347181-  4b6b60:	74 56                	je     0x4b6bb8
347182-  4b6b62:	dd 7c 24 3c          	fnstsw WORD PTR [esp+0x3c]
347183-  4b6b66:	f7 c2 01 00 00 00    	test   edx,0x1
347184-  4b6b6c:	74 1f                	je     0x4b6b8d
347185:  4b6b6e:	d9 7c 24 34          	fnstcw WORD PTR [esp+0x34]
347186-  4b6b72:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
347187-  4b6b76:	0d 00 03 00 00       	or     eax,0x300
347188-  4b6b7b:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
347189:  4b6b7f:	d9 6c 24 38          	fldcw  WORD PTR [esp+0x38]
347190-  4b6b83:	dc 0d cc 07 4e 00    	fmul   QWORD PTR ds:0x4e07cc
347191:  4b6b89:	d9 6c 24 34          	fldcw  WORD PTR [esp+0x34]
347192-  4b6b8d:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
347193-  4b6b91:	d9 c9                	fxch   st(1)
347194-  4b6b93:	dd d8                	fstp   st(0)
347195-  4b6b95:	db 6c 24 1c          	fld    TBYTE PTR [esp+0x1c]
347196-  4b6b99:	d9 c9                	fxch   st(1)
--
347226-  4b6bee:	d9 c9                	fxch   st(1)
347227-  4b6bf0:	db 7c 24 0c          	fstp   TBYTE PTR [esp+0xc]
347228-  4b6bf4:	db 2c 24             	fld    TBYTE PTR [esp]
347229-  4b6bf7:	d9 c9                	fxch   st(1)
347230-  4b6bf9:	83 ca 02             	or     edx,0x2
347231:  4b6bfc:	d9 7c 24 24          	fnstcw WORD PTR [esp+0x24]
347232-  4b6c00:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
347233-  4b6c04:	0d 3f 03 00 00       	or     eax,0x33f
347234-  4b6c09:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
347235:  4b6c0d:	d9 6c 24 28          	fldcw  WORD PTR [esp+0x28]
347236-  4b6c11:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
347237-  4b6c15:	25 ff 7f 00 00       	and    eax,0x7fff
347238-  4b6c1a:	3d be 7f 00 00       	cmp    eax,0x7fbe
347239-  4b6c1f:	77 18                	ja     0x4b6c39
347240-  4b6c21:	83 ca 01             	or     edx,0x1
347241-  4b6c24:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347242-  4b6c2a:	db 7c 24 18          	fstp   TBYTE PTR [esp+0x18]
347243-  4b6c2e:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347244-  4b6c34:	db 3c 24             	fstp   TBYTE PTR [esp]
347245-  4b6c37:	eb 20                	jmp    0x4b6c59
347246:  4b6c39:	d9 7c 24 24          	fnstcw WORD PTR [esp+0x24]
347247-  4b6c3d:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
347248-  4b6c41:	0d 00 03 00 00       	or     eax,0x300
347249-  4b6c46:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
347250:  4b6c4a:	d9 6c 24 28          	fldcw  WORD PTR [esp+0x28]
347251-  4b6c4e:	dd d8                	fstp   st(0)
347252-  4b6c50:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347253-  4b6c56:	db 3c 24             	fstp   TBYTE PTR [esp]
347254:  4b6c59:	d9 6c 24 24          	fldcw  WORD PTR [esp+0x24]
347255-  4b6c5d:	e8 54 fd ff ff       	call   0x4b69b6
347256-  4b6c62:	83 c4 30             	add    esp,0x30
347257-  4b6c65:	5a                   	pop    edx
347258-  4b6c66:	c3                   	ret
347259-  4b6c67:	d9 f8                	fprem
--
347322-  4b6d54:	eb a2                	jmp    0x4b6cf8
347323-  4b6d56:	f7 c3 02 00 00 00    	test   ebx,0x2
347324-  4b6d5c:	75 08                	jne    0x4b6d66
347325-  4b6d5e:	db 6c 24 10          	fld    TBYTE PTR [esp+0x10]
347326-  4b6d62:	db 7c 24 1c          	fstp   TBYTE PTR [esp+0x1c]
347327:  4b6d66:	d9 7c 24 34          	fnstcw WORD PTR [esp+0x34]
347328-  4b6d6a:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
347329-  4b6d6e:	0d 3f 03 00 00       	or     eax,0x33f
347330-  4b6d73:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
347331:  4b6d77:	d9 6c 24 38          	fldcw  WORD PTR [esp+0x38]
347332-  4b6d7b:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
347333-  4b6d7f:	25 ff 7f 00 00       	and    eax,0x7fff
347334-  4b6d84:	8b 5c 24 30          	mov    ebx,DWORD PTR [esp+0x30]
347335-  4b6d88:	81 e3 ff 7f 00 00    	and    ebx,0x7fff
347336-  4b6d8e:	2b d8                	sub    ebx,eax
--
347364-  4b6de6:	db 6c 24 1c          	fld    TBYTE PTR [esp+0x1c]
347365-  4b6dea:	db 2d e4 07 4e 00    	fld    TBYTE PTR ds:0x4e07e4
347366-  4b6df0:	d9 f5                	fprem1
347367-  4b6df2:	dd d8                	fstp   st(0)
347368-  4b6df4:	db 6c 24 28          	fld    TBYTE PTR [esp+0x28]
347369:  4b6df8:	d9 6c 24 34          	fldcw  WORD PTR [esp+0x34]
347370-  4b6dfc:	81 e3 00 80 00 00    	and    ebx,0x8000
347371-  4b6e02:	74 0e                	je     0x4b6e12
347372-  4b6e04:	d9 e0                	fchs
347373-  4b6e06:	eb 0a                	jmp    0x4b6e12
347374-  4b6e08:	db 6c 24 10          	fld    TBYTE PTR [esp+0x10]
--
347377-  4b6e12:	f7 c2 03 00 00 00    	test   edx,0x3
347378-  4b6e18:	74 56                	je     0x4b6e70
347379-  4b6e1a:	dd 7c 24 3c          	fnstsw WORD PTR [esp+0x3c]
347380-  4b6e1e:	f7 c2 01 00 00 00    	test   edx,0x1
347381-  4b6e24:	74 1f                	je     0x4b6e45
347382:  4b6e26:	d9 7c 24 34          	fnstcw WORD PTR [esp+0x34]
347383-  4b6e2a:	8b 44 24 34          	mov    eax,DWORD PTR [esp+0x34]
347384-  4b6e2e:	0d 00 03 00 00       	or     eax,0x300
347385-  4b6e33:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
347386:  4b6e37:	d9 6c 24 38          	fldcw  WORD PTR [esp+0x38]
347387-  4b6e3b:	dc 0d cc 07 4e 00    	fmul   QWORD PTR ds:0x4e07cc
347388:  4b6e41:	d9 6c 24 34          	fldcw  WORD PTR [esp+0x34]
347389-  4b6e45:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
347390-  4b6e49:	d9 c9                	fxch   st(1)
347391-  4b6e4b:	dd d8                	fstp   st(0)
347392-  4b6e4d:	db 6c 24 1c          	fld    TBYTE PTR [esp+0x1c]
347393-  4b6e51:	d9 c9                	fxch   st(1)
--
347423-  4b6ea9:	d9 c9                	fxch   st(1)
347424-  4b6eab:	db 7c 24 0c          	fstp   TBYTE PTR [esp+0xc]
347425-  4b6eaf:	db 2c 24             	fld    TBYTE PTR [esp]
347426-  4b6eb2:	d9 c9                	fxch   st(1)
347427-  4b6eb4:	83 ca 02             	or     edx,0x2
347428:  4b6eb7:	d9 7c 24 24          	fnstcw WORD PTR [esp+0x24]
347429-  4b6ebb:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
347430-  4b6ebf:	0d 3f 03 00 00       	or     eax,0x33f
347431-  4b6ec4:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
347432:  4b6ec8:	d9 6c 24 28          	fldcw  WORD PTR [esp+0x28]
347433-  4b6ecc:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
347434-  4b6ed0:	25 ff 7f 00 00       	and    eax,0x7fff
347435-  4b6ed5:	3d be 7f 00 00       	cmp    eax,0x7fbe
347436-  4b6eda:	77 18                	ja     0x4b6ef4
347437-  4b6edc:	83 ca 01             	or     edx,0x1
347438-  4b6edf:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347439-  4b6ee5:	db 7c 24 18          	fstp   TBYTE PTR [esp+0x18]
347440-  4b6ee9:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347441-  4b6eef:	db 3c 24             	fstp   TBYTE PTR [esp]
347442-  4b6ef2:	eb 20                	jmp    0x4b6f14
347443:  4b6ef4:	d9 7c 24 24          	fnstcw WORD PTR [esp+0x24]
347444-  4b6ef8:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
347445-  4b6efc:	0d 00 03 00 00       	or     eax,0x300
347446-  4b6f01:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
347447:  4b6f05:	d9 6c 24 28          	fldcw  WORD PTR [esp+0x28]
347448-  4b6f09:	dd d8                	fstp   st(0)
347449-  4b6f0b:	dc 0d c4 07 4e 00    	fmul   QWORD PTR ds:0x4e07c4
347450-  4b6f11:	db 3c 24             	fstp   TBYTE PTR [esp]
347451:  4b6f14:	d9 6c 24 24          	fldcw  WORD PTR [esp+0x24]
347452-  4b6f18:	e8 51 fd ff ff       	call   0x4b6c6e
347453-  4b6f1d:	83 c4 30             	add    esp,0x30
347454-  4b6f20:	5a                   	pop    edx
347455-  4b6f21:	c3                   	ret
347456-  4b6f22:	d9 f8                	fprem
--
355367-  4bc588:	23 45 08             	and    eax,DWORD PTR [ebp+0x8]
355368-  4bc58b:	f7 d1                	not    ecx
355369-  4bc58d:	23 4d fc             	and    ecx,DWORD PTR [ebp-0x4]
355370-  4bc590:	0b c8                	or     ecx,eax
355371-  4bc592:	89 4d 0c             	mov    DWORD PTR [ebp+0xc],ecx
355372:  4bc595:	d9 6d 0c             	fldcw  WORD PTR [ebp+0xc]
355373-  4bc598:	0f bf 45 fc          	movsx  eax,WORD PTR [ebp-0x4]
355374-  4bc59c:	c9                   	leave
355375-  4bc59d:	c3                   	ret
355376-  4bc59e:	55                   	push   ebp
355377-  4bc59f:	8b ec                	mov    ebp,esp
--
356749-  4bd413:	56                   	push   esi
356750-  4bd414:	e8 df 00 00 00       	call   0x4bd4f8
356751-  4bd419:	59                   	pop    ecx
356752-  4bd41a:	89 45 0c             	mov    DWORD PTR [ebp+0xc],eax
356753-  4bd41d:	59                   	pop    ecx
356754:  4bd41e:	d9 6d 0c             	fldcw  WORD PTR [ebp+0xc]
356755-  4bd421:	8b c6                	mov    eax,esi
356756-  4bd423:	5e                   	pop    esi
356757-  4bd424:	c9                   	leave
356758-  4bd425:	c3                   	ret
356759-  4bd426:	8b 44 24 08          	mov    eax,DWORD PTR [esp+0x8]
--
356764-  4bd439:	59                   	pop    ecx
356765-  4bd43a:	59                   	pop    ecx
356766-  4bd43b:	c3                   	ret
356767-  4bd43c:	56                   	push   esi
356768-  4bd43d:	8b 35 c0 7c 64 00    	mov    esi,DWORD PTR ds:0x647cc0
356769:  4bd443:	db e3                	fninit
356770-  4bd445:	e8 9d 82 ff ff       	call   0x4b56e7
356771-  4bd44a:	85 f6                	test   esi,esi
356772-  4bd44c:	74 16                	je     0x4bd464
356773-  4bd44e:	8b 46 04             	mov    eax,DWORD PTR [esi+0x4]
356774-  4bd451:	f7 00 08 00 01 00    	test   DWORD PTR [eax],0x10008
