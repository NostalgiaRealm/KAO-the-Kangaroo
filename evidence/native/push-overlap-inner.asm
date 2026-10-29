
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00424ea0 <.text+0x23ea0>:
  424ea0:	f6 c4 01             	test   ah,0x1
  424ea3:	0f 85 2c 02 00 00    	jne    0x4250d5
  424ea9:	d9 41 04             	fld    DWORD PTR [ecx+0x4]
  424eac:	d8 1d 6c 39 52 00    	fcomp  DWORD PTR ds:0x52396c
  424eb2:	df e0                	fnstsw ax
  424eb4:	f6 c4 41             	test   ah,0x41
  424eb7:	75 24                	jne    0x424edd
  424eb9:	d9 42 04             	fld    DWORD PTR [edx+0x4]
  424ebc:	d8 1d 6c 39 52 00    	fcomp  DWORD PTR ds:0x52396c
  424ec2:	df e0                	fnstsw ax
  424ec4:	f6 c4 41             	test   ah,0x41
  424ec7:	75 14                	jne    0x424edd
  424ec9:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  424ecc:	d8 1d 6c 39 52 00    	fcomp  DWORD PTR ds:0x52396c
  424ed2:	df e0                	fnstsw ax
  424ed4:	f6 c4 41             	test   ah,0x41
  424ed7:	0f 84 f8 01 00 00    	je     0x4250d5
  424edd:	d9 41 08             	fld    DWORD PTR [ecx+0x8]
  424ee0:	d8 1d 7c 39 52 00    	fcomp  DWORD PTR ds:0x52397c
  424ee6:	df e0                	fnstsw ax
  424ee8:	f6 c4 01             	test   ah,0x1
  424eeb:	74 24                	je     0x424f11
  424eed:	d9 42 08             	fld    DWORD PTR [edx+0x8]
  424ef0:	d8 1d 7c 39 52 00    	fcomp  DWORD PTR ds:0x52397c
  424ef6:	df e0                	fnstsw ax
  424ef8:	f6 c4 01             	test   ah,0x1
  424efb:	74 14                	je     0x424f11
  424efd:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  424f00:	d8 1d 7c 39 52 00    	fcomp  DWORD PTR ds:0x52397c
  424f06:	df e0                	fnstsw ax
  424f08:	f6 c4 01             	test   ah,0x1
  424f0b:	0f 85 c4 01 00 00    	jne    0x4250d5
  424f11:	d9 41 08             	fld    DWORD PTR [ecx+0x8]
  424f14:	d8 1d 70 39 52 00    	fcomp  DWORD PTR ds:0x523970
  424f1a:	df e0                	fnstsw ax
  424f1c:	f6 c4 41             	test   ah,0x41
  424f1f:	75 24                	jne    0x424f45
  424f21:	d9 42 08             	fld    DWORD PTR [edx+0x8]
  424f24:	d8 1d 70 39 52 00    	fcomp  DWORD PTR ds:0x523970
  424f2a:	df e0                	fnstsw ax
  424f2c:	f6 c4 41             	test   ah,0x41
  424f2f:	75 14                	jne    0x424f45
  424f31:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  424f34:	d8 1d 70 39 52 00    	fcomp  DWORD PTR ds:0x523970
  424f3a:	df e0                	fnstsw ax
  424f3c:	f6 c4 41             	test   ah,0x41
  424f3f:	0f 84 90 01 00 00    	je     0x4250d5
  424f45:	8b 01                	mov    eax,DWORD PTR [ecx]
  424f47:	c7 44 24 48 03 00 00 	mov    DWORD PTR [esp+0x48],0x3
  424f4e:	00 
  424f4f:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  424f53:	8b 41 04             	mov    eax,DWORD PTR [ecx+0x4]
  424f56:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  424f59:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax
  424f5d:	8b 02                	mov    eax,DWORD PTR [edx]
  424f5f:	89 4c 24 18          	mov    DWORD PTR [esp+0x18],ecx
  424f63:	8b 4a 04             	mov    ecx,DWORD PTR [edx+0x4]
  424f66:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  424f69:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  424f6d:	8b 06                	mov    eax,DWORD PTR [esi]
  424f6f:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  424f73:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  424f76:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  424f7a:	8b 56 08             	mov    edx,DWORD PTR [esi+0x8]
  424f7d:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  424f81:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
  424f85:	89 54 24 30          	mov    DWORD PTR [esp+0x30],edx
  424f89:	8b 35 94 3d 52 00    	mov    esi,DWORD PTR ds:0x523d94
  424f8f:	33 ff                	xor    edi,edi
  424f91:	33 c9                	xor    ecx,ecx
  424f93:	8b 46 44             	mov    eax,DWORD PTR [esi+0x44]
  424f96:	8b 56 38             	mov    edx,DWORD PTR [esi+0x38]
  424f99:	85 c0                	test   eax,eax
  424f9b:	0f 86 34 01 00 00    	jbe    0x4250d5
  424fa1:	8b 5c 24 4c          	mov    ebx,DWORD PTR [esp+0x4c]
  424fa5:	d9 42 04             	fld    DWORD PTR [edx+0x4]
  424fa8:	d8 4b 04             	fmul   DWORD PTR [ebx+0x4]
  424fab:	d9 42 08             	fld    DWORD PTR [edx+0x8]
  424fae:	d8 4b 08             	fmul   DWORD PTR [ebx+0x8]
  424fb1:	de c1                	faddp  st(1),st
  424fb3:	d9 02                	fld    DWORD PTR [edx]
  424fb5:	d8 0b                	fmul   DWORD PTR [ebx]
  424fb7:	de c1                	faddp  st(1),st
  424fb9:	d8 43 0c             	fadd   DWORD PTR [ebx+0xc]
  424fbc:	d9 c0                	fld    st(0)
  424fbe:	d9 e1                	fabs
  424fc0:	dc 1d 80 71 4c 00    	fcomp  QWORD PTR ds:0x4c7180
  424fc6:	df e0                	fnstsw ax
  424fc8:	f6 c4 01             	test   ah,0x1
  424fcb:	75 25                	jne    0x424ff2
  424fcd:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  424fd3:	df e0                	fnstsw ax
  424fd5:	f6 c4 01             	test   ah,0x1
  424fd8:	74 0c                	je     0x424fe6
  424fda:	c6 81 94 39 52 00 01 	mov    BYTE PTR [ecx+0x523994],0x1
  424fe1:	83 cf 01             	or     edi,0x1
  424fe4:	eb 0e                	jmp    0x424ff4
  424fe6:	c6 81 94 39 52 00 04 	mov    BYTE PTR [ecx+0x523994],0x4
  424fed:	83 cf 04             	or     edi,0x4
  424ff0:	eb 02                	jmp    0x424ff4
  424ff2:	dd d8                	fstp   st(0)
  424ff4:	8b 46 44             	mov    eax,DWORD PTR [esi+0x44]
  424ff7:	83 c2 10             	add    edx,0x10
  424ffa:	41                   	inc    ecx
  424ffb:	3b c8                	cmp    ecx,eax
  424ffd:	72 a6                	jb     0x424fa5
  424fff:	83 ff 05             	cmp    edi,0x5
  425002:	0f 85 cd 00 00 00    	jne    0x4250d5
  425008:	8b 4e 4c             	mov    ecx,DWORD PTR [esi+0x4c]
  42500b:	8b 76 58             	mov    esi,DWORD PTR [esi+0x58]
  42500e:	33 ed                	xor    ebp,ebp
  425010:	85 f6                	test   esi,esi
  425012:	0f 86 bd 00 00 00    	jbe    0x4250d5
  425018:	66 8b 41 18          	mov    ax,WORD PTR [ecx+0x18]
  42501c:	f6 c4 40             	test   ah,0x40
  42501f:	0f 85 a7 00 00 00    	jne    0x4250cc
  425025:	a8 40                	test   al,0x40
  425027:	74 22                	je     0x42504b
  425029:	33 c0                	xor    eax,eax
  42502b:	33 d2                	xor    edx,edx
  42502d:	66 8b 41 16          	mov    ax,WORD PTR [ecx+0x16]
  425031:	66 8b 51 14          	mov    dx,WORD PTR [ecx+0x14]
  425035:	8a 80 94 39 52 00    	mov    al,BYTE PTR [eax+0x523994]
  42503b:	8a 9a 94 39 52 00    	mov    bl,BYTE PTR [edx+0x523994]
  425041:	0a c3                	or     al,bl
  425043:	33 d2                	xor    edx,edx
  425045:	66 8b 51 12          	mov    dx,WORD PTR [ecx+0x12]
  425049:	eb 12                	jmp    0x42505d
  42504b:	33 c0                	xor    eax,eax
  42504d:	33 d2                	xor    edx,edx
  42504f:	66 8b 41 14          	mov    ax,WORD PTR [ecx+0x14]
  425053:	66 8b 51 12          	mov    dx,WORD PTR [ecx+0x12]
  425057:	8a 80 94 39 52 00    	mov    al,BYTE PTR [eax+0x523994]
  42505d:	8a 9a 94 39 52 00    	mov    bl,BYTE PTR [edx+0x523994]
  425063:	33 d2                	xor    edx,edx
  425065:	66 8b 51 10          	mov    dx,WORD PTR [ecx+0x10]
  425069:	0a c3                	or     al,bl
  42506b:	0a 82 94 39 52 00    	or     al,BYTE PTR [edx+0x523994]
  425071:	3c 05                	cmp    al,0x5
  425073:	75 54                	jne    0x4250c9
  425075:	8b 7c 24 48          	mov    edi,DWORD PTR [esp+0x48]
  425079:	32 db                	xor    bl,bl
  42507b:	85 ff                	test   edi,edi
  42507d:	76 4a                	jbe    0x4250c9
  42507f:	8d 54 24 14          	lea    edx,[esp+0x14]
  425083:	d9 42 04             	fld    DWORD PTR [edx+0x4]
  425086:	d8 49 08             	fmul   DWORD PTR [ecx+0x8]
  425089:	d9 42 fc             	fld    DWORD PTR [edx-0x4]
  42508c:	d8 09                	fmul   DWORD PTR [ecx]
  42508e:	de c1                	faddp  st(1),st
  425090:	d9 02                	fld    DWORD PTR [edx]
  425092:	d8 49 04             	fmul   DWORD PTR [ecx+0x4]
  425095:	de c1                	faddp  st(1),st
  425097:	d8 41 0c             	fadd   DWORD PTR [ecx+0xc]
  42509a:	dc 15 10 76 4c 00    	fcom   QWORD PTR ds:0x4c7610
  4250a0:	df e0                	fnstsw ax
  4250a2:	f6 c4 01             	test   ah,0x1
  4250a5:	74 07                	je     0x4250ae
  4250a7:	dd d8                	fstp   st(0)
  4250a9:	80 cb 01             	or     bl,0x1
  4250ac:	eb 10                	jmp    0x4250be
  4250ae:	dc 1d 80 71 4c 00    	fcomp  QWORD PTR ds:0x4c7180
  4250b4:	df e0                	fnstsw ax
  4250b6:	f6 c4 41             	test   ah,0x41
  4250b9:	75 03                	jne    0x4250be
  4250bb:	80 cb 04             	or     bl,0x4
  4250be:	83 c2 0c             	add    edx,0xc
  4250c1:	4f                   	dec    edi
  4250c2:	75 bf                	jne    0x425083
  4250c4:	80 fb 05             	cmp    bl,0x5
  4250c7:	74 16                	je     0x4250df
  4250c9:	83 c1 20             	add    ecx,0x20
  4250cc:	45                   	inc    ebp
  4250cd:	3b ee                	cmp    ebp,esi
  4250cf:	0f 82 43 ff ff ff    	jb     0x425018
  4250d5:	5f                   	pop    edi
  4250d6:	5e                   	pop    esi
  4250d7:	5d                   	pop    ebp
  4250d8:	33 c0                	xor    eax,eax
  4250da:	5b                   	pop    ebx
  4250db:	83 c4 30             	add    esp,0x30
  4250de:	c3                   	ret
  4250df:	5f                   	pop    edi
  4250e0:	5e                   	pop    esi
  4250e1:	5d                   	pop    ebp
  4250e2:	b8 01 00 00 00       	mov    eax,0x1
  4250e7:	5b                   	pop    ebx
  4250e8:	83 c4 30             	add    esp,0x30
  4250eb:	c3                   	ret
  4250ec:	90                   	nop
  4250ed:	90                   	nop
  4250ee:	90                   	nop
  4250ef:	90                   	nop
  4250f0:	cc                   	int3
  4250f1:	cc                   	int3
  4250f2:	cc                   	int3
  4250f3:	cc                   	int3
  4250f4:	cc                   	int3
  4250f5:	cc                   	int3
  4250f6:	cc                   	int3
  4250f7:	cc                   	int3
  4250f8:	cc                   	int3
  4250f9:	cc                   	int3
  4250fa:	cc                   	int3
  4250fb:	cc                   	int3
  4250fc:	cc                   	int3
  4250fd:	cc                   	int3
  4250fe:	cc                   	int3
  4250ff:	cc                   	int3
  425100:	cc                   	int3
  425101:	cc                   	int3
  425102:	cc                   	int3
  425103:	cc                   	int3
  425104:	cc                   	int3
  425105:	cc                   	int3
  425106:	cc                   	int3
  425107:	cc                   	int3
  425108:	cc                   	int3
  425109:	cc                   	int3
  42510a:	cc                   	int3
  42510b:	cc                   	int3
  42510c:	cc                   	int3
  42510d:	cc                   	int3
  42510e:	cc                   	int3
  42510f:	cc                   	int3
  425110:	cc                   	int3
  425111:	cc                   	int3
  425112:	cc                   	int3
  425113:	cc                   	int3
  425114:	cc                   	int3
  425115:	cc                   	int3
  425116:	cc                   	int3
  425117:	cc                   	int3
  425118:	cc                   	int3
  425119:	cc                   	int3
  42511a:	cc                   	int3
  42511b:	cc                   	int3
  42511c:	cc                   	int3
  42511d:	cc                   	int3
  42511e:	cc                   	int3
  42511f:	cc                   	int3
  425120:	cc                   	int3
  425121:	cc                   	int3
  425122:	cc                   	int3
  425123:	cc                   	int3
  425124:	cc                   	int3
  425125:	cc                   	int3
  425126:	cc                   	int3
  425127:	cc                   	int3
  425128:	cc                   	int3
  425129:	cc                   	int3
  42512a:	cc                   	int3
  42512b:	cc                   	int3
  42512c:	cc                   	int3
  42512d:	cc                   	int3
  42512e:	cc                   	int3
  42512f:	cc                   	int3
  425130:	cc                   	int3
  425131:	cc                   	int3
  425132:	cc                   	int3
  425133:	cc                   	int3
  425134:	cc                   	int3
  425135:	cc                   	int3
  425136:	cc                   	int3
  425137:	cc                   	int3
  425138:	cc                   	int3
  425139:	cc                   	int3
  42513a:	cc                   	int3
  42513b:	cc                   	int3
  42513c:	cc                   	int3
  42513d:	cc                   	int3
  42513e:	cc                   	int3
  42513f:	cc                   	int3
  425140:	cc                   	int3
  425141:	cc                   	int3
  425142:	cc                   	int3
  425143:	cc                   	int3
  425144:	cc                   	int3
  425145:	cc                   	int3
  425146:	cc                   	int3
  425147:	cc                   	int3
  425148:	cc                   	int3
  425149:	cc                   	int3
  42514a:	cc                   	int3
  42514b:	cc                   	int3
  42514c:	cc                   	int3
  42514d:	cc                   	int3
  42514e:	cc                   	int3
  42514f:	cc                   	int3
  425150:	cc                   	int3
  425151:	cc                   	int3
  425152:	cc                   	int3
  425153:	cc                   	int3
  425154:	cc                   	int3
  425155:	cc                   	int3
  425156:	cc                   	int3
  425157:	cc                   	int3
  425158:	cc                   	int3
  425159:	cc                   	int3
  42515a:	cc                   	int3
  42515b:	cc                   	int3
  42515c:	cc                   	int3
  42515d:	cc                   	int3
  42515e:	cc                   	int3
  42515f:	cc                   	int3
  425160:	cc                   	int3
  425161:	cc                   	int3
  425162:	cc                   	int3
  425163:	cc                   	int3
  425164:	cc                   	int3
  425165:	cc                   	int3
  425166:	cc                   	int3
  425167:	cc                   	int3
  425168:	cc                   	int3
  425169:	cc                   	int3
  42516a:	cc                   	int3
  42516b:	cc                   	int3
  42516c:	cc                   	int3
  42516d:	cc                   	int3
  42516e:	cc                   	int3
  42516f:	cc                   	int3
  425170:	cc                   	int3
  425171:	cc                   	int3
  425172:	cc                   	int3
  425173:	cc                   	int3
  425174:	cc                   	int3
  425175:	cc                   	int3
  425176:	cc                   	int3
  425177:	cc                   	int3
  425178:	cc                   	int3
  425179:	cc                   	int3
  42517a:	cc                   	int3
  42517b:	cc                   	int3
  42517c:	cc                   	int3
  42517d:	cc                   	int3
  42517e:	cc                   	int3
  42517f:	cc                   	int3
  425180:	cc                   	int3
  425181:	cc                   	int3
  425182:	cc                   	int3
  425183:	cc                   	int3
  425184:	cc                   	int3
  425185:	cc                   	int3
  425186:	cc                   	int3
  425187:	cc                   	int3
  425188:	cc                   	int3
  425189:	cc                   	int3
  42518a:	cc                   	int3
  42518b:	cc                   	int3
  42518c:	cc                   	int3
  42518d:	cc                   	int3
  42518e:	cc                   	int3
  42518f:	cc                   	int3
  425190:	cc                   	int3
  425191:	cc                   	int3
  425192:	cc                   	int3
  425193:	cc                   	int3
  425194:	cc                   	int3
  425195:	cc                   	int3
  425196:	cc                   	int3
  425197:	cc                   	int3
  425198:	cc                   	int3
  425199:	cc                   	int3
  42519a:	cc                   	int3
  42519b:	cc                   	int3
  42519c:	cc                   	int3
  42519d:	cc                   	int3
  42519e:	cc                   	int3
  42519f:	cc                   	int3
  4251a0:	cc                   	int3
  4251a1:	cc                   	int3
  4251a2:	cc                   	int3
  4251a3:	cc                   	int3
  4251a4:	cc                   	int3
  4251a5:	cc                   	int3
  4251a6:	cc                   	int3
  4251a7:	cc                   	int3
  4251a8:	cc                   	int3
  4251a9:	cc                   	int3
  4251aa:	cc                   	int3
  4251ab:	cc                   	int3
  4251ac:	cc                   	int3
  4251ad:	cc                   	int3
  4251ae:	cc                   	int3
  4251af:	cc                   	int3
  4251b0:	cc                   	int3
  4251b1:	cc                   	int3
  4251b2:	cc                   	int3
  4251b3:	cc                   	int3
  4251b4:	cc                   	int3
  4251b5:	cc                   	int3
  4251b6:	cc                   	int3
  4251b7:	cc                   	int3
  4251b8:	cc                   	int3
  4251b9:	cc                   	int3
  4251ba:	cc                   	int3
  4251bb:	cc                   	int3
  4251bc:	cc                   	int3
  4251bd:	cc                   	int3
  4251be:	cc                   	int3
  4251bf:	cc                   	int3
  4251c0:	cc                   	int3
  4251c1:	cc                   	int3
  4251c2:	cc                   	int3
  4251c3:	cc                   	int3
  4251c4:	cc                   	int3
  4251c5:	cc                   	int3
  4251c6:	cc                   	int3
  4251c7:	cc                   	int3
  4251c8:	cc                   	int3
  4251c9:	cc                   	int3
  4251ca:	cc                   	int3
  4251cb:	cc                   	int3
  4251cc:	cc                   	int3
  4251cd:	cc                   	int3
  4251ce:	cc                   	int3
  4251cf:	cc                   	int3
  4251d0:	cc                   	int3
  4251d1:	cc                   	int3
  4251d2:	cc                   	int3
  4251d3:	cc                   	int3
  4251d4:	cc                   	int3
  4251d5:	cc                   	int3
  4251d6:	cc                   	int3
  4251d7:	cc                   	int3
  4251d8:	cc                   	int3
  4251d9:	cc                   	int3
  4251da:	cc                   	int3
  4251db:	cc                   	int3
  4251dc:	cc                   	int3
  4251dd:	cc                   	int3
  4251de:	cc                   	int3
  4251df:	cc                   	int3
  4251e0:	cc                   	int3
  4251e1:	cc                   	int3
  4251e2:	cc                   	int3
  4251e3:	cc                   	int3
  4251e4:	cc                   	int3
  4251e5:	cc                   	int3
  4251e6:	cc                   	int3
  4251e7:	cc                   	int3
  4251e8:	cc                   	int3
  4251e9:	cc                   	int3
  4251ea:	cc                   	int3
  4251eb:	cc                   	int3
  4251ec:	cc                   	int3
  4251ed:	cc                   	int3
  4251ee:	cc                   	int3
  4251ef:	cc                   	int3
  4251f0:	cc                   	int3
  4251f1:	cc                   	int3
  4251f2:	cc                   	int3
  4251f3:	cc                   	int3
  4251f4:	cc                   	int3
  4251f5:	cc                   	int3
  4251f6:	cc                   	int3
  4251f7:	cc                   	int3
  4251f8:	cc                   	int3
  4251f9:	cc                   	int3
  4251fa:	cc                   	int3
  4251fb:	cc                   	int3
  4251fc:	cc                   	int3
  4251fd:	cc                   	int3
  4251fe:	cc                   	int3
  4251ff:	cc                   	int3
  425200:	cc                   	int3
  425201:	cc                   	int3
  425202:	cc                   	int3
  425203:	cc                   	int3
  425204:	cc                   	int3
  425205:	cc                   	int3
  425206:	cc                   	int3
  425207:	cc                   	int3
  425208:	cc                   	int3
  425209:	cc                   	int3
  42520a:	cc                   	int3
  42520b:	cc                   	int3
  42520c:	cc                   	int3
  42520d:	cc                   	int3
  42520e:	cc                   	int3
  42520f:	cc                   	int3
  425210:	cc                   	int3
  425211:	cc                   	int3
  425212:	cc                   	int3
  425213:	cc                   	int3
  425214:	cc                   	int3
  425215:	cc                   	int3
  425216:	cc                   	int3
  425217:	cc                   	int3
  425218:	cc                   	int3
  425219:	cc                   	int3
  42521a:	cc                   	int3
  42521b:	cc                   	int3
  42521c:	cc                   	int3
  42521d:	cc                   	int3
  42521e:	cc                   	int3
  42521f:	cc                   	int3
  425220:	cc                   	int3
  425221:	cc                   	int3
  425222:	cc                   	int3
  425223:	cc                   	int3
  425224:	cc                   	int3
  425225:	cc                   	int3
  425226:	cc                   	int3
  425227:	cc                   	int3
  425228:	cc                   	int3
  425229:	cc                   	int3
  42522a:	cc                   	int3
  42522b:	cc                   	int3
  42522c:	cc                   	int3
  42522d:	cc                   	int3
  42522e:	cc                   	int3
  42522f:	cc                   	int3
  425230:	cc                   	int3
  425231:	cc                   	int3
  425232:	cc                   	int3
  425233:	cc                   	int3
  425234:	cc                   	int3
  425235:	cc                   	int3
  425236:	cc                   	int3
  425237:	cc                   	int3
  425238:	cc                   	int3
  425239:	cc                   	int3
  42523a:	cc                   	int3
  42523b:	cc                   	int3
  42523c:	cc                   	int3
  42523d:	cc                   	int3
  42523e:	cc                   	int3
  42523f:	cc                   	int3
