
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

100060b0 <.text+0x50b0>:
100060b0:	57                   	push   edi
100060b1:	bf 01 00 00 00       	mov    edi,0x1
100060b6:	b8 78 1f 03 10       	mov    eax,0x10031f78
100060bb:	83 38 00             	cmp    DWORD PTR [eax],0x0
100060be:	74 22                	je     0x100060e2
100060c0:	05 34 02 00 00       	add    eax,0x234
100060c5:	47                   	inc    edi
100060c6:	3d 44 ed 0b 10       	cmp    eax,0x100bed44
100060cb:	72 ee                	jb     0x100060bb
100060cd:	8b 15 30 e1 0d 10    	mov    edx,DWORD PTR ds:0x100de130
100060d3:	68 90 e5 01 10       	push   0x1001e590
100060d8:	ff 52 0c             	call   DWORD PTR [edx+0xc]
100060db:	83 c4 04             	add    esp,0x4
100060de:	33 c0                	xor    eax,eax
100060e0:	5f                   	pop    edi
100060e1:	c3                   	ret
100060e2:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
100060e6:	56                   	push   esi
100060e7:	85 c0                	test   eax,eax
100060e9:	8d 04 7f             	lea    eax,[edi+edi*2]
100060ec:	74 42                	je     0x10006130
100060ee:	c1 e0 04             	shl    eax,0x4
100060f1:	2b c7                	sub    eax,edi
100060f3:	8d 34 40             	lea    esi,[eax+eax*2]
100060f6:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
100060fa:	0f af 44 24 10       	imul   eax,DWORD PTR [esp+0x10]
100060ff:	50                   	push   eax
10006100:	c1 e6 02             	shl    esi,0x2
10006103:	e8 9e 11 00 00       	call   0x100072a6
10006108:	68 00 04 00 00       	push   0x400
1000610d:	89 86 38 1d 03 10    	mov    DWORD PTR [esi+0x10031d38],eax
10006113:	e8 8e 11 00 00       	call   0x100072a6
10006118:	83 c4 08             	add    esp,0x8
1000611b:	89 86 3c 1d 03 10    	mov    DWORD PTR [esi+0x10031d3c],eax
10006121:	c7 86 44 1d 03 10 01 	mov    DWORD PTR [esi+0x10031d44],0x1
10006128:	00 00 00 
1000612b:	8b c7                	mov    eax,edi
1000612d:	5e                   	pop    esi
1000612e:	5f                   	pop    edi
1000612f:	c3                   	ret
10006130:	8b 4c 24 0c          	mov    ecx,DWORD PTR [esp+0xc]
10006134:	0f af 4c 24 10       	imul   ecx,DWORD PTR [esp+0x10]
10006139:	c1 e0 04             	shl    eax,0x4
1000613c:	2b c7                	sub    eax,edi
1000613e:	c1 e1 02             	shl    ecx,0x2
10006141:	8d 34 40             	lea    esi,[eax+eax*2]
10006144:	51                   	push   ecx
10006145:	c1 e6 02             	shl    esi,0x2
10006148:	e8 59 11 00 00       	call   0x100072a6
1000614d:	83 c4 04             	add    esp,0x4
10006150:	89 86 38 1d 03 10    	mov    DWORD PTR [esi+0x10031d38],eax
10006156:	c7 86 3c 1d 03 10 00 	mov    DWORD PTR [esi+0x10031d3c],0x0
1000615d:	00 00 00 
10006160:	c7 86 44 1d 03 10 01 	mov    DWORD PTR [esi+0x10031d44],0x1
10006167:	00 00 00 
1000616a:	8b c7                	mov    eax,edi
1000616c:	5e                   	pop    esi
1000616d:	5f                   	pop    edi
1000616e:	c3                   	ret
1000616f:	90                   	nop
10006170:	cc                   	int3
10006171:	cc                   	int3
10006172:	cc                   	int3
10006173:	cc                   	int3
10006174:	cc                   	int3
10006175:	cc                   	int3
10006176:	cc                   	int3
10006177:	cc                   	int3
10006178:	cc                   	int3
10006179:	cc                   	int3
1000617a:	cc                   	int3
1000617b:	cc                   	int3
1000617c:	cc                   	int3
1000617d:	cc                   	int3
1000617e:	cc                   	int3
1000617f:	cc                   	int3
10006180:	cc                   	int3
10006181:	cc                   	int3
10006182:	cc                   	int3
10006183:	cc                   	int3
10006184:	cc                   	int3
10006185:	cc                   	int3
10006186:	cc                   	int3
10006187:	cc                   	int3
10006188:	cc                   	int3
10006189:	cc                   	int3
1000618a:	cc                   	int3
1000618b:	cc                   	int3
1000618c:	cc                   	int3
1000618d:	cc                   	int3
1000618e:	cc                   	int3
1000618f:	cc                   	int3
10006190:	cc                   	int3
10006191:	cc                   	int3
10006192:	cc                   	int3
10006193:	cc                   	int3
10006194:	cc                   	int3
10006195:	cc                   	int3
10006196:	cc                   	int3
10006197:	cc                   	int3
10006198:	cc                   	int3
10006199:	cc                   	int3
1000619a:	cc                   	int3
1000619b:	cc                   	int3
1000619c:	cc                   	int3
1000619d:	cc                   	int3
1000619e:	cc                   	int3
1000619f:	cc                   	int3
100061a0:	55                   	push   ebp
100061a1:	8b ec                	mov    ebp,esp
100061a3:	8b 4d 08             	mov    ecx,DWORD PTR [ebp+0x8]
100061a6:	56                   	push   esi
100061a7:	57                   	push   edi
100061a8:	33 ff                	xor    edi,edi
100061aa:	8d 04 49             	lea    eax,[ecx+ecx*2]
100061ad:	c1 e0 04             	shl    eax,0x4
100061b0:	2b c1                	sub    eax,ecx
100061b2:	8d 34 40             	lea    esi,[eax+eax*2]
100061b5:	c1 e6 02             	shl    esi,0x2
100061b8:	39 be 44 1d 03 10    	cmp    DWORD PTR [esi+0x10031d44],edi
100061be:	75 01                	jne    0x100061c1
100061c0:	cc                   	int3
100061c1:	8b 86 38 1d 03 10    	mov    eax,DWORD PTR [esi+0x10031d38]
100061c7:	3b c7                	cmp    eax,edi
100061c9:	74 09                	je     0x100061d4
100061cb:	50                   	push   eax
100061cc:	e8 0f 12 00 00       	call   0x100073e0
100061d1:	83 c4 04             	add    esp,0x4
100061d4:	8b 86 3c 1d 03 10    	mov    eax,DWORD PTR [esi+0x10031d3c]
100061da:	3b c7                	cmp    eax,edi
100061dc:	74 09                	je     0x100061e7
100061de:	50                   	push   eax
100061df:	e8 fc 11 00 00       	call   0x100073e0
100061e4:	83 c4 04             	add    esp,0x4
100061e7:	8b 86 30 1d 03 10    	mov    eax,DWORD PTR [esi+0x10031d30]
100061ed:	3b c7                	cmp    eax,edi
100061ef:	74 0c                	je     0x100061fd
100061f1:	8b 08                	mov    ecx,DWORD PTR [eax]
100061f3:	50                   	push   eax
100061f4:	ff 51 08             	call   DWORD PTR [ecx+0x8]
100061f7:	89 be 30 1d 03 10    	mov    DWORD PTR [esi+0x10031d30],edi
100061fd:	8b 86 34 1d 03 10    	mov    eax,DWORD PTR [esi+0x10031d34]
10006203:	3b c7                	cmp    eax,edi
10006205:	74 0c                	je     0x10006213
10006207:	8b 10                	mov    edx,DWORD PTR [eax]
10006209:	50                   	push   eax
1000620a:	ff 52 08             	call   DWORD PTR [edx+0x8]
1000620d:	89 be 34 1d 03 10    	mov    DWORD PTR [esi+0x10031d34],edi
10006213:	8b 86 58 1f 03 10    	mov    eax,DWORD PTR [esi+0x10031f58]
10006219:	3b c7                	cmp    eax,edi
1000621b:	74 0f                	je     0x1000622c
1000621d:	50                   	push   eax
1000621e:	e8 bd 11 00 00       	call   0x100073e0
10006223:	83 c4 04             	add    esp,0x4
10006226:	89 be 58 1f 03 10    	mov    DWORD PTR [esi+0x10031f58],edi
1000622c:	8b 86 5c 1f 03 10    	mov    eax,DWORD PTR [esi+0x10031f5c]
10006232:	3b c7                	cmp    eax,edi
10006234:	74 0f                	je     0x10006245
10006236:	50                   	push   eax
10006237:	e8 a4 11 00 00       	call   0x100073e0
1000623c:	83 c4 04             	add    esp,0x4
1000623f:	89 be 5c 1f 03 10    	mov    DWORD PTR [esi+0x10031f5c],edi
10006245:	89 be 44 1d 03 10    	mov    DWORD PTR [esi+0x10031d44],edi
1000624b:	5f                   	pop    edi
1000624c:	5e                   	pop    esi
1000624d:	5d                   	pop    ebp
1000624e:	c3                   	ret
1000624f:	90                   	nop
10006250:	cc                   	int3
10006251:	cc                   	int3
10006252:	cc                   	int3
10006253:	cc                   	int3
10006254:	cc                   	int3
10006255:	cc                   	int3
10006256:	cc                   	int3
10006257:	cc                   	int3
10006258:	cc                   	int3
10006259:	cc                   	int3
1000625a:	cc                   	int3
1000625b:	cc                   	int3
1000625c:	cc                   	int3
1000625d:	cc                   	int3
1000625e:	cc                   	int3
1000625f:	cc                   	int3
10006260:	cc                   	int3
10006261:	cc                   	int3
10006262:	cc                   	int3
10006263:	cc                   	int3
10006264:	cc                   	int3
10006265:	cc                   	int3
10006266:	cc                   	int3
10006267:	cc                   	int3
10006268:	cc                   	int3
10006269:	cc                   	int3
1000626a:	cc                   	int3
1000626b:	cc                   	int3
1000626c:	cc                   	int3
1000626d:	cc                   	int3
1000626e:	cc                   	int3
1000626f:	cc                   	int3
10006270:	cc                   	int3
10006271:	cc                   	int3
10006272:	cc                   	int3
10006273:	cc                   	int3
10006274:	cc                   	int3
10006275:	cc                   	int3
10006276:	cc                   	int3
10006277:	cc                   	int3
10006278:	cc                   	int3
10006279:	cc                   	int3
1000627a:	cc                   	int3
1000627b:	cc                   	int3
1000627c:	cc                   	int3
1000627d:	cc                   	int3
1000627e:	cc                   	int3
1000627f:	cc                   	int3
10006280:	83 ec 20             	sub    esp,0x20
10006283:	33 c0                	xor    eax,eax
10006285:	8d 54 24 04          	lea    edx,[esp+0x4]
10006289:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
1000628d:	52                   	push   edx
1000628e:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
10006292:	8d 54 24 10          	lea    edx,[esp+0x10]
10006296:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
1000629a:	52                   	push   edx
1000629b:	89 44 24 24          	mov    DWORD PTR [esp+0x24],eax
1000629f:	a1 34 ed 0b 10       	mov    eax,ds:0x100bed34
100062a4:	8d 54 24 18          	lea    edx,[esp+0x18]
100062a8:	c7 44 24 18 00 10 00 	mov    DWORD PTR [esp+0x18],0x1000
100062af:	00 
100062b0:	8b 08                	mov    ecx,DWORD PTR [eax]
100062b2:	52                   	push   edx
100062b3:	50                   	push   eax
100062b4:	ff 51 5c             	call   DWORD PTR [ecx+0x5c]
100062b7:	85 c0                	test   eax,eax
100062b9:	7d 10                	jge    0x100062cb
100062bb:	a1 30 e1 0d 10       	mov    eax,ds:0x100de130
100062c0:	68 0c e6 01 10       	push   0x1001e60c
100062c5:	ff 50 0c             	call   DWORD PTR [eax+0xc]
100062c8:	83 c4 04             	add    esp,0x4
100062cb:	53                   	push   ebx
100062cc:	55                   	push   ebp
100062cd:	8b 6c 24 2c          	mov    ebp,DWORD PTR [esp+0x2c]
100062d1:	56                   	push   esi
100062d2:	57                   	push   edi
100062d3:	33 ff                	xor    edi,edi
100062d5:	33 db                	xor    ebx,ebx
100062d7:	be 60 1f 03 10       	mov    esi,0x10031f60
100062dc:	8b 86 e4 fd ff ff    	mov    eax,DWORD PTR [esi-0x21c]
100062e2:	85 c0                	test   eax,eax
100062e4:	74 46                	je     0x1000632c
100062e6:	83 3e 00             	cmp    DWORD PTR [esi],0x0
100062e9:	74 04                	je     0x100062ef
100062eb:	85 ed                	test   ebp,ebp
100062ed:	74 3d                	je     0x1000632c
100062ef:	8b 46 f8             	mov    eax,DWORD PTR [esi-0x8]
100062f2:	85 c0                	test   eax,eax
100062f4:	74 2d                	je     0x10006323
100062f6:	8b 46 fc             	mov    eax,DWORD PTR [esi-0x4]
100062f9:	85 c0                	test   eax,eax
100062fb:	74 16                	je     0x10006313
100062fd:	8b 8e e8 fd ff ff    	mov    ecx,DWORD PTR [esi-0x218]
10006303:	0f af 8e ec fd ff ff 	imul   ecx,DWORD PTR [esi-0x214]
1000630a:	8d bc 0f 00 04 00 00 	lea    edi,[edi+ecx*1+0x400]
10006311:	eb 10                	jmp    0x10006323
10006313:	8b 96 e8 fd ff ff    	mov    edx,DWORD PTR [esi-0x218]
10006319:	0f af 96 ec fd ff ff 	imul   edx,DWORD PTR [esi-0x214]
10006320:	8d 3c 97             	lea    edi,[edi+edx*4]
10006323:	53                   	push   ebx
10006324:	e8 e1 ac ff ff       	call   0x1000100a
10006329:	83 c4 04             	add    esp,0x4
1000632c:	81 c6 34 02 00 00    	add    esi,0x234
10006332:	43                   	inc    ebx
10006333:	81 fe 60 ef 0b 10    	cmp    esi,0x100bef60
10006339:	72 a1                	jb     0x100062dc
1000633b:	33 c0                	xor    eax,eax
1000633d:	8d 54 24 10          	lea    edx,[esp+0x10]
10006341:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
10006345:	52                   	push   edx
10006346:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
1000634a:	8d 54 24 1c          	lea    edx,[esp+0x1c]
1000634e:	89 44 24 2c          	mov    DWORD PTR [esp+0x2c],eax
10006352:	52                   	push   edx
10006353:	89 44 24 34          	mov    DWORD PTR [esp+0x34],eax
10006357:	a1 34 ed 0b 10       	mov    eax,ds:0x100bed34
1000635c:	8d 54 24 28          	lea    edx,[esp+0x28]
10006360:	c7 44 24 28 00 10 00 	mov    DWORD PTR [esp+0x28],0x1000
10006367:	00 
10006368:	8b 08                	mov    ecx,DWORD PTR [eax]
1000636a:	52                   	push   edx
1000636b:	50                   	push   eax
1000636c:	ff 51 5c             	call   DWORD PTR [ecx+0x5c]
1000636f:	85 c0                	test   eax,eax
10006371:	7d 10                	jge    0x10006383
10006373:	a1 30 e1 0d 10       	mov    eax,ds:0x100de130
10006378:	68 0c e6 01 10       	push   0x1001e60c
1000637d:	ff 50 0c             	call   DWORD PTR [eax+0xc]
10006380:	83 c4 04             	add    esp,0x4
10006383:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
10006387:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]
1000638b:	8b d0                	mov    edx,eax
1000638d:	2b d1                	sub    edx,ecx
1000638f:	c1 ef 0a             	shr    edi,0xa
10006392:	c1 ea 0a             	shr    edx,0xa
10006395:	57                   	push   edi
10006396:	52                   	push   edx
10006397:	8b 54 24 20          	mov    edx,DWORD PTR [esp+0x20]
1000639b:	c1 ea 0a             	shr    edx,0xa
1000639e:	c1 e8 0a             	shr    eax,0xa
100063a1:	52                   	push   edx
100063a2:	50                   	push   eax
100063a3:	8b 44 24 2c          	mov    eax,DWORD PTR [esp+0x2c]
100063a7:	c1 e8 0a             	shr    eax,0xa
100063aa:	c1 e9 0a             	shr    ecx,0xa
100063ad:	50                   	push   eax
100063ae:	51                   	push   ecx
100063af:	8b 0d 30 e1 0d 10    	mov    ecx,DWORD PTR ds:0x100de130
100063b5:	68 c8 e5 01 10       	push   0x1001e5c8
100063ba:	ff 51 08             	call   DWORD PTR [ecx+0x8]
100063bd:	a1 38 ed 0b 10       	mov    eax,ds:0x100bed38
100063c2:	83 c4 1c             	add    esp,0x1c
100063c5:	8b 10                	mov    edx,DWORD PTR [eax]
100063c7:	50                   	push   eax
100063c8:	ff 52 2c             	call   DWORD PTR [edx+0x2c]
100063cb:	5f                   	pop    edi
100063cc:	5e                   	pop    esi
100063cd:	5d                   	pop    ebp
100063ce:	5b                   	pop    ebx
100063cf:	83 c4 20             	add    esp,0x20
100063d2:	c3                   	ret
100063d3:	90                   	nop
100063d4:	90                   	nop
100063d5:	90                   	nop
100063d6:	90                   	nop
100063d7:	90                   	nop
100063d8:	90                   	nop
100063d9:	90                   	nop
100063da:	90                   	nop
100063db:	90                   	nop
100063dc:	90                   	nop
100063dd:	90                   	nop
100063de:	90                   	nop
100063df:	90                   	nop
100063e0:	cc                   	int3
100063e1:	cc                   	int3
100063e2:	cc                   	int3
100063e3:	cc                   	int3
100063e4:	cc                   	int3
100063e5:	cc                   	int3
100063e6:	cc                   	int3
100063e7:	cc                   	int3
100063e8:	cc                   	int3
100063e9:	cc                   	int3
100063ea:	cc                   	int3
100063eb:	cc                   	int3
100063ec:	cc                   	int3
100063ed:	cc                   	int3
100063ee:	cc                   	int3
100063ef:	cc                   	int3
100063f0:	cc                   	int3
100063f1:	cc                   	int3
100063f2:	cc                   	int3
100063f3:	cc                   	int3
100063f4:	cc                   	int3
100063f5:	cc                   	int3
100063f6:	cc                   	int3
100063f7:	cc                   	int3
100063f8:	cc                   	int3
100063f9:	cc                   	int3
100063fa:	cc                   	int3
100063fb:	cc                   	int3
100063fc:	cc                   	int3
100063fd:	cc                   	int3
100063fe:	cc                   	int3
100063ff:	cc                   	int3
10006400:	cc                   	int3
10006401:	cc                   	int3
10006402:	cc                   	int3
10006403:	cc                   	int3
10006404:	cc                   	int3
10006405:	cc                   	int3
10006406:	cc                   	int3
10006407:	cc                   	int3
10006408:	cc                   	int3
10006409:	cc                   	int3
1000640a:	cc                   	int3
1000640b:	cc                   	int3
1000640c:	cc                   	int3
1000640d:	cc                   	int3
1000640e:	cc                   	int3
1000640f:	cc                   	int3
10006410:	cc                   	int3
10006411:	cc                   	int3
10006412:	cc                   	int3
10006413:	cc                   	int3
10006414:	cc                   	int3
10006415:	cc                   	int3
10006416:	cc                   	int3
10006417:	cc                   	int3
10006418:	cc                   	int3
10006419:	cc                   	int3
1000641a:	cc                   	int3
1000641b:	cc                   	int3
1000641c:	cc                   	int3
1000641d:	cc                   	int3
1000641e:	cc                   	int3
1000641f:	cc                   	int3
10006420:	cc                   	int3
10006421:	cc                   	int3
10006422:	cc                   	int3
10006423:	cc                   	int3
10006424:	cc                   	int3
10006425:	cc                   	int3
10006426:	cc                   	int3
10006427:	cc                   	int3
10006428:	cc                   	int3
10006429:	cc                   	int3
1000642a:	cc                   	int3
1000642b:	cc                   	int3
1000642c:	cc                   	int3
1000642d:	cc                   	int3
1000642e:	cc                   	int3
1000642f:	cc                   	int3
10006430:	cc                   	int3
10006431:	cc                   	int3
10006432:	cc                   	int3
10006433:	cc                   	int3
10006434:	cc                   	int3
10006435:	cc                   	int3
10006436:	cc                   	int3
10006437:	cc                   	int3
10006438:	cc                   	int3
10006439:	cc                   	int3
1000643a:	cc                   	int3
1000643b:	cc                   	int3
1000643c:	cc                   	int3
1000643d:	cc                   	int3
1000643e:	cc                   	int3
1000643f:	cc                   	int3
10006440:	56                   	push   esi
10006441:	8b 74 24 08          	mov    esi,DWORD PTR [esp+0x8]
10006445:	85 f6                	test   esi,esi
10006447:	75 04                	jne    0x1000644d
10006449:	33 c0                	xor    eax,eax
1000644b:	5e                   	pop    esi
1000644c:	c3                   	ret
1000644d:	53                   	push   ebx
1000644e:	57                   	push   edi
1000644f:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
10006453:	57                   	push   edi
10006454:	e8 4d 0e 00 00       	call   0x100072a6
10006459:	8b d8                	mov    ebx,eax
1000645b:	83 c4 04             	add    esp,0x4
1000645e:	85 db                	test   ebx,ebx
10006460:	75 11                	jne    0x10006473
10006462:	a1 30 e1 0d 10       	mov    eax,ds:0x100de130
10006467:	57                   	push   edi
10006468:	68 2c e6 01 10       	push   0x1001e62c
1000646d:	ff 50 0c             	call   DWORD PTR [eax+0xc]
10006470:	83 c4 08             	add    esp,0x8
10006473:	8b cf                	mov    ecx,edi
10006475:	8b fb                	mov    edi,ebx
10006477:	8b d1                	mov    edx,ecx
10006479:	8b c3                	mov    eax,ebx
1000647b:	c1 e9 02             	shr    ecx,0x2
1000647e:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
10006480:	8b ca                	mov    ecx,edx
10006482:	83 e1 03             	and    ecx,0x3
10006485:	f3 a4                	rep movs BYTE PTR es:[edi],BYTE PTR ds:[esi]
10006487:	5f                   	pop    edi
10006488:	5b                   	pop    ebx
10006489:	5e                   	pop    esi
1000648a:	c3                   	ret
1000648b:	90                   	nop
1000648c:	90                   	nop
1000648d:	90                   	nop
1000648e:	90                   	nop
1000648f:	90                   	nop
10006490:	cc                   	int3
10006491:	cc                   	int3
10006492:	cc                   	int3
10006493:	cc                   	int3
10006494:	cc                   	int3
10006495:	cc                   	int3
10006496:	cc                   	int3
10006497:	cc                   	int3
10006498:	cc                   	int3
10006499:	cc                   	int3
1000649a:	cc                   	int3
1000649b:	cc                   	int3
1000649c:	cc                   	int3
1000649d:	cc                   	int3
1000649e:	cc                   	int3
1000649f:	cc                   	int3
100064a0:	cc                   	int3
100064a1:	cc                   	int3
100064a2:	cc                   	int3
100064a3:	cc                   	int3
100064a4:	cc                   	int3
100064a5:	cc                   	int3
100064a6:	cc                   	int3
100064a7:	cc                   	int3
100064a8:	cc                   	int3
100064a9:	cc                   	int3
100064aa:	cc                   	int3
100064ab:	cc                   	int3
100064ac:	cc                   	int3
100064ad:	cc                   	int3
100064ae:	cc                   	int3
100064af:	cc                   	int3
100064b0:	8b 4c 24 04          	mov    ecx,DWORD PTR [esp+0x4]
100064b4:	8d 04 49             	lea    eax,[ecx+ecx*2]
100064b7:	c1 e0 04             	shl    eax,0x4
100064ba:	2b c1                	sub    eax,ecx
100064bc:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
100064c0:	8d 04 40             	lea    eax,[eax+eax*2]
100064c3:	89 0c 85 60 1f 03 10 	mov    DWORD PTR [eax*4+0x10031f60],ecx
100064ca:	c3                   	ret
100064cb:	90                   	nop
100064cc:	90                   	nop
100064cd:	90                   	nop
100064ce:	90                   	nop
100064cf:	90                   	nop
