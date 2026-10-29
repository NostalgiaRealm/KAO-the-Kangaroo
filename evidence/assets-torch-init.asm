
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004821f0 <.text+0x811f0>:
  4821f0:	55                   	push   ebp
  4821f1:	56                   	push   esi
  4821f2:	8b 74 24 0c          	mov    esi,DWORD PTR [esp+0xc]
  4821f6:	33 ed                	xor    ebp,ebp
  4821f8:	57                   	push   edi
  4821f9:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  4821fc:	e8 c5 f5 f7 ff       	call   0x4017c6
  482201:	8b 7c 24 14          	mov    edi,DWORD PTR [esp+0x14]
  482205:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  48220b:	d9 47 0c             	fld    DWORD PTR [edi+0xc]
  48220e:	d8 05 74 72 4c 00    	fadd   DWORD PTR ds:0x4c7274
  482214:	d8 e1                	fsub   st,st(1)
  482216:	d9 1e                	fstp   DWORD PTR [esi]
  482218:	dd d8                	fstp   st(0)
  48221a:	e8 a7 f5 f7 ff       	call   0x4017c6
  48221f:	dc 0d e0 74 4c 00    	fmul   QWORD PTR ds:0x4c74e0
  482225:	d9 47 10             	fld    DWORD PTR [edi+0x10]
  482228:	d8 05 64 7a 4c 00    	fadd   DWORD PTR ds:0x4c7a64
  48222e:	d8 e1                	fsub   st,st(1)
  482230:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  482233:	dd d8                	fstp   st(0)
  482235:	e8 8c f5 f7 ff       	call   0x4017c6
  48223a:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  482240:	d9 47 14             	fld    DWORD PTR [edi+0x14]
  482243:	d8 05 74 72 4c 00    	fadd   DWORD PTR ds:0x4c7274
  482249:	d8 e1                	fsub   st,st(1)
  48224b:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  48224e:	dd d8                	fstp   st(0)
  482250:	e8 71 f5 f7 ff       	call   0x4017c6
  482255:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  48225b:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  482261:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  482264:	e8 5d f5 f7 ff       	call   0x4017c6
  482269:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  48226f:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  482275:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  482278:	e8 49 f5 f7 ff       	call   0x4017c6
  48227d:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  482283:	dc 2d 70 71 4c 00    	fsubr  QWORD PTR ds:0x4c7170
  482289:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  48228c:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  48228f:	dc c0                	fadd   st(0),st
  482291:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  482294:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  482297:	dc c0                	fadd   st(0),st
  482299:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  48229c:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  48229f:	dc c0                	fadd   st(0),st
  4822a1:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  4822a4:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  4822a7:	c7 46 1c 9a 99 19 be 	mov    DWORD PTR [esi+0x1c],0xbe19999a
  4822ae:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  4822b1:	e8 10 f5 f7 ff       	call   0x4017c6
  4822b6:	dc 0d a0 7a 4c 00    	fmul   QWORD PTR ds:0x4c7aa0
  4822bc:	d8 05 84 76 4c 00    	fadd   DWORD PTR ds:0x4c7684
  4822c2:	e8 79 0d 03 00       	call   0x4b3040
  4822c7:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  4822ca:	e8 f7 f4 f7 ff       	call   0x4017c6
  4822cf:	dc 05 e8 77 4c 00    	fadd   QWORD PTR ds:0x4c77e8
  4822d5:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  4822d8:	8b 47 44             	mov    eax,DWORD PTR [edi+0x44]
  4822db:	89 46 44             	mov    DWORD PTR [esi+0x44],eax
  4822de:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  4822e1:	83 f8 ff             	cmp    eax,0xffffffff
  4822e4:	75 27                	jne    0x48230d
  4822e6:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  4822ed:	8b 0d 48 cc 58 00    	mov    ecx,DWORD PTR ds:0x58cc48
  4822f3:	8b 57 4c             	mov    edx,DWORD PTR [edi+0x4c]
  4822f6:	51                   	push   ecx
  4822f7:	52                   	push   edx
  4822f8:	e8 80 06 f8 ff       	call   0x40297d
  4822fd:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  482300:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  482303:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  482306:	83 c4 08             	add    esp,0x8
  482309:	c6 40 3e 01          	mov    BYTE PTR [eax+0x3e],0x1
  48230d:	5f                   	pop    edi
  48230e:	5e                   	pop    esi
  48230f:	5d                   	pop    ebp
  482310:	c3                   	ret
  482311:	90                   	nop
  482312:	90                   	nop
  482313:	90                   	nop
  482314:	90                   	nop
  482315:	90                   	nop
  482316:	90                   	nop
  482317:	90                   	nop
  482318:	90                   	nop
  482319:	90                   	nop
  48231a:	90                   	nop
  48231b:	90                   	nop
  48231c:	90                   	nop
  48231d:	90                   	nop
  48231e:	90                   	nop
  48231f:	90                   	nop
  482320:	cc                   	int3
  482321:	cc                   	int3
  482322:	cc                   	int3
  482323:	cc                   	int3
  482324:	cc                   	int3
  482325:	cc                   	int3
  482326:	cc                   	int3
  482327:	cc                   	int3
  482328:	cc                   	int3
  482329:	cc                   	int3
  48232a:	cc                   	int3
  48232b:	cc                   	int3
  48232c:	cc                   	int3
  48232d:	cc                   	int3
  48232e:	cc                   	int3
  48232f:	cc                   	int3
  482330:	cc                   	int3
  482331:	cc                   	int3
  482332:	cc                   	int3
  482333:	cc                   	int3
  482334:	cc                   	int3
  482335:	cc                   	int3
  482336:	cc                   	int3
  482337:	cc                   	int3
  482338:	cc                   	int3
  482339:	cc                   	int3
  48233a:	cc                   	int3
  48233b:	cc                   	int3
  48233c:	cc                   	int3
  48233d:	cc                   	int3
  48233e:	cc                   	int3
  48233f:	cc                   	int3
  482340:	cc                   	int3
  482341:	cc                   	int3
  482342:	cc                   	int3
  482343:	cc                   	int3
  482344:	cc                   	int3
  482345:	cc                   	int3
  482346:	cc                   	int3
  482347:	cc                   	int3
  482348:	cc                   	int3
  482349:	cc                   	int3
  48234a:	cc                   	int3
  48234b:	cc                   	int3
  48234c:	cc                   	int3
  48234d:	cc                   	int3
  48234e:	cc                   	int3
  48234f:	cc                   	int3
  482350:	cc                   	int3
  482351:	cc                   	int3
  482352:	cc                   	int3
  482353:	cc                   	int3
  482354:	cc                   	int3
  482355:	cc                   	int3
  482356:	cc                   	int3
  482357:	cc                   	int3
  482358:	cc                   	int3
  482359:	cc                   	int3
  48235a:	cc                   	int3
  48235b:	cc                   	int3
  48235c:	cc                   	int3
  48235d:	cc                   	int3
  48235e:	cc                   	int3
  48235f:	cc                   	int3
  482360:	cc                   	int3
  482361:	cc                   	int3
  482362:	cc                   	int3
  482363:	cc                   	int3
  482364:	cc                   	int3
  482365:	cc                   	int3
  482366:	cc                   	int3
  482367:	cc                   	int3
  482368:	cc                   	int3
  482369:	cc                   	int3
  48236a:	cc                   	int3
  48236b:	cc                   	int3
  48236c:	cc                   	int3
  48236d:	cc                   	int3
  48236e:	cc                   	int3
  48236f:	cc                   	int3
