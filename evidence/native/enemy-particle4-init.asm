
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047b040 <.text+0x7a040>:
  47b040:	53                   	push   ebx
  47b041:	55                   	push   ebp
  47b042:	56                   	push   esi
  47b043:	57                   	push   edi
  47b044:	e8 7d 67 f8 ff       	call   0x4017c6
  47b049:	8b 74 24 14          	mov    esi,DWORD PTR [esp+0x14]
  47b04d:	8b 6c 24 18          	mov    ebp,DWORD PTR [esp+0x18]
  47b051:	33 db                	xor    ebx,ebx
  47b053:	89 5e 48             	mov    DWORD PTR [esi+0x48],ebx
  47b056:	8b 45 0c             	mov    eax,DWORD PTR [ebp+0xc]
  47b059:	89 06                	mov    DWORD PTR [esi],eax
  47b05b:	8b 4d 10             	mov    ecx,DWORD PTR [ebp+0x10]
  47b05e:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  47b061:	8b 55 14             	mov    edx,DWORD PTR [ebp+0x14]
  47b064:	dd d8                	fstp   st(0)
  47b066:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  47b069:	89 5e 0c             	mov    DWORD PTR [esi+0xc],ebx
  47b06c:	c7 46 10 33 33 b3 40 	mov    DWORD PTR [esi+0x10],0x40b33333
  47b073:	89 5e 14             	mov    DWORD PTR [esi+0x14],ebx
  47b076:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  47b079:	c7 46 1c bc 74 13 3d 	mov    DWORD PTR [esi+0x1c],0x3d1374bc
  47b080:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  47b083:	c7 46 4c 4b 00 00 00 	mov    DWORD PTR [esi+0x4c],0x4b
  47b08a:	e8 37 67 f8 ff       	call   0x4017c6
  47b08f:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  47b095:	e8 a6 7f 03 00       	call   0x4b3040
  47b09a:	2b c3                	sub    eax,ebx
  47b09c:	0f 84 91 00 00 00    	je     0x47b133
  47b0a2:	48                   	dec    eax
  47b0a3:	74 71                	je     0x47b116
  47b0a5:	48                   	dec    eax
  47b0a6:	74 54                	je     0x47b0fc
  47b0a8:	e8 19 67 f8 ff       	call   0x4017c6
  47b0ad:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b0b3:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  47b0b7:	e8 0a 67 f8 ff       	call   0x4017c6
  47b0bc:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b0c2:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  47b0c6:	e8 fb 66 f8 ff       	call   0x4017c6
  47b0cb:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b0d1:	e8 6a 7f 03 00       	call   0x4b3040
  47b0d6:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  47b0da:	8b f8                	mov    edi,eax
  47b0dc:	81 cf 00 ff ff ff    	or     edi,0xffffff00
  47b0e2:	c1 e7 08             	shl    edi,0x8
  47b0e5:	e8 56 7f 03 00       	call   0x4b3040
  47b0ea:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  47b0ee:	0b f8                	or     edi,eax
  47b0f0:	c1 e7 08             	shl    edi,0x8
  47b0f3:	e8 48 7f 03 00       	call   0x4b3040
  47b0f8:	0b f8                	or     edi,eax
  47b0fa:	eb 3c                	jmp    0x47b138
  47b0fc:	e8 c5 66 f8 ff       	call   0x4017c6
  47b101:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b107:	e8 34 7f 03 00       	call   0x4b3040
  47b10c:	8b f8                	mov    edi,eax
  47b10e:	81 cf 00 64 64 ff    	or     edi,0xff646400
  47b114:	eb 22                	jmp    0x47b138
  47b116:	e8 ab 66 f8 ff       	call   0x4017c6
  47b11b:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47b121:	e8 1a 7f 03 00       	call   0x4b3040
  47b126:	8b f8                	mov    edi,eax
  47b128:	c1 e7 08             	shl    edi,0x8
  47b12b:	81 cf 64 00 64 ff    	or     edi,0xff640064
  47b131:	eb 05                	jmp    0x47b138
  47b133:	bf 64 64 ff ff       	mov    edi,0xffff6464
  47b138:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47b13b:	89 7e 44             	mov    DWORD PTR [esi+0x44],edi
  47b13e:	83 f8 ff             	cmp    eax,0xffffffff
  47b141:	75 26                	jne    0x47b169
  47b143:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47b14a:	a1 04 cc 58 00       	mov    eax,ds:0x58cc04
  47b14f:	8b 4d 4c             	mov    ecx,DWORD PTR [ebp+0x4c]
  47b152:	50                   	push   eax
  47b153:	51                   	push   ecx
  47b154:	e8 24 78 f8 ff       	call   0x40297d
  47b159:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47b15c:	89 58 34             	mov    DWORD PTR [eax+0x34],ebx
  47b15f:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  47b162:	83 c4 08             	add    esp,0x8
  47b165:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  47b169:	5f                   	pop    edi
  47b16a:	5e                   	pop    esi
  47b16b:	5d                   	pop    ebp
  47b16c:	5b                   	pop    ebx
  47b16d:	c3                   	ret
  47b16e:	90                   	nop
  47b16f:	90                   	nop
  47b170:	cc                   	int3
  47b171:	cc                   	int3
  47b172:	cc                   	int3
  47b173:	cc                   	int3
  47b174:	cc                   	int3
  47b175:	cc                   	int3
  47b176:	cc                   	int3
  47b177:	cc                   	int3
  47b178:	cc                   	int3
  47b179:	cc                   	int3
  47b17a:	cc                   	int3
  47b17b:	cc                   	int3
  47b17c:	cc                   	int3
  47b17d:	cc                   	int3
  47b17e:	cc                   	int3
  47b17f:	cc                   	int3
  47b180:	cc                   	int3
  47b181:	cc                   	int3
  47b182:	cc                   	int3
  47b183:	cc                   	int3
  47b184:	cc                   	int3
  47b185:	cc                   	int3
  47b186:	cc                   	int3
  47b187:	cc                   	int3
  47b188:	cc                   	int3
  47b189:	cc                   	int3
  47b18a:	cc                   	int3
  47b18b:	cc                   	int3
  47b18c:	cc                   	int3
  47b18d:	cc                   	int3
  47b18e:	cc                   	int3
  47b18f:	cc                   	int3
  47b190:	cc                   	int3
  47b191:	cc                   	int3
  47b192:	cc                   	int3
  47b193:	cc                   	int3
  47b194:	cc                   	int3
  47b195:	cc                   	int3
  47b196:	cc                   	int3
  47b197:	cc                   	int3
  47b198:	cc                   	int3
  47b199:	cc                   	int3
  47b19a:	cc                   	int3
  47b19b:	cc                   	int3
  47b19c:	cc                   	int3
  47b19d:	cc                   	int3
  47b19e:	cc                   	int3
  47b19f:	cc                   	int3
  47b1a0:	cc                   	int3
  47b1a1:	cc                   	int3
  47b1a2:	cc                   	int3
  47b1a3:	cc                   	int3
  47b1a4:	cc                   	int3
  47b1a5:	cc                   	int3
  47b1a6:	cc                   	int3
  47b1a7:	cc                   	int3
  47b1a8:	cc                   	int3
  47b1a9:	cc                   	int3
  47b1aa:	cc                   	int3
  47b1ab:	cc                   	int3
  47b1ac:	cc                   	int3
  47b1ad:	cc                   	int3
  47b1ae:	cc                   	int3
  47b1af:	cc                   	int3
  47b1b0:	cc                   	int3
  47b1b1:	cc                   	int3
  47b1b2:	cc                   	int3
  47b1b3:	cc                   	int3
  47b1b4:	cc                   	int3
  47b1b5:	cc                   	int3
  47b1b6:	cc                   	int3
  47b1b7:	cc                   	int3
  47b1b8:	cc                   	int3
  47b1b9:	cc                   	int3
  47b1ba:	cc                   	int3
  47b1bb:	cc                   	int3
  47b1bc:	cc                   	int3
  47b1bd:	cc                   	int3
  47b1be:	cc                   	int3
  47b1bf:	cc                   	int3
