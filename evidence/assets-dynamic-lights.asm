
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00499be0 <.text+0x98be0>:
  499be0:	51                   	push   ecx
  499be1:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  499be5:	8b c8                	mov    ecx,eax
  499be7:	48                   	dec    eax
  499be8:	85 c9                	test   ecx,ecx
  499bea:	0f 8e 7d 01 00 00    	jle    0x499d6d
  499bf0:	8b 54 24 08          	mov    edx,DWORD PTR [esp+0x8]
  499bf4:	53                   	push   ebx
  499bf5:	55                   	push   ebp
  499bf6:	40                   	inc    eax
  499bf7:	56                   	push   esi
  499bf8:	57                   	push   edi
  499bf9:	8d 5a 34             	lea    ebx,[edx+0x34]
  499bfc:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  499c00:	8b 43 28             	mov    eax,DWORD PTR [ebx+0x28]
  499c03:	85 c0                	test   eax,eax
  499c05:	0f 84 49 01 00 00    	je     0x499d54
  499c0b:	f6 03 80             	test   BYTE PTR [ebx],0x80
  499c0e:	0f 85 40 01 00 00    	jne    0x499d54
  499c14:	d9 05 04 ce 5c 00    	fld    DWORD PTR ds:0x5cce04
  499c1a:	d8 5b d0             	fcomp  DWORD PTR [ebx-0x30]
  499c1d:	df e0                	fnstsw ax
  499c1f:	f6 c4 41             	test   ah,0x41
  499c22:	0f 85 2c 01 00 00    	jne    0x499d54
  499c28:	d9 43 dc             	fld    DWORD PTR [ebx-0x24]
  499c2b:	d8 1d 10 ce 5c 00    	fcomp  DWORD PTR ds:0x5cce10
  499c31:	df e0                	fnstsw ax
  499c33:	f6 c4 41             	test   ah,0x41
  499c36:	0f 85 18 01 00 00    	jne    0x499d54
  499c3c:	d9 05 08 ce 5c 00    	fld    DWORD PTR ds:0x5cce08
  499c42:	d8 5b d4             	fcomp  DWORD PTR [ebx-0x2c]
  499c45:	df e0                	fnstsw ax
  499c47:	f6 c4 41             	test   ah,0x41
  499c4a:	0f 85 04 01 00 00    	jne    0x499d54
  499c50:	d9 43 e0             	fld    DWORD PTR [ebx-0x20]
  499c53:	d8 1d 14 ce 5c 00    	fcomp  DWORD PTR ds:0x5cce14
  499c59:	df e0                	fnstsw ax
  499c5b:	f6 c4 41             	test   ah,0x41
  499c5e:	0f 85 f0 00 00 00    	jne    0x499d54
  499c64:	d9 05 0c ce 5c 00    	fld    DWORD PTR ds:0x5cce0c
  499c6a:	d8 5b d8             	fcomp  DWORD PTR [ebx-0x28]
  499c6d:	df e0                	fnstsw ax
  499c6f:	f6 c4 41             	test   ah,0x41
  499c72:	0f 85 dc 00 00 00    	jne    0x499d54
  499c78:	d9 43 e4             	fld    DWORD PTR [ebx-0x1c]
  499c7b:	d8 1d 18 ce 5c 00    	fcomp  DWORD PTR ds:0x5cce18
  499c81:	df e0                	fnstsw ax
  499c83:	f6 c4 41             	test   ah,0x41
  499c86:	0f 85 c8 00 00 00    	jne    0x499d54
  499c8c:	8b 43 10             	mov    eax,DWORD PTR [ebx+0x10]
  499c8f:	8b 4b 04             	mov    ecx,DWORD PTR [ebx+0x4]
  499c92:	8b ab e8 00 00 00    	mov    ebp,DWORD PTR [ebx+0xe8]
  499c98:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  499c9c:	85 c0                	test   eax,eax
  499c9e:	c7 44 24 18 00 00 00 	mov    DWORD PTR [esp+0x18],0x0
  499ca5:	00 
  499ca6:	0f 86 a8 00 00 00    	jbe    0x499d54
  499cac:	d9 01                	fld    DWORD PTR [ecx]
  499cae:	d8 25 20 ce 5c 00    	fsub   DWORD PTR ds:0x5cce20
  499cb4:	d9 41 04             	fld    DWORD PTR [ecx+0x4]
  499cb7:	d8 25 24 ce 5c 00    	fsub   DWORD PTR ds:0x5cce24
  499cbd:	d9 41 08             	fld    DWORD PTR [ecx+0x8]
  499cc0:	d8 25 28 ce 5c 00    	fsub   DWORD PTR ds:0x5cce28
  499cc6:	d9 c0                	fld    st(0)
  499cc8:	d8 c9                	fmul   st,st(1)
  499cca:	d9 c3                	fld    st(3)
  499ccc:	d8 cc                	fmul   st,st(4)
  499cce:	de c1                	faddp  st(1),st
  499cd0:	d9 c2                	fld    st(2)
  499cd2:	d8 cb                	fmul   st,st(3)
  499cd4:	de c1                	faddp  st(1),st
  499cd6:	dd db                	fstp   st(3)
  499cd8:	dd d8                	fstp   st(0)
  499cda:	dd d8                	fstp   st(0)
  499cdc:	d8 15 30 ce 5c 00    	fcom   DWORD PTR ds:0x5cce30
  499ce2:	df e0                	fnstsw ax
  499ce4:	f6 c4 41             	test   ah,0x41
  499ce7:	74 4b                	je     0x499d34
  499ce9:	d9 fa                	fsqrt
  499ceb:	8b f5                	mov    esi,ebp
  499ced:	bf 10 00 00 00       	mov    edi,0x10
  499cf2:	a1 2c ce 5c 00       	mov    eax,ds:0x5cce2c
  499cf7:	d9 40 28             	fld    DWORD PTR [eax+0x28]
  499cfa:	d8 e1                	fsub   st,st(1)
  499cfc:	d8 0c 07             	fmul   DWORD PTR [edi+eax*1]
  499cff:	d8 70 28             	fdiv   DWORD PTR [eax+0x28]
  499d02:	e8 39 93 01 00       	call   0x4b3040
  499d07:	33 c9                	xor    ecx,ecx
  499d09:	8a 0e                	mov    cl,BYTE PTR [esi]
  499d0b:	03 c1                	add    eax,ecx
  499d0d:	3d ff 00 00 00       	cmp    eax,0xff
  499d12:	7e 05                	jle    0x499d19
  499d14:	c6 06 ff             	mov    BYTE PTR [esi],0xff
  499d17:	eb 0a                	jmp    0x499d23
  499d19:	85 c0                	test   eax,eax
  499d1b:	0f 9c c2             	setl   dl
  499d1e:	4a                   	dec    edx
  499d1f:	23 d0                	and    edx,eax
  499d21:	88 16                	mov    BYTE PTR [esi],dl
  499d23:	83 c7 04             	add    edi,0x4
  499d26:	46                   	inc    esi
  499d27:	83 ff 1c             	cmp    edi,0x1c
  499d2a:	7c c6                	jl     0x499cf2
  499d2c:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  499d30:	dd d8                	fstp   st(0)
  499d32:	eb 02                	jmp    0x499d36
  499d34:	dd d8                	fstp   st(0)
  499d36:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  499d3a:	8b 53 10             	mov    edx,DWORD PTR [ebx+0x10]
  499d3d:	83 c1 10             	add    ecx,0x10
  499d40:	83 c5 04             	add    ebp,0x4
  499d43:	40                   	inc    eax
  499d44:	89 4c 24 1c          	mov    DWORD PTR [esp+0x1c],ecx
  499d48:	3b c2                	cmp    eax,edx
  499d4a:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  499d4e:	0f 82 58 ff ff ff    	jb     0x499cac
  499d54:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  499d58:	81 c3 00 02 00 00    	add    ebx,0x200
  499d5e:	48                   	dec    eax
  499d5f:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  499d63:	0f 85 97 fe ff ff    	jne    0x499c00
  499d69:	5f                   	pop    edi
  499d6a:	5e                   	pop    esi
  499d6b:	5d                   	pop    ebp
  499d6c:	5b                   	pop    ebx
  499d6d:	59                   	pop    ecx
  499d6e:	c3                   	ret
