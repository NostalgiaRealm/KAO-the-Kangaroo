
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048e030 <.text+0x8d030>:
  48e030:	83 ec 18             	sub    esp,0x18
  48e033:	53                   	push   ebx
  48e034:	56                   	push   esi
  48e035:	8b 74 24 24          	mov    esi,DWORD PTR [esp+0x24]
  48e039:	57                   	push   edi
  48e03a:	33 ff                	xor    edi,edi
  48e03c:	8b 06                	mov    eax,DWORD PTR [esi]
  48e03e:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  48e041:	3b c1                	cmp    eax,ecx
  48e043:	7d 33                	jge    0x48e078
  48e045:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  48e04b:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  48e051:	3b ca                	cmp    ecx,edx
  48e053:	7e 23                	jle    0x48e078
  48e055:	8b 5e 14             	mov    ebx,DWORD PTR [esi+0x14]
  48e058:	8d 04 40             	lea    eax,[eax+eax*2]
  48e05b:	c1 e0 05             	shl    eax,0x5
  48e05e:	8d 56 1c             	lea    edx,[esi+0x1c]
  48e061:	03 c3                	add    eax,ebx
  48e063:	52                   	push   edx
  48e064:	50                   	push   eax
  48e065:	e8 0d 36 f7 ff       	call   0x401677
  48e06a:	8b 06                	mov    eax,DWORD PTR [esi]
  48e06c:	83 c4 08             	add    esp,0x8
  48e06f:	40                   	inc    eax
  48e070:	89 be 94 00 00 00    	mov    DWORD PTR [esi+0x94],edi
  48e076:	89 06                	mov    DWORD PTR [esi],eax
  48e078:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  48e07e:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  48e084:	8b 06                	mov    eax,DWORD PTR [esi]
  48e086:	42                   	inc    edx
  48e087:	41                   	inc    ecx
  48e088:	3b c7                	cmp    eax,edi
  48e08a:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  48e090:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  48e096:	89 7c 24 28          	mov    DWORD PTR [esp+0x28],edi
  48e09a:	89 7c 24 10          	mov    DWORD PTR [esp+0x10],edi
  48e09e:	0f 86 7d 01 00 00    	jbe    0x48e221
  48e0a4:	55                   	push   ebp
  48e0a5:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48e0a8:	03 c7                	add    eax,edi
  48e0aa:	d9 00                	fld    DWORD PTR [eax]
  48e0ac:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  48e0af:	d9 18                	fstp   DWORD PTR [eax]
  48e0b1:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48e0b4:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  48e0b7:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  48e0ba:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48e0bd:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  48e0c0:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  48e0c3:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48e0c6:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  48e0c9:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  48e0cc:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48e0cf:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  48e0d2:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  48e0d5:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48e0d8:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  48e0db:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  48e0de:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  48e0e1:	41                   	inc    ecx
  48e0e2:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  48e0e5:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48e0e8:	d9 44 39 40          	fld    DWORD PTR [ecx+edi*1+0x40]
  48e0ec:	dc 1d 30 72 4c 00    	fcomp  QWORD PTR ds:0x4c7230
  48e0f2:	8d 4c 39 40          	lea    ecx,[ecx+edi*1+0x40]
  48e0f6:	df e0                	fnstsw ax
  48e0f8:	f6 c4 41             	test   ah,0x41
  48e0fb:	75 08                	jne    0x48e105
  48e0fd:	c7 01 00 00 80 3f    	mov    DWORD PTR [ecx],0x3f800000
  48e103:	eb 0a                	jmp    0x48e10f
  48e105:	d9 01                	fld    DWORD PTR [ecx]
  48e107:	dc 05 90 72 4c 00    	fadd   QWORD PTR ds:0x4c7290
  48e10d:	d9 19                	fstp   DWORD PTR [ecx]
  48e10f:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48e112:	8d 04 3a             	lea    eax,[edx+edi*1]
  48e115:	8b c8                	mov    ecx,eax
  48e117:	8b 11                	mov    edx,DWORD PTR [ecx]
  48e119:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  48e11d:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  48e120:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  48e124:	8b 50 4c             	mov    edx,DWORD PTR [eax+0x4c]
  48e127:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  48e12a:	89 54 24 18          	mov    DWORD PTR [esp+0x18],edx
  48e12e:	89 4c 24 24          	mov    DWORD PTR [esp+0x24],ecx
  48e132:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  48e135:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  48e139:	3b ca                	cmp    ecx,edx
  48e13b:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  48e13f:	da 74 24 18          	fidiv  DWORD PTR [esp+0x18]
  48e143:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48e149:	d8 48 40             	fmul   DWORD PTR [eax+0x40]
  48e14c:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48e152:	db 44 24 10          	fild   DWORD PTR [esp+0x10]
  48e156:	dc 0d f8 78 4c 00    	fmul   QWORD PTR ds:0x4c78f8
  48e15c:	dc 05 f0 71 4c 00    	fadd   QWORD PTR ds:0x4c71f0
  48e162:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  48e168:	7c 19                	jl     0x48e183
  48e16a:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  48e16e:	dd d8                	fstp   st(0)
  48e170:	dd d8                	fstp   st(0)
  48e172:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48e178:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  48e17e:	41                   	inc    ecx
  48e17f:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
  48e183:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48e186:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  48e189:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  48e18c:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48e18f:	8b 6c 3a 44          	mov    ebp,DWORD PTR [edx+edi*1+0x44]
  48e193:	8d 1c 3a             	lea    ebx,[edx+edi*1]
  48e196:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  48e19c:	e8 9f 4e 02 00       	call   0x4b3040
  48e1a1:	c1 e0 18             	shl    eax,0x18
  48e1a4:	0b e8                	or     ebp,eax
  48e1a6:	8b 43 54             	mov    eax,DWORD PTR [ebx+0x54]
  48e1a9:	8b 5c 24 1c          	mov    ebx,DWORD PTR [esp+0x1c]
  48e1ad:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  48e1b0:	8b 6c 24 14          	mov    ebp,DWORD PTR [esp+0x14]
  48e1b4:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48e1b7:	8b d5                	mov    edx,ebp
  48e1b9:	83 e2 01             	and    edx,0x1
  48e1bc:	8d 04 39             	lea    eax,[ecx+edi*1]
  48e1bf:	8d 4c 12 ff          	lea    ecx,[edx+edx*1-0x1]
  48e1c3:	33 d2                	xor    edx,edx
  48e1c5:	0f af 48 48          	imul   ecx,DWORD PTR [eax+0x48]
  48e1c9:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48e1cc:	8a f1                	mov    dh,cl
  48e1ce:	8b ca                	mov    ecx,edx
  48e1d0:	8d 50 0c             	lea    edx,[eax+0xc]
  48e1d3:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  48e1d7:	89 1a                	mov    DWORD PTR [edx],ebx
  48e1d9:	8b 5c 24 20          	mov    ebx,DWORD PTR [esp+0x20]
  48e1dd:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  48e1e0:	8b 5c 24 24          	mov    ebx,DWORD PTR [esp+0x24]
  48e1e4:	89 5a 08             	mov    DWORD PTR [edx+0x8],ebx
  48e1e7:	33 d2                	xor    edx,edx
  48e1e9:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  48e1ef:	66 89 50 38          	mov    WORD PTR [eax+0x38],dx
  48e1f3:	0f 94 c1             	sete   cl
  48e1f6:	66 89 50 3a          	mov    WORD PTR [eax+0x3a],dx
  48e1fa:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  48e1fd:	80 e1 01             	and    cl,0x1
  48e200:	80 e2 ef             	and    dl,0xef
  48e203:	c0 e1 04             	shl    cl,0x4
  48e206:	0a ca                	or     cl,dl
  48e208:	83 c7 60             	add    edi,0x60
  48e20b:	80 c9 0c             	or     cl,0xc
  48e20e:	45                   	inc    ebp
  48e20f:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  48e212:	8b 06                	mov    eax,DWORD PTR [esi]
  48e214:	3b e8                	cmp    ebp,eax
  48e216:	89 6c 24 14          	mov    DWORD PTR [esp+0x14],ebp
  48e21a:	0f 82 85 fe ff ff    	jb     0x48e0a5
  48e220:	5d                   	pop    ebp
  48e221:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
  48e225:	8b 0e                	mov    ecx,DWORD PTR [esi]
  48e227:	3b c1                	cmp    eax,ecx
  48e229:	7c 0b                	jl     0x48e236
  48e22b:	6a 01                	push   0x1
  48e22d:	56                   	push   esi
  48e22e:	e8 dc 32 f7 ff       	call   0x40150f
  48e233:	83 c4 08             	add    esp,0x8
  48e236:	5f                   	pop    edi
  48e237:	5e                   	pop    esi
  48e238:	5b                   	pop    ebx
  48e239:	83 c4 18             	add    esp,0x18
  48e23c:	c3                   	ret
  48e23d:	90                   	nop
  48e23e:	90                   	nop
  48e23f:	90                   	nop
  48e240:	cc                   	int3
  48e241:	cc                   	int3
  48e242:	cc                   	int3
  48e243:	cc                   	int3
  48e244:	cc                   	int3
  48e245:	cc                   	int3
  48e246:	cc                   	int3
  48e247:	cc                   	int3
  48e248:	cc                   	int3
  48e249:	cc                   	int3
  48e24a:	cc                   	int3
  48e24b:	cc                   	int3
  48e24c:	cc                   	int3
  48e24d:	cc                   	int3
  48e24e:	cc                   	int3
  48e24f:	cc                   	int3
  48e250:	cc                   	int3
  48e251:	cc                   	int3
  48e252:	cc                   	int3
  48e253:	cc                   	int3
  48e254:	cc                   	int3
  48e255:	cc                   	int3
  48e256:	cc                   	int3
  48e257:	cc                   	int3
  48e258:	cc                   	int3
  48e259:	cc                   	int3
  48e25a:	cc                   	int3
  48e25b:	cc                   	int3
  48e25c:	cc                   	int3
  48e25d:	cc                   	int3
  48e25e:	cc                   	int3
  48e25f:	cc                   	int3
  48e260:	cc                   	int3
  48e261:	cc                   	int3
  48e262:	cc                   	int3
  48e263:	cc                   	int3
  48e264:	cc                   	int3
  48e265:	cc                   	int3
  48e266:	cc                   	int3
  48e267:	cc                   	int3
  48e268:	cc                   	int3
  48e269:	cc                   	int3
  48e26a:	cc                   	int3
  48e26b:	cc                   	int3
  48e26c:	cc                   	int3
  48e26d:	cc                   	int3
  48e26e:	cc                   	int3
  48e26f:	cc                   	int3
  48e270:	cc                   	int3
  48e271:	cc                   	int3
  48e272:	cc                   	int3
  48e273:	cc                   	int3
  48e274:	cc                   	int3
  48e275:	cc                   	int3
  48e276:	cc                   	int3
  48e277:	cc                   	int3
  48e278:	cc                   	int3
  48e279:	cc                   	int3
  48e27a:	cc                   	int3
  48e27b:	cc                   	int3
  48e27c:	cc                   	int3
  48e27d:	cc                   	int3
  48e27e:	cc                   	int3
  48e27f:	cc                   	int3
  48e280:	cc                   	int3
  48e281:	cc                   	int3
  48e282:	cc                   	int3
  48e283:	cc                   	int3
  48e284:	cc                   	int3
  48e285:	cc                   	int3
  48e286:	cc                   	int3
  48e287:	cc                   	int3
  48e288:	cc                   	int3
  48e289:	cc                   	int3
  48e28a:	cc                   	int3
  48e28b:	cc                   	int3
  48e28c:	cc                   	int3
  48e28d:	cc                   	int3
  48e28e:	cc                   	int3
  48e28f:	cc                   	int3
  48e290:	cc                   	int3
  48e291:	cc                   	int3
  48e292:	cc                   	int3
  48e293:	cc                   	int3
  48e294:	cc                   	int3
  48e295:	cc                   	int3
  48e296:	cc                   	int3
  48e297:	cc                   	int3
  48e298:	cc                   	int3
  48e299:	cc                   	int3
  48e29a:	cc                   	int3
  48e29b:	cc                   	int3
  48e29c:	cc                   	int3
  48e29d:	cc                   	int3
  48e29e:	cc                   	int3
  48e29f:	cc                   	int3
  48e2a0:	cc                   	int3
  48e2a1:	cc                   	int3
  48e2a2:	cc                   	int3
  48e2a3:	cc                   	int3
  48e2a4:	cc                   	int3
  48e2a5:	cc                   	int3
  48e2a6:	cc                   	int3
  48e2a7:	cc                   	int3
  48e2a8:	cc                   	int3
  48e2a9:	cc                   	int3
  48e2aa:	cc                   	int3
  48e2ab:	cc                   	int3
  48e2ac:	cc                   	int3
  48e2ad:	cc                   	int3
  48e2ae:	cc                   	int3
  48e2af:	cc                   	int3
  48e2b0:	cc                   	int3
  48e2b1:	cc                   	int3
  48e2b2:	cc                   	int3
  48e2b3:	cc                   	int3
  48e2b4:	cc                   	int3
  48e2b5:	cc                   	int3
  48e2b6:	cc                   	int3
  48e2b7:	cc                   	int3
  48e2b8:	cc                   	int3
  48e2b9:	cc                   	int3
  48e2ba:	cc                   	int3
  48e2bb:	cc                   	int3
  48e2bc:	cc                   	int3
  48e2bd:	cc                   	int3
  48e2be:	cc                   	int3
  48e2bf:	cc                   	int3
  48e2c0:	cc                   	int3
  48e2c1:	cc                   	int3
  48e2c2:	cc                   	int3
  48e2c3:	cc                   	int3
  48e2c4:	cc                   	int3
  48e2c5:	cc                   	int3
  48e2c6:	cc                   	int3
  48e2c7:	cc                   	int3
  48e2c8:	cc                   	int3
  48e2c9:	cc                   	int3
  48e2ca:	cc                   	int3
  48e2cb:	cc                   	int3
  48e2cc:	cc                   	int3
  48e2cd:	cc                   	int3
  48e2ce:	cc                   	int3
  48e2cf:	cc                   	int3
