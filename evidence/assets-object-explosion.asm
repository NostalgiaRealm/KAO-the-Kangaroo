
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004a8e20 <.text+0xa7e20>:
  4a8e20:	81 ec a4 00 00 00    	sub    esp,0xa4
  4a8e26:	db 84 24 b0 00 00 00 	fild   DWORD PTR [esp+0xb0]
  4a8e2d:	53                   	push   ebx
  4a8e2e:	8b 9c 24 b0 00 00 00 	mov    ebx,DWORD PTR [esp+0xb0]
  4a8e35:	57                   	push   edi
  4a8e36:	d8 4b 7c             	fmul   DWORD PTR [ebx+0x7c]
  4a8e39:	e8 02 a2 00 00       	call   0x4b3040
  4a8e3e:	d9 43 10             	fld    DWORD PTR [ebx+0x10]
  4a8e41:	d8 43 04             	fadd   DWORD PTR [ebx+0x4]
  4a8e44:	8b 93 dc 01 00 00    	mov    edx,DWORD PTR [ebx+0x1dc]
  4a8e4a:	89 84 24 b8 00 00 00 	mov    DWORD PTR [esp+0xb8],eax
  4a8e51:	8b 84 24 b0 00 00 00 	mov    eax,DWORD PTR [esp+0xb0]
  4a8e58:	8b 8b c8 01 00 00    	mov    ecx,DWORD PTR [ebx+0x1c8]
  4a8e5e:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  4a8e64:	89 44 24 40          	mov    DWORD PTR [esp+0x40],eax
  4a8e68:	8b 83 d0 01 00 00    	mov    eax,DWORD PTR [ebx+0x1d0]
  4a8e6e:	33 ff                	xor    edi,edi
  4a8e70:	8d 44 02 ff          	lea    eax,[edx+eax*1-0x1]
  4a8e74:	d9 5c 24 60          	fstp   DWORD PTR [esp+0x60]
  4a8e78:	d9 43 08             	fld    DWORD PTR [ebx+0x8]
  4a8e7b:	dc 25 30 70 4c 00    	fsub   QWORD PTR ds:0x4c7030
  4a8e81:	85 c0                	test   eax,eax
  4a8e83:	d9 5c 24 64          	fstp   DWORD PTR [esp+0x64]
  4a8e87:	d9 43 18             	fld    DWORD PTR [ebx+0x18]
  4a8e8a:	d8 43 0c             	fadd   DWORD PTR [ebx+0xc]
  4a8e8d:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  4a8e93:	d9 5c 24 68          	fstp   DWORD PTR [esp+0x68]
  4a8e97:	0f 8c c7 03 00 00    	jl     0x4a9264
  4a8e9d:	40                   	inc    eax
  4a8e9e:	55                   	push   ebp
  4a8e9f:	56                   	push   esi
  4a8ea0:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  4a8ea4:	33 c0                	xor    eax,eax
  4a8ea6:	66 8b 41 02          	mov    ax,WORD PTR [ecx+0x2]
  4a8eaa:	83 c1 04             	add    ecx,0x4
  4a8ead:	c1 e8 03             	shr    eax,0x3
  4a8eb0:	48                   	dec    eax
  4a8eb1:	0f 88 9c 03 00 00    	js     0x4a9253
  4a8eb7:	40                   	inc    eax
  4a8eb8:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  4a8ebc:	33 c0                	xor    eax,eax
  4a8ebe:	8b 73 38             	mov    esi,DWORD PTR [ebx+0x38]
  4a8ec1:	8a 01                	mov    al,BYTE PTR [ecx]
  4a8ec3:	83 c1 02             	add    ecx,0x2
  4a8ec6:	33 ed                	xor    ebp,ebp
  4a8ec8:	33 d2                	xor    edx,edx
  4a8eca:	66 8b 29             	mov    bp,WORD PTR [ecx]
  4a8ecd:	66 8b 51 06          	mov    dx,WORD PTR [ecx+0x6]
  4a8ed1:	83 c1 06             	add    ecx,0x6
  4a8ed4:	c1 e5 04             	shl    ebp,0x4
  4a8ed7:	c1 e2 04             	shl    edx,0x4
  4a8eda:	03 ee                	add    ebp,esi
  4a8edc:	03 d6                	add    edx,esi
  4a8ede:	83 c1 06             	add    ecx,0x6
  4a8ee1:	83 f8 02             	cmp    eax,0x2
  4a8ee4:	89 6c 24 50          	mov    DWORD PTR [esp+0x50],ebp
  4a8ee8:	89 54 24 54          	mov    DWORD PTR [esp+0x54],edx
  4a8eec:	0f 8e 52 03 00 00    	jle    0x4a9244
  4a8ef2:	8b 94 24 c0 00 00 00 	mov    edx,DWORD PTR [esp+0xc0]
  4a8ef9:	8b f2                	mov    esi,edx
  4a8efb:	0f af f2             	imul   esi,edx
  4a8efe:	89 74 24 20          	mov    DWORD PTR [esp+0x20],esi
  4a8f02:	83 c0 fe             	add    eax,0xfffffffe
  4a8f05:	db 44 24 20          	fild   DWORD PTR [esp+0x20]
  4a8f09:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
  4a8f0d:	d9 5c 24 74          	fstp   DWORD PTR [esp+0x74]
  4a8f11:	db 84 24 c0 00 00 00 	fild   DWORD PTR [esp+0xc0]
  4a8f18:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  4a8f1c:	33 f6                	xor    esi,esi
  4a8f1e:	8d 44 bf 64          	lea    eax,[edi+edi*4+0x64]
  4a8f22:	66 8b 31             	mov    si,WORD PTR [ecx]
  4a8f25:	83 c1 06             	add    ecx,0x6
  4a8f28:	8d 04 80             	lea    eax,[eax+eax*4]
  4a8f2b:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  4a8f2f:	8b 53 38             	mov    edx,DWORD PTR [ebx+0x38]
  4a8f32:	8d 0c 80             	lea    ecx,[eax+eax*4]
  4a8f35:	c1 e1 03             	shl    ecx,0x3
  4a8f38:	81 e1 ff ff 00 00    	and    ecx,0xffff
  4a8f3e:	c1 e9 03             	shr    ecx,0x3
  4a8f41:	c1 e6 04             	shl    esi,0x4
  4a8f44:	d9 04 8d 7c 8c 62 00 	fld    DWORD PTR [ecx*4+0x628c7c]
  4a8f4b:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4a8f4f:	03 f2                	add    esi,edx
  4a8f51:	89 74 24 58          	mov    DWORD PTR [esp+0x58],esi
  4a8f55:	d8 0d 1c 7f 4c 00    	fmul   DWORD PTR ds:0x4c7f1c
  4a8f5b:	e8 e0 a0 00 00       	call   0x4b3040
  4a8f60:	89 44 24 5c          	mov    DWORD PTR [esp+0x5c],eax
  4a8f64:	8d 44 bf 64          	lea    eax,[edi+edi*4+0x64]
  4a8f68:	8d 04 80             	lea    eax,[eax+eax*4]
  4a8f6b:	8d 14 80             	lea    edx,[eax+eax*4]
  4a8f6e:	c1 e2 04             	shl    edx,0x4
  4a8f71:	81 e2 ff ff 00 00    	and    edx,0xffff
  4a8f77:	c1 ea 03             	shr    edx,0x3
  4a8f7a:	d9 04 95 7c 8c 62 00 	fld    DWORD PTR [edx*4+0x628c7c]
  4a8f81:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4a8f85:	d8 0d 18 7f 4c 00    	fmul   DWORD PTR ds:0x4c7f18
  4a8f8b:	e8 b0 a0 00 00       	call   0x4b3040
  4a8f90:	89 44 24 60          	mov    DWORD PTR [esp+0x60],eax
  4a8f94:	8d 44 7f 3c          	lea    eax,[edi+edi*2+0x3c]
  4a8f98:	8d 04 80             	lea    eax,[eax+eax*4]
  4a8f9b:	8d 04 80             	lea    eax,[eax+eax*4]
  4a8f9e:	8d 04 80             	lea    eax,[eax+eax*4]
  4a8fa1:	c1 e0 03             	shl    eax,0x3
  4a8fa4:	25 ff ff 00 00       	and    eax,0xffff
  4a8fa9:	c1 e8 03             	shr    eax,0x3
  4a8fac:	d9 04 85 7c 8c 62 00 	fld    DWORD PTR [eax*4+0x628c7c]
  4a8fb3:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4a8fb7:	d8 0d 14 7f 4c 00    	fmul   DWORD PTR ds:0x4c7f14
  4a8fbd:	e8 7e a0 00 00       	call   0x4b3040
  4a8fc2:	8b 54 24 54          	mov    edx,DWORD PTR [esp+0x54]
  4a8fc6:	8b c8                	mov    ecx,eax
  4a8fc8:	d9 06                	fld    DWORD PTR [esi]
  4a8fca:	d8 02                	fadd   DWORD PTR [edx]
  4a8fcc:	89 8c 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],ecx
  4a8fd3:	d8 45 00             	fadd   DWORD PTR [ebp+0x0]
  4a8fd6:	d8 0d 38 71 4c 00    	fmul   DWORD PTR ds:0x4c7138
  4a8fdc:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  4a8fe0:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  4a8fe3:	d8 42 04             	fadd   DWORD PTR [edx+0x4]
  4a8fe6:	d8 45 04             	fadd   DWORD PTR [ebp+0x4]
  4a8fe9:	d8 0d 38 71 4c 00    	fmul   DWORD PTR ds:0x4c7138
  4a8fef:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  4a8ff3:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  4a8ff6:	d8 42 08             	fadd   DWORD PTR [edx+0x8]
  4a8ff9:	d8 45 08             	fadd   DWORD PTR [ebp+0x8]
  4a8ffc:	d8 0d 38 71 4c 00    	fmul   DWORD PTR ds:0x4c7138
  4a9002:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  4a9006:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  4a900a:	d8 64 24 68          	fsub   DWORD PTR [esp+0x68]
  4a900e:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4a9012:	d9 44 24 2c          	fld    DWORD PTR [esp+0x2c]
  4a9016:	d8 64 24 6c          	fsub   DWORD PTR [esp+0x6c]
  4a901a:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4a901e:	d9 44 24 30          	fld    DWORD PTR [esp+0x30]
  4a9022:	d8 64 24 70          	fsub   DWORD PTR [esp+0x70]
  4a9026:	d9 54 24 1c          	fst    DWORD PTR [esp+0x1c]
  4a902a:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  4a902e:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  4a9032:	d8 4c 24 18          	fmul   DWORD PTR [esp+0x18]
  4a9036:	de c1                	faddp  st(1),st
  4a9038:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  4a903c:	d8 4c 24 14          	fmul   DWORD PTR [esp+0x14]
  4a9040:	de c1                	faddp  st(1),st
  4a9042:	d9 54 24 7c          	fst    DWORD PTR [esp+0x7c]
  4a9046:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  4a904c:	df e0                	fnstsw ax
  4a904e:	f6 c4 41             	test   ah,0x41
  4a9051:	75 34                	jne    0x4a9087
  4a9053:	8b 4c 24 7c          	mov    ecx,DWORD PTR [esp+0x7c]
  4a9057:	51                   	push   ecx
  4a9058:	e8 5b 9f f5 ff       	call   0x402fb8
  4a905d:	d9 c0                	fld    st(0)
  4a905f:	d8 4c 24 18          	fmul   DWORD PTR [esp+0x18]
  4a9063:	8b 8c 24 84 00 00 00 	mov    ecx,DWORD PTR [esp+0x84]
  4a906a:	8b 54 24 58          	mov    edx,DWORD PTR [esp+0x58]
  4a906e:	83 c4 04             	add    esp,0x4
  4a9071:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4a9075:	d9 c0                	fld    st(0)
  4a9077:	d8 4c 24 18          	fmul   DWORD PTR [esp+0x18]
  4a907b:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4a907f:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  4a9083:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  4a9087:	8b 44 24 5c          	mov    eax,DWORD PTR [esp+0x5c]
  4a908b:	81 e1 ff ff 00 00    	and    ecx,0xffff
  4a9091:	25 ff ff 00 00       	and    eax,0xffff
  4a9096:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  4a909a:	c1 e8 03             	shr    eax,0x3
  4a909d:	d8 0d 84 76 4c 00    	fmul   DWORD PTR ds:0x4c7684
  4a90a3:	c1 e0 02             	shl    eax,0x2
  4a90a6:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  4a90aa:	8b a8 7c 8c 62 00    	mov    ebp,DWORD PTR [eax+0x628c7c]
  4a90b0:	8b 80 7c ac 62 00    	mov    eax,DWORD PTR [eax+0x62ac7c]
  4a90b6:	d8 0d 84 76 4c 00    	fmul   DWORD PTR ds:0x4c7684
  4a90bc:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  4a90c0:	89 44 24 64          	mov    DWORD PTR [esp+0x64],eax
  4a90c4:	8b 44 24 60          	mov    eax,DWORD PTR [esp+0x60]
  4a90c8:	d8 0d 84 76 4c 00    	fmul   DWORD PTR ds:0x4c7684
  4a90ce:	25 ff ff 00 00       	and    eax,0xffff
  4a90d3:	89 6c 24 78          	mov    DWORD PTR [esp+0x78],ebp
  4a90d7:	c1 e8 03             	shr    eax,0x3
  4a90da:	c1 e0 02             	shl    eax,0x2
  4a90dd:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  4a90e1:	8b a8 7c 8c 62 00    	mov    ebp,DWORD PTR [eax+0x628c7c]
  4a90e7:	8b 80 7c ac 62 00    	mov    eax,DWORD PTR [eax+0x62ac7c]
  4a90ed:	c1 e9 03             	shr    ecx,0x3
  4a90f0:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4a90f4:	c1 e1 02             	shl    ecx,0x2
  4a90f7:	89 44 24 34          	mov    DWORD PTR [esp+0x34],eax
  4a90fb:	89 6c 24 24          	mov    DWORD PTR [esp+0x24],ebp
  4a90ff:	8b 81 7c 8c 62 00    	mov    eax,DWORD PTR [ecx+0x628c7c]
  4a9105:	8b 89 7c ac 62 00    	mov    ecx,DWORD PTR [ecx+0x62ac7c]
  4a910b:	89 4c 24 40          	mov    DWORD PTR [esp+0x40],ecx
  4a910f:	89 44 24 4c          	mov    DWORD PTR [esp+0x4c],eax
  4a9113:	8d 4c 24 50          	lea    ecx,[esp+0x50]
  4a9117:	bd 03 00 00 00       	mov    ebp,0x3
  4a911c:	8b 01                	mov    eax,DWORD PTR [ecx]
  4a911e:	83 c1 04             	add    ecx,0x4
  4a9121:	d9 00                	fld    DWORD PTR [eax]
  4a9123:	d8 64 24 28          	fsub   DWORD PTR [esp+0x28]
  4a9127:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4a912a:	d8 64 24 2c          	fsub   DWORD PTR [esp+0x2c]
  4a912e:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  4a9131:	d8 64 24 30          	fsub   DWORD PTR [esp+0x30]
  4a9135:	8b 44 24 48          	mov    eax,DWORD PTR [esp+0x48]
  4a9139:	83 c0 10             	add    eax,0x10
  4a913c:	4d                   	dec    ebp
  4a913d:	d9 c1                	fld    st(1)
  4a913f:	d8 4c 24 64          	fmul   DWORD PTR [esp+0x64]
  4a9143:	d9 c1                	fld    st(1)
  4a9145:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  4a9149:	89 44 24 48          	mov    DWORD PTR [esp+0x48],eax
  4a914d:	de e9                	fsubp  st(1),st
  4a914f:	d9 9c 24 94 00 00 00 	fstp   DWORD PTR [esp+0x94]
  4a9156:	d8 4c 24 34          	fmul   DWORD PTR [esp+0x34]
  4a915a:	d9 c9                	fxch   st(1)
  4a915c:	d8 4c 24 78          	fmul   DWORD PTR [esp+0x78]
  4a9160:	de c1                	faddp  st(1),st
  4a9162:	d9 c1                	fld    st(1)
  4a9164:	d8 4c 24 34          	fmul   DWORD PTR [esp+0x34]
  4a9168:	d9 c1                	fld    st(1)
  4a916a:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  4a916e:	de c1                	faddp  st(1),st
  4a9170:	d9 9c 24 9c 00 00 00 	fstp   DWORD PTR [esp+0x9c]
  4a9177:	d8 4c 24 34          	fmul   DWORD PTR [esp+0x34]
  4a917b:	d9 c9                	fxch   st(1)
  4a917d:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  4a9181:	de e9                	fsubp  st(1),st
  4a9183:	d9 84 24 9c 00 00 00 	fld    DWORD PTR [esp+0x9c]
  4a918a:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  4a918e:	d9 84 24 94 00 00 00 	fld    DWORD PTR [esp+0x94]
  4a9195:	d8 4c 24 4c          	fmul   DWORD PTR [esp+0x4c]
  4a9199:	de e9                	fsubp  st(1),st
  4a919b:	d9 84 24 9c 00 00 00 	fld    DWORD PTR [esp+0x9c]
  4a91a2:	d8 4c 24 4c          	fmul   DWORD PTR [esp+0x4c]
  4a91a6:	d9 84 24 94 00 00 00 	fld    DWORD PTR [esp+0x94]
  4a91ad:	d8 4c 24 40          	fmul   DWORD PTR [esp+0x40]
  4a91b1:	de c1                	faddp  st(1),st
  4a91b3:	d9 9c 24 ac 00 00 00 	fstp   DWORD PTR [esp+0xac]
  4a91ba:	d8 44 24 28          	fadd   DWORD PTR [esp+0x28]
  4a91be:	d9 9c 24 84 00 00 00 	fstp   DWORD PTR [esp+0x84]
  4a91c5:	d9 84 24 ac 00 00 00 	fld    DWORD PTR [esp+0xac]
  4a91cc:	d8 44 24 2c          	fadd   DWORD PTR [esp+0x2c]
  4a91d0:	d9 9c 24 88 00 00 00 	fstp   DWORD PTR [esp+0x88]
  4a91d7:	d8 44 24 30          	fadd   DWORD PTR [esp+0x30]
  4a91db:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  4a91df:	d8 4b 70             	fmul   DWORD PTR [ebx+0x70]
  4a91e2:	d8 cb                	fmul   st,st(3)
  4a91e4:	d8 84 24 84 00 00 00 	fadd   DWORD PTR [esp+0x84]
  4a91eb:	d9 58 f0             	fstp   DWORD PTR [eax-0x10]
  4a91ee:	d9 44 24 74          	fld    DWORD PTR [esp+0x74]
  4a91f2:	d8 4b 78             	fmul   DWORD PTR [ebx+0x78]
  4a91f5:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  4a91fb:	d8 ea                	fsubr  st,st(2)
  4a91fd:	d8 4b 74             	fmul   DWORD PTR [ebx+0x74]
  4a9200:	d8 84 24 88 00 00 00 	fadd   DWORD PTR [esp+0x88]
  4a9207:	d9 58 f4             	fstp   DWORD PTR [eax-0xc]
  4a920a:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  4a920e:	d8 4b 70             	fmul   DWORD PTR [ebx+0x70]
  4a9211:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  4a9215:	d8 c1                	fadd   st,st(1)
  4a9217:	d9 58 f8             	fstp   DWORD PTR [eax-0x8]
  4a921a:	dd d8                	fstp   st(0)
  4a921c:	0f 85 fa fe ff ff    	jne    0x4a911c
  4a9222:	8b 44 24 38          	mov    eax,DWORD PTR [esp+0x38]
  4a9226:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
  4a922a:	47                   	inc    edi
  4a922b:	8b ea                	mov    ebp,edx
  4a922d:	dd d8                	fstp   st(0)
  4a922f:	48                   	dec    eax
  4a9230:	89 6c 24 50          	mov    DWORD PTR [esp+0x50],ebp
  4a9234:	dd d8                	fstp   st(0)
  4a9236:	89 74 24 54          	mov    DWORD PTR [esp+0x54],esi
  4a923a:	89 44 24 38          	mov    DWORD PTR [esp+0x38],eax
  4a923e:	0f 85 d8 fc ff ff    	jne    0x4a8f1c
  4a9244:	8b 44 24 44          	mov    eax,DWORD PTR [esp+0x44]
  4a9248:	48                   	dec    eax
  4a9249:	89 44 24 44          	mov    DWORD PTR [esp+0x44],eax
  4a924d:	0f 85 69 fc ff ff    	jne    0x4a8ebc
  4a9253:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
  4a9257:	48                   	dec    eax
  4a9258:	89 44 24 3c          	mov    DWORD PTR [esp+0x3c],eax
  4a925c:	0f 85 42 fc ff ff    	jne    0x4a8ea4
  4a9262:	5e                   	pop    esi
  4a9263:	5d                   	pop    ebp
  4a9264:	5f                   	pop    edi
  4a9265:	5b                   	pop    ebx
  4a9266:	81 c4 a4 00 00 00    	add    esp,0xa4
  4a926c:	c3                   	ret
  4a926d:	90                   	nop
  4a926e:	90                   	nop
  4a926f:	90                   	nop
  4a9270:	cc                   	int3
  4a9271:	cc                   	int3
  4a9272:	cc                   	int3
  4a9273:	cc                   	int3
  4a9274:	cc                   	int3
  4a9275:	cc                   	int3
  4a9276:	cc                   	int3
  4a9277:	cc                   	int3
  4a9278:	cc                   	int3
  4a9279:	cc                   	int3
  4a927a:	cc                   	int3
  4a927b:	cc                   	int3
  4a927c:	cc                   	int3
  4a927d:	cc                   	int3
  4a927e:	cc                   	int3
  4a927f:	cc                   	int3
  4a9280:	cc                   	int3
  4a9281:	cc                   	int3
  4a9282:	cc                   	int3
  4a9283:	cc                   	int3
  4a9284:	cc                   	int3
  4a9285:	cc                   	int3
  4a9286:	cc                   	int3
  4a9287:	cc                   	int3
  4a9288:	cc                   	int3
  4a9289:	cc                   	int3
  4a928a:	cc                   	int3
  4a928b:	cc                   	int3
  4a928c:	cc                   	int3
  4a928d:	cc                   	int3
  4a928e:	cc                   	int3
  4a928f:	cc                   	int3
  4a9290:	cc                   	int3
  4a9291:	cc                   	int3
  4a9292:	cc                   	int3
  4a9293:	cc                   	int3
  4a9294:	cc                   	int3
  4a9295:	cc                   	int3
  4a9296:	cc                   	int3
  4a9297:	cc                   	int3
  4a9298:	cc                   	int3
  4a9299:	cc                   	int3
  4a929a:	cc                   	int3
  4a929b:	cc                   	int3
  4a929c:	cc                   	int3
  4a929d:	cc                   	int3
  4a929e:	cc                   	int3
  4a929f:	cc                   	int3
  4a92a0:	cc                   	int3
  4a92a1:	cc                   	int3
  4a92a2:	cc                   	int3
  4a92a3:	cc                   	int3
  4a92a4:	cc                   	int3
  4a92a5:	cc                   	int3
  4a92a6:	cc                   	int3
  4a92a7:	cc                   	int3
  4a92a8:	cc                   	int3
  4a92a9:	cc                   	int3
  4a92aa:	cc                   	int3
  4a92ab:	cc                   	int3
  4a92ac:	cc                   	int3
  4a92ad:	cc                   	int3
  4a92ae:	cc                   	int3
  4a92af:	cc                   	int3
  4a92b0:	cc                   	int3
  4a92b1:	cc                   	int3
  4a92b2:	cc                   	int3
  4a92b3:	cc                   	int3
  4a92b4:	cc                   	int3
  4a92b5:	cc                   	int3
  4a92b6:	cc                   	int3
  4a92b7:	cc                   	int3
  4a92b8:	cc                   	int3
  4a92b9:	cc                   	int3
  4a92ba:	cc                   	int3
  4a92bb:	cc                   	int3
  4a92bc:	cc                   	int3
  4a92bd:	cc                   	int3
  4a92be:	cc                   	int3
  4a92bf:	cc                   	int3
  4a92c0:	cc                   	int3
  4a92c1:	cc                   	int3
  4a92c2:	cc                   	int3
  4a92c3:	cc                   	int3
  4a92c4:	cc                   	int3
  4a92c5:	cc                   	int3
  4a92c6:	cc                   	int3
  4a92c7:	cc                   	int3
  4a92c8:	cc                   	int3
  4a92c9:	cc                   	int3
  4a92ca:	cc                   	int3
  4a92cb:	cc                   	int3
  4a92cc:	cc                   	int3
  4a92cd:	cc                   	int3
  4a92ce:	cc                   	int3
  4a92cf:	cc                   	int3
  4a92d0:	cc                   	int3
  4a92d1:	cc                   	int3
  4a92d2:	cc                   	int3
  4a92d3:	cc                   	int3
  4a92d4:	cc                   	int3
  4a92d5:	cc                   	int3
  4a92d6:	cc                   	int3
  4a92d7:	cc                   	int3
  4a92d8:	cc                   	int3
  4a92d9:	cc                   	int3
  4a92da:	cc                   	int3
  4a92db:	cc                   	int3
  4a92dc:	cc                   	int3
  4a92dd:	cc                   	int3
  4a92de:	cc                   	int3
  4a92df:	cc                   	int3
  4a92e0:	cc                   	int3
  4a92e1:	cc                   	int3
  4a92e2:	cc                   	int3
  4a92e3:	cc                   	int3
  4a92e4:	cc                   	int3
  4a92e5:	cc                   	int3
  4a92e6:	cc                   	int3
  4a92e7:	cc                   	int3
  4a92e8:	cc                   	int3
  4a92e9:	cc                   	int3
  4a92ea:	cc                   	int3
  4a92eb:	cc                   	int3
  4a92ec:	cc                   	int3
  4a92ed:	cc                   	int3
  4a92ee:	cc                   	int3
  4a92ef:	cc                   	int3
  4a92f0:	cc                   	int3
  4a92f1:	cc                   	int3
  4a92f2:	cc                   	int3
  4a92f3:	cc                   	int3
  4a92f4:	cc                   	int3
  4a92f5:	cc                   	int3
  4a92f6:	cc                   	int3
  4a92f7:	cc                   	int3
  4a92f8:	cc                   	int3
  4a92f9:	cc                   	int3
  4a92fa:	cc                   	int3
  4a92fb:	cc                   	int3
  4a92fc:	cc                   	int3
  4a92fd:	cc                   	int3
  4a92fe:	cc                   	int3
  4a92ff:	cc                   	int3
  4a9300:	cc                   	int3
  4a9301:	cc                   	int3
  4a9302:	cc                   	int3
  4a9303:	cc                   	int3
  4a9304:	cc                   	int3
  4a9305:	cc                   	int3
  4a9306:	cc                   	int3
  4a9307:	cc                   	int3
  4a9308:	cc                   	int3
  4a9309:	cc                   	int3
  4a930a:	cc                   	int3
  4a930b:	cc                   	int3
  4a930c:	cc                   	int3
  4a930d:	cc                   	int3
  4a930e:	cc                   	int3
  4a930f:	cc                   	int3
  4a9310:	cc                   	int3
  4a9311:	cc                   	int3
  4a9312:	cc                   	int3
  4a9313:	cc                   	int3
  4a9314:	cc                   	int3
  4a9315:	cc                   	int3
  4a9316:	cc                   	int3
  4a9317:	cc                   	int3
  4a9318:	cc                   	int3
  4a9319:	cc                   	int3
  4a931a:	cc                   	int3
  4a931b:	cc                   	int3
  4a931c:	cc                   	int3
  4a931d:	cc                   	int3
  4a931e:	cc                   	int3
  4a931f:	cc                   	int3
  4a9320:	cc                   	int3
  4a9321:	cc                   	int3
  4a9322:	cc                   	int3
  4a9323:	cc                   	int3
  4a9324:	cc                   	int3
  4a9325:	cc                   	int3
  4a9326:	cc                   	int3
  4a9327:	cc                   	int3
  4a9328:	cc                   	int3
  4a9329:	cc                   	int3
  4a932a:	cc                   	int3
  4a932b:	cc                   	int3
  4a932c:	cc                   	int3
  4a932d:	cc                   	int3
  4a932e:	cc                   	int3
  4a932f:	cc                   	int3
  4a9330:	cc                   	int3
  4a9331:	cc                   	int3
  4a9332:	cc                   	int3
  4a9333:	cc                   	int3
  4a9334:	cc                   	int3
  4a9335:	cc                   	int3
  4a9336:	cc                   	int3
  4a9337:	cc                   	int3
  4a9338:	cc                   	int3
  4a9339:	cc                   	int3
  4a933a:	cc                   	int3
  4a933b:	cc                   	int3
  4a933c:	cc                   	int3
  4a933d:	cc                   	int3
  4a933e:	cc                   	int3
  4a933f:	cc                   	int3
  4a9340:	cc                   	int3
  4a9341:	cc                   	int3
  4a9342:	cc                   	int3
  4a9343:	cc                   	int3
  4a9344:	cc                   	int3
  4a9345:	cc                   	int3
  4a9346:	cc                   	int3
  4a9347:	cc                   	int3
  4a9348:	cc                   	int3
  4a9349:	cc                   	int3
  4a934a:	cc                   	int3
  4a934b:	cc                   	int3
  4a934c:	cc                   	int3
  4a934d:	cc                   	int3
  4a934e:	cc                   	int3
  4a934f:	cc                   	int3
  4a9350:	cc                   	int3
  4a9351:	cc                   	int3
  4a9352:	cc                   	int3
  4a9353:	cc                   	int3
  4a9354:	cc                   	int3
  4a9355:	cc                   	int3
  4a9356:	cc                   	int3
  4a9357:	cc                   	int3
  4a9358:	cc                   	int3
  4a9359:	cc                   	int3
  4a935a:	cc                   	int3
  4a935b:	cc                   	int3
  4a935c:	cc                   	int3
  4a935d:	cc                   	int3
  4a935e:	cc                   	int3
  4a935f:	cc                   	int3
  4a9360:	cc                   	int3
  4a9361:	cc                   	int3
  4a9362:	cc                   	int3
  4a9363:	cc                   	int3
  4a9364:	cc                   	int3
  4a9365:	cc                   	int3
  4a9366:	cc                   	int3
  4a9367:	cc                   	int3
  4a9368:	cc                   	int3
  4a9369:	cc                   	int3
  4a936a:	cc                   	int3
  4a936b:	cc                   	int3
  4a936c:	cc                   	int3
  4a936d:	cc                   	int3
  4a936e:	cc                   	int3
  4a936f:	cc                   	int3
  4a9370:	cc                   	int3
  4a9371:	cc                   	int3
  4a9372:	cc                   	int3
  4a9373:	cc                   	int3
  4a9374:	cc                   	int3
  4a9375:	cc                   	int3
  4a9376:	cc                   	int3
  4a9377:	cc                   	int3
  4a9378:	cc                   	int3
  4a9379:	cc                   	int3
  4a937a:	cc                   	int3
  4a937b:	cc                   	int3
  4a937c:	cc                   	int3
  4a937d:	cc                   	int3
  4a937e:	cc                   	int3
  4a937f:	cc                   	int3
  4a9380:	cc                   	int3
  4a9381:	cc                   	int3
  4a9382:	cc                   	int3
  4a9383:	cc                   	int3
  4a9384:	cc                   	int3
  4a9385:	cc                   	int3
  4a9386:	cc                   	int3
  4a9387:	cc                   	int3
  4a9388:	cc                   	int3
  4a9389:	cc                   	int3
  4a938a:	cc                   	int3
  4a938b:	cc                   	int3
  4a938c:	cc                   	int3
  4a938d:	cc                   	int3
  4a938e:	cc                   	int3
  4a938f:	cc                   	int3
