
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

10007070 <.text+0x6070>:
10007070:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]
10007074:	53                   	push   ebx
10007075:	8b 5c 24 10          	mov    ebx,DWORD PTR [esp+0x10]
10007079:	55                   	push   ebp
1000707a:	56                   	push   esi
1000707b:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
1000707f:	57                   	push   edi
10007080:	8b 7c 24 18          	mov    edi,DWORD PTR [esp+0x18]
10007084:	83 f9 01             	cmp    ecx,0x1
10007087:	75 1a                	jne    0x100070a3
10007089:	66 85 f6             	test   si,si
1000708c:	75 11                	jne    0x1000709f
1000708e:	66 85 ff             	test   di,di
10007091:	75 0c                	jne    0x1000709f
10007093:	66 85 db             	test   bx,bx
10007096:	75 07                	jne    0x1000709f
10007098:	b8 ff 00 00 00       	mov    eax,0xff
1000709d:	eb 08                	jmp    0x100070a7
1000709f:	33 c0                	xor    eax,eax
100070a1:	eb 04                	jmp    0x100070a7
100070a3:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
100070a7:	8d 0c c9             	lea    ecx,[ecx+ecx*8]
100070aa:	8b 2c 8d c0 5d 02 10 	mov    ebp,DWORD PTR [ecx*4+0x10025dc0]
100070b1:	8d 14 8d a0 5d 02 10 	lea    edx,[ecx*4+0x10025da0]
100070b8:	66 b9 08 00          	mov    cx,0x8
100070bc:	66 2b cd             	sub    cx,bp
100070bf:	8b 6a 1c             	mov    ebp,DWORD PTR [edx+0x1c]
100070c2:	66 d3 e8             	shr    ax,cl
100070c5:	8b 4a 10             	mov    ecx,DWORD PTR [edx+0x10]
100070c8:	d3 e0                	shl    eax,cl
100070ca:	66 b9 08 00          	mov    cx,0x8
100070ce:	66 2b cd             	sub    cx,bp
100070d1:	66 d3 eb             	shr    bx,cl
100070d4:	8b 4a 0c             	mov    ecx,DWORD PTR [edx+0xc]
100070d7:	d3 e3                	shl    ebx,cl
100070d9:	66 b9 08 00          	mov    cx,0x8
100070dd:	0b c3                	or     eax,ebx
100070df:	8b 5a 18             	mov    ebx,DWORD PTR [edx+0x18]
100070e2:	66 2b cb             	sub    cx,bx
100070e5:	66 d3 ef             	shr    di,cl
100070e8:	8b 4a 08             	mov    ecx,DWORD PTR [edx+0x8]
100070eb:	d3 e7                	shl    edi,cl
100070ed:	66 b9 08 00          	mov    cx,0x8
100070f1:	0b c7                	or     eax,edi
100070f3:	8b 7a 14             	mov    edi,DWORD PTR [edx+0x14]
100070f6:	66 2b cf             	sub    cx,di
100070f9:	5f                   	pop    edi
100070fa:	66 d3 ee             	shr    si,cl
100070fd:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
10007100:	d3 e6                	shl    esi,cl
10007102:	0b c6                	or     eax,esi
10007104:	5e                   	pop    esi
10007105:	5d                   	pop    ebp
10007106:	5b                   	pop    ebx
10007107:	c3                   	ret
10007108:	90                   	nop
10007109:	90                   	nop
1000710a:	90                   	nop
1000710b:	90                   	nop
1000710c:	90                   	nop
1000710d:	90                   	nop
1000710e:	90                   	nop
1000710f:	90                   	nop
10007110:	cc                   	int3
10007111:	cc                   	int3
10007112:	cc                   	int3
10007113:	cc                   	int3
10007114:	cc                   	int3
10007115:	cc                   	int3
10007116:	cc                   	int3
10007117:	cc                   	int3
10007118:	cc                   	int3
10007119:	cc                   	int3
1000711a:	cc                   	int3
1000711b:	cc                   	int3
1000711c:	cc                   	int3
1000711d:	cc                   	int3
1000711e:	cc                   	int3
1000711f:	cc                   	int3
10007120:	cc                   	int3
10007121:	cc                   	int3
10007122:	cc                   	int3
10007123:	cc                   	int3
10007124:	cc                   	int3
10007125:	cc                   	int3
10007126:	cc                   	int3
10007127:	cc                   	int3
10007128:	cc                   	int3
10007129:	cc                   	int3
1000712a:	cc                   	int3
1000712b:	cc                   	int3
1000712c:	cc                   	int3
1000712d:	cc                   	int3
1000712e:	cc                   	int3
1000712f:	cc                   	int3
10007130:	cc                   	int3
10007131:	cc                   	int3
10007132:	cc                   	int3
10007133:	cc                   	int3
10007134:	cc                   	int3
10007135:	cc                   	int3
10007136:	cc                   	int3
10007137:	cc                   	int3
10007138:	ff 25 7c 14 0e 10    	jmp    DWORD PTR ds:0x100e147c
1000713e:	ff 25 84 14 0e 10    	jmp    DWORD PTR ds:0x100e1484
10007144:	ff 25 88 14 0e 10    	jmp    DWORD PTR ds:0x100e1488
1000714a:	ff 25 80 14 0e 10    	jmp    DWORD PTR ds:0x100e1480
10007150:	ff 25 8c 14 0e 10    	jmp    DWORD PTR ds:0x100e148c
10007156:	ff 25 90 14 0e 10    	jmp    DWORD PTR ds:0x100e1490
1000715c:	ff 25 d0 12 0e 10    	jmp    DWORD PTR ds:0x100e12d0
10007162:	ff 25 cc 12 0e 10    	jmp    DWORD PTR ds:0x100e12cc
10007168:	ff 25 c8 12 0e 10    	jmp    DWORD PTR ds:0x100e12c8
1000716e:	ff 25 98 12 0e 10    	jmp    DWORD PTR ds:0x100e1298
10007174:	ff 25 94 12 0e 10    	jmp    DWORD PTR ds:0x100e1294
1000717a:	e8 13 00 00 00       	call   0x10007192
1000717f:	e8 3e 05 00 00       	call   0x100076c2
10007184:	a3 48 eb 0d 10       	mov    ds:0x100deb48,eax
10007189:	e8 e4 04 00 00       	call   0x10007672
1000718e:	db e2                	fnclex
10007190:	c3                   	ret
10007191:	c3                   	ret
10007192:	b8 9b 7a 00 10       	mov    eax,0x10007a9b
10007197:	c7 05 c0 e8 01 10 45 	mov    DWORD PTR ds:0x1001e8c0,0x10007745
1000719e:	77 00 10 
100071a1:	a3 bc e8 01 10       	mov    ds:0x1001e8bc,eax
100071a6:	c7 05 c4 e8 01 10 ab 	mov    DWORD PTR ds:0x1001e8c4,0x100077ab
100071ad:	77 00 10 
100071b0:	c7 05 c8 e8 01 10 eb 	mov    DWORD PTR ds:0x1001e8c8,0x100076eb
100071b7:	76 00 10 
100071ba:	c7 05 cc e8 01 10 93 	mov    DWORD PTR ds:0x1001e8cc,0x10007793
100071c1:	77 00 10 
100071c4:	a3 d0 e8 01 10       	mov    ds:0x1001e8d0,eax
100071c9:	c3                   	ret
100071ca:	8b 4c 24 04          	mov    ecx,DWORD PTR [esp+0x4]
100071ce:	a1 44 eb 0d 10       	mov    eax,ds:0x100deb44
100071d3:	89 0d 44 eb 0d 10    	mov    DWORD PTR ds:0x100deb44,ecx
100071d9:	c3                   	ret
100071da:	cc                   	int3
100071db:	cc                   	int3
100071dc:	55                   	push   ebp
100071dd:	8b ec                	mov    ebp,esp
100071df:	83 c4 f4             	add    esp,0xfffffff4
100071e2:	9b d9 7d fe          	fstcw  WORD PTR [ebp-0x2]
100071e6:	9b                   	fwait
100071e7:	66 8b 45 fe          	mov    ax,WORD PTR [ebp-0x2]
100071eb:	80 cc 0c             	or     ah,0xc
100071ee:	66 89 45 fc          	mov    WORD PTR [ebp-0x4],ax
100071f2:	d9 6d fc             	fldcw  WORD PTR [ebp-0x4]
100071f5:	df 7d f4             	fistp  QWORD PTR [ebp-0xc]
100071f8:	d9 6d fe             	fldcw  WORD PTR [ebp-0x2]
100071fb:	8b 45 f4             	mov    eax,DWORD PTR [ebp-0xc]
100071fe:	8b 55 f8             	mov    edx,DWORD PTR [ebp-0x8]
10007201:	c9                   	leave
10007202:	c3                   	ret
10007203:	55                   	push   ebp
10007204:	8b ec                	mov    ebp,esp
10007206:	83 ec 20             	sub    esp,0x20
10007209:	8b 45 08             	mov    eax,DWORD PTR [ebp+0x8]
1000720c:	56                   	push   esi
1000720d:	89 45 e8             	mov    DWORD PTR [ebp-0x18],eax
