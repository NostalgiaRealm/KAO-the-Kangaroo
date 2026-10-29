00426eb0: mov eax, dword ptr [0x55b1b4]
00426eb5: sub esp, 0x14
00426eb8: push edi
00426eb9: xor edi, edi
00426ebb: cmp eax, edi
00426ebd: jne 0x4272c2
00426ec3: call 0x4013ca
00426ec8: fld dword ptr [0x524864]
00426ece: fsub dword ptr [0x524834]
00426ed4: fcom dword ptr [0x4c7084]
00426eda: fnstsw ax
00426edc: test ah, 0x41
00426edf: jne 0x426f0e
00426ee1: fstp st(0)
00426ee3: fld dword ptr [0x524834]
00426ee9: fadd dword ptr [0x4c74f8]
00426eef: fst dword ptr [0x524834]
00426ef5: fcomp dword ptr [0x524864]
00426efb: fnstsw ax
00426efd: test ah, 0x41
00426f00: jne 0x426f46
00426f02: mov eax, dword ptr [0x524864]
00426f07: mov dword ptr [0x524834], eax
00426f0c: jmp 0x426f46
00426f0e: fcomp dword ptr [0x4c7084]
00426f14: fnstsw ax
00426f16: test ah, 1
00426f19: je 0x426f46
00426f1b: fld dword ptr [0x524834]
00426f21: fsub dword ptr [0x4c74f8]
00426f27: fst dword ptr [0x524834]
00426f2d: fcomp dword ptr [0x524864]
00426f33: fnstsw ax
00426f35: test ah, 1
00426f38: je 0x426f46
00426f3a: mov ecx, dword ptr [0x524864]
00426f40: mov dword ptr [0x524834], ecx
00426f46: mov edx, dword ptr [0x524830]
00426f4c: push ebp
00426f4d: push esi
00426f4e: push 0x40800000
00426f53: push 0x5248f8
00426f58: push edx
00426f59: call 0x4285d0
00426f5e: mov eax, dword ptr [0x52489c]
00426f63: push 0x40800000
00426f68: push 0x5248fc
00426f6d: push eax
00426f6e: call 0x4285d0
00426f73: mov cx, word ptr [0x5248e0]
00426f7a: push 0x100
00426f7f: push 0x5248de
00426f84: push ecx
00426f85: call 0x428650
00426f8a: lea edx, [esp + 0x30]
00426f8e: push edx
00426f8f: push 0x5248c0
00426f94: call 0x401b0e
00426f99: mov ecx, dword ptr [0x5248c0]
00426f9f: mov edx, dword ptr [0x5248c4]
00426fa5: mov esi, dword ptr [0x5248c8]
00426fab: mov ebp, dword ptr [esp + 0x38]
00426faf: add esp, 0x2c
00426fb2: mov dword ptr [0x524844], ecx
00426fb8: neg eax
00426fba: sbb eax, eax
00426fbc: mov dword ptr [0x524900], ecx
00426fc2: mov ecx, dword ptr [0x52486c]
00426fc8: inc eax
00426fc9: mov dword ptr [0x524848], edx
00426fcf: cmp ecx, edi
00426fd1: mov dword ptr [0x52484c], esi
00426fd7: mov dword ptr [0x524848], ebp
00426fdd: mov dword ptr [0x524904], edx
00426fe3: mov dword ptr [0x524908], esi
00426fe9: je 0x426ff4
00426feb: mov cx, word ptr [0x578d1e]
00426ff2: jmp 0x426ffb
00426ff4: mov dword ptr [esp + 0x10], edi
00426ff8: mov cx, di
00426ffb: mov dx, word ptr [0x5248de]
00427002: sub dx, cx
00427005: mov ecx, dword ptr [0x5248c0]
0042700b: add edx, 0x8000
00427011: mov dword ptr [0x524888], ecx
00427017: mov ecx, dword ptr [0x5248c8]
0042701d: mov word ptr [0x52485c], dx
00427024: mov edx, dword ptr [esp + 0xc]
00427028: cmp eax, edi
0042702a: mov dword ptr [0x52488c], edx
00427030: mov dword ptr [0x524890], ecx
00427036: je 0x4270b3
00427038: fld dword ptr [0x524910]
0042703e: fsub dword ptr [0x5248c0]
00427044: fld dword ptr [0x524914]
0042704a: fsub dword ptr [0x5248c4]
00427050: fld dword ptr [0x524918]
00427056: fsub dword ptr [0x5248c8]
0042705c: mov dword ptr [0x524838], edi
00427062: fst dword ptr [esp + 0x1c]
00427066: fmul dword ptr [esp + 0x1c]
0042706a: fld st(1)
0042706c: fmul st(2)
0042706e: faddp st(1)
00427070: fld st(2)
00427072: fmul st(3)
00427074: faddp st(1)
00427076: fcomp qword ptr [0x4c7280]
0042707c: fnstsw ax
0042707e: test ah, 0x41
00427081: fstp st(0)
00427083: jne 0x427197
00427089: fld dword ptr [esp + 0x1c]
0042708d: fpatan 
0042708f: fmul qword ptr [0x4c7630]
00427095: fmul qword ptr [0x4c7620]
0042709b: call 0x4b3040
004270a0: mov ecx, 0x8000
004270a5: sub ecx, eax
004270a7: mov word ptr [0x52491c], cx
004270ae: jmp 0x427199
004270b3: mov eax, dword ptr [0x524838]
004270b8: cmp eax, edi
004270ba: je 0x4270e8
004270bc: mov edx, dword ptr [eax + 0x44]
004270bf: fld dword ptr [0x52490c]
004270c5: push edx
004270c6: sub esp, 8
004270c9: fstp qword ptr [esp]
004270cc: push 0x4cf838
004270d1: push 0x557d94
004270d6: call 0x4b364e
004270db: add esp, 0x14
004270de: call 0x40312a
004270e3: jmp 0x427199
004270e8: push 0x4cf82c
004270ed: push 0x557d94
004270f2: call 0x4b364e
004270f7: mov eax, dword ptr [0x578d5c]
004270fc: add esp, 8
004270ff: cmp eax, 0x14
00427102: ja 0x427122
00427104: cmp dword ptr [0x5669e4], edi
0042710a: je 0x427122
0042710c: cmp dword ptr [0x52486c], edi
00427112: je 0x427122
00427114: mov eax, dword ptr [0x578d60]
00427119: mov byte ptr [esp + 0x10], 0
0042711e: cmp eax, edi
00427120: je 0x427127
00427122: mov byte ptr [esp + 0x10], 1
00427127: mov eax, dword ptr [esp + 0x10]
0042712b: mov ecx, dword ptr [esp + 0x24]
0042712f: push eax
00427130: push ecx
00427131: call 0x4273e0
00427136: mov eax, dword ptr [0x635758]
0042713b: add esp, 8
0042713e: xor ebp, ebp
00427140: cmp eax, edi
00427142: jbe 0x427199
00427144: mov edx, dword ptr [0x63575c]
0042714a: mov eax, dword ptr [edi + edx + 0x40]
0042714e: lea esi, [edi + edx]
00427151: test ah, 1
00427154: je 0x427188
00427156: lea eax, [esi + 0x2c]
00427159: lea ecx, [esi + 0x20]
0042715c: push eax
0042715d: push ecx
0042715e: push 0x578d24
00427163: call 0x402d6a
00427168: add esp, 0xc
0042716b: test eax, eax
0042716d: je 0x427188
0042716f: fld dword ptr [0x524914]
00427175: fcomp dword ptr [esi + 0x30]
00427178: fnstsw ax
0042717a: test ah, 1
0042717d: je 0x427188
0042717f: mov edx, dword ptr [esi + 0x30]
00427182: mov dword ptr [0x524914], edx
00427188: mov eax, dword ptr [0x635758]
0042718d: inc ebp
0042718e: add edi, 0x4c
00427191: cmp ebp, eax
00427193: jb 0x427144
00427195: jmp 0x427199
00427197: fstp st(0)
00427199: mov eax, dword ptr [0x4cf684]
0042719e: pop esi
0042719f: test eax, eax
004271a1: pop ebp
004271a2: je 0x42728d
004271a8: mov eax, dword ptr [0x52491c]
004271ad: mov ecx, dword ptr [0x52492c]
004271b3: sub eax, ecx
004271b5: test ax, ax
004271b8: jge 0x4271c7
004271ba: cmp ax, 0xeaab
004271be: jge 0x4271d2
004271c0: mov eax, 0xffffeaab
004271c5: jmp 0x4271d2
004271c7: cmp ax, 0x1555
004271cb: jle 0x4271d2
004271cd: mov eax, 0x1555
004271d2: movsx eax, ax
004271d5: mov dword ptr [esp + 0x1c], eax
004271d9: and ecx, 0xffff
004271df: fild dword ptr [esp + 0x1c]
004271e3: mov dword ptr [esp + 0x1c], ecx
004271e7: fmul qword ptr [0x4c7290]
004271ed: fild dword ptr [esp + 0x1c]
004271f1: faddp st(1)
004271f3: call 0x4b3040
004271f8: fld dword ptr [0x524910]
004271fe: fsub dword ptr [0x524920]
00427204: mov word ptr [0x52492c], ax
0042720a: mov dword ptr [esp + 0x1c], 0x3d23d70a
00427212: fstp dword ptr [esp + 0xc]
00427216: fld dword ptr [0x524914]
0042721c: fsub dword ptr [0x524924]
00427222: fstp dword ptr [esp + 0x10]
00427226: fld dword ptr [0x524918]
0042722c: fsub dword ptr [0x524928]
00427232: fstp dword ptr [esp + 0x14]
00427236: call 0x401b27
0042723b: test eax, eax
0042723d: je 0x427247
0042723f: fld dword ptr [0x4c7674]
00427245: jmp 0x42724b
00427247: fld dword ptr [esp + 0x1c]
0042724b: fld dword ptr [esp + 0xc]
0042724f: fmul st(1)
00427251: fadd dword ptr [0x524920]
00427257: fstp dword ptr [0x524920]
0042725d: fld dword ptr [esp + 0x10]
00427261: fmul st(1)
00427263: fadd dword ptr [0x524924]
00427269: fstp dword ptr [0x524924]
0042726f: fld dword ptr [esp + 0x14]
00427273: fmul st(1)
00427275: fadd dword ptr [0x524928]
0042727b: fstp dword ptr [0x524928]
00427281: fstp st(0)
00427283: call 0x402cb1
00427288: pop edi
00427289: add esp, 0x14
0042728c: ret 
0042728d: mov ecx, dword ptr [0x524910]
00427293: mov edx, dword ptr [0x524914]
00427299: mov eax, dword ptr [0x524918]
0042729e: mov dword ptr [0x524920], ecx
004272a4: mov cx, word ptr [0x52491c]
004272ab: mov dword ptr [0x524924], edx
004272b1: mov dword ptr [0x524928], eax
004272b6: mov word ptr [0x52492c], cx
004272bd: call 0x402cb1
004272c2: pop edi
004272c3: add esp, 0x14
004272c6: ret 
004272c7: nop 
004272c8: nop 
004272c9: nop 
004272ca: nop 
004272cb: nop 
004272cc: nop 
004272cd: nop 
004272ce: nop 
004272cf: nop 
004272d0: int3 
004272d1: int3 
004272d2: int3 
004272d3: int3 
004272d4: int3 
004272d5: int3 
004272d6: int3 
004272d7: int3 
004272d8: int3 
004272d9: int3 
004272da: int3 
004272db: int3 
004272dc: int3 
004272dd: int3 
004272de: int3 
004272df: int3 
004272e0: int3 
004272e1: int3 
004272e2: int3 
004272e3: int3 
004272e4: int3 
004272e5: int3 
004272e6: int3 
004272e7: int3 
004272e8: int3 
004272e9: int3 
004272ea: int3 
004272eb: int3 
004272ec: int3 
004272ed: int3 
004272ee: int3 
004272ef: int3 
004272f0: int3 
004272f1: int3 
004272f2: int3 
004272f3: int3 
004272f4: int3 
004272f5: int3 
004272f6: int3 
004272f7: int3 
004272f8: int3 
004272f9: int3 
004272fa: int3 
004272fb: int3 
004272fc: int3 
004272fd: int3 
004272fe: int3 
004272ff: int3 
00427300: int3 
00427301: int3 
00427302: int3 
00427303: int3 
00427304: int3 
00427305: int3 
00427306: int3 
00427307: int3 
00427308: int3 
00427309: int3 
0042730a: int3 
0042730b: int3 
0042730c: int3 
0042730d: int3 
0042730e: int3 
0042730f: int3 
00427310: int3 
00427311: int3 
00427312: int3 
00427313: int3 
00427314: int3 
00427315: int3 
00427316: int3 
00427317: int3 
00427318: int3 
00427319: int3 
0042731a: int3 
0042731b: int3 
0042731c: int3 
0042731d: int3 
0042731e: int3 
0042731f: int3 
00427320: int3 
00427321: int3 
00427322: int3 
00427323: int3 
00427324: int3 
00427325: int3 
00427326: int3 
00427327: int3 
00427328: int3 
00427329: int3 
0042732a: int3 
0042732b: int3 
0042732c: int3 
0042732d: int3 
0042732e: int3 
0042732f: int3 
00427330: int3 
00427331: int3 
00427332: int3 
00427333: int3 
00427334: int3 
00427335: int3 
00427336: int3 
00427337: int3 
00427338: int3 
00427339: int3 
0042733a: int3 
0042733b: int3 
0042733c: int3 
0042733d: int3 
0042733e: int3 
0042733f: int3 
00427340: int3 
00427341: int3 
00427342: int3 
00427343: int3 
00427344: int3 
00427345: int3 
00427346: int3 
00427347: int3 
00427348: int3 
00427349: int3 
0042734a: int3 
0042734b: int3 
0042734c: int3 
0042734d: int3 
0042734e: int3 
0042734f: int3 
00427350: int3 
00427351: int3 
00427352: int3 
00427353: int3 
00427354: int3 
00427355: int3 
00427356: int3 
00427357: int3 
00427358: int3 
00427359: int3 
0042735a: int3 
0042735b: int3 
0042735c: int3 
0042735d: int3 
0042735e: int3 
0042735f: int3 
00427360: int3 
00427361: int3 
00427362: int3 
00427363: int3 
00427364: int3 
00427365: int3 
00427366: int3 
00427367: int3 
00427368: int3 
00427369: int3 
0042736a: int3 
0042736b: int3 
0042736c: int3 
0042736d: int3 
0042736e: int3 
0042736f: int3 
00427370: int3 
00427371: int3 
00427372: int3 
00427373: int3 
00427374: int3 
00427375: int3 
00427376: int3 
00427377: int3 
00427378: int3 
00427379: int3 
0042737a: int3 
0042737b: int3 
0042737c: int3 
0042737d: int3 
0042737e: int3 
0042737f: int3 
00427380: int3 
00427381: int3 
00427382: int3 
00427383: int3 
00427384: int3 
00427385: int3 
00427386: int3 
00427387: int3 
00427388: int3 
00427389: int3 
0042738a: int3 
0042738b: int3 
0042738c: int3 
0042738d: int3 
0042738e: int3 
0042738f: int3 
00427390: int3 
00427391: int3 
00427392: int3 
00427393: int3 
00427394: int3 
00427395: int3 
00427396: int3 
00427397: int3 
00427398: int3 
00427399: int3 
0042739a: int3 
0042739b: int3 
0042739c: int3 
0042739d: int3 
0042739e: int3 
0042739f: int3 
004273a0: int3 
004273a1: int3 
004273a2: int3 
004273a3: int3 
004273a4: int3 
004273a5: int3 
004273a6: int3 
004273a7: int3 
004273a8: int3 
004273a9: int3 
004273aa: int3 
004273ab: int3 
004273ac: int3 
004273ad: int3 
004273ae: int3 
004273af: int3 
004273b0: int3 
004273b1: int3 
004273b2: int3 
004273b3: int3 
004273b4: int3 
004273b5: int3 
004273b6: int3 
004273b7: int3 
004273b8: int3 
004273b9: int3 
004273ba: int3 
004273bb: int3 
004273bc: int3 
004273bd: int3 
004273be: int3 
004273bf: int3 
004273c0: int3 
004273c1: int3 
004273c2: int3 
004273c3: int3 
004273c4: int3 
004273c5: int3 
004273c6: int3 
004273c7: int3 
004273c8: int3 
004273c9: int3 
004273ca: int3 
004273cb: int3 
004273cc: int3 
004273cd: int3 
004273ce: int3 
004273cf: int3 
004273d0: int3 
004273d1: int3 
004273d2: int3 
004273d3: int3 
004273d4: int3 
004273d5: int3 
004273d6: int3 
004273d7: int3 
004273d8: int3 
004273d9: int3 
004273da: int3 
004273db: int3 
004273dc: int3 
004273dd: int3 
004273de: int3 
004273df: int3 
