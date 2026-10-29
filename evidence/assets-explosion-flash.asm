
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00485960 <.text+0x84960>:
  485960:	53                   	push   ebx
  485961:	55                   	push   ebp
  485962:	56                   	push   esi
  485963:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
  485967:	57                   	push   edi
  485968:	8b 7c 24 18          	mov    edi,DWORD PTR [esp+0x18]
  48596c:	33 ed                	xor    ebp,ebp
  48596e:	8d 4e 0c             	lea    ecx,[esi+0xc]
  485971:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  485974:	33 c0                	xor    eax,eax
  485976:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  485979:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  48597c:	d9 1e                	fstp   DWORD PTR [esi]
  48597e:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  485981:	d8 47 10             	fadd   DWORD PTR [edi+0x10]
  485984:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  485987:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  48598a:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  48598d:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  485990:	d9 06                	fld    DWORD PTR [esi]
  485992:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  485998:	d9 1e                	fstp   DWORD PTR [esi]
  48599a:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  48599d:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  4859a3:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  4859a6:	d9 46 08             	fld    DWORD PTR [esi+0x8]
  4859a9:	d8 0d 4c 71 4c 00    	fmul   DWORD PTR ds:0x4c714c
  4859af:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  4859b2:	89 01                	mov    DWORD PTR [ecx],eax
  4859b4:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  4859b7:	89 41 08             	mov    DWORD PTR [ecx+0x8],eax
  4859ba:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  4859bd:	89 6e 1c             	mov    DWORD PTR [esi+0x1c],ebp
  4859c0:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  4859c3:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  4859c6:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  4859c9:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  4859cc:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  4859cf:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  4859d2:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  4859d5:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  4859d8:	c7 46 4c 1e 00 00 00 	mov    DWORD PTR [esi+0x4c],0x1e
  4859df:	83 f8 ff             	cmp    eax,0xffffffff
  4859e2:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  4859e5:	d9 c0                	fld    st(0)
  4859e7:	d8 c9                	fmul   st,st(1)
  4859e9:	d9 c2                	fld    st(2)
  4859eb:	d8 cb                	fmul   st,st(3)
  4859ed:	c7 46 44 a0 ff ff ff 	mov    DWORD PTR [esi+0x44],0xffffffa0
  4859f4:	de c1                	faddp  st(1),st
  4859f6:	d9 c3                	fld    st(3)
  4859f8:	d8 cc                	fmul   st,st(4)
  4859fa:	de c1                	faddp  st(1),st
  4859fc:	d9 fa                	fsqrt
  4859fe:	dc 0d e0 72 4c 00    	fmul   QWORD PTR ds:0x4c72e0
  485a04:	dd db                	fstp   st(3)
  485a06:	dd d8                	fstp   st(0)
  485a08:	dd d8                	fstp   st(0)
  485a0a:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  485a0d:	75 57                	jne    0x485a66
  485a0f:	8b 47 48             	mov    eax,DWORD PTR [edi+0x48]
  485a12:	bb 01 00 00 00       	mov    ebx,0x1
  485a17:	3b c5                	cmp    eax,ebp
  485a19:	74 29                	je     0x485a44
  485a1b:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  485a1e:	8b 15 7c c8 4d 00    	mov    edx,DWORD PTR ds:0x4dc87c
  485a24:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  485a27:	52                   	push   edx
  485a28:	50                   	push   eax
  485a29:	e8 4f cf f7 ff       	call   0x40297d
  485a2e:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  485a31:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  485a34:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  485a37:	83 c4 08             	add    esp,0x8
  485a3a:	88 59 3e             	mov    BYTE PTR [ecx+0x3e],bl
  485a3d:	8b 47 48             	mov    eax,DWORD PTR [edi+0x48]
  485a40:	3b c5                	cmp    eax,ebp
  485a42:	75 22                	jne    0x485a66
  485a44:	89 5e 58             	mov    DWORD PTR [esi+0x58],ebx
  485a47:	8b 15 6c cc 58 00    	mov    edx,DWORD PTR ds:0x58cc6c
  485a4d:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  485a50:	52                   	push   edx
  485a51:	50                   	push   eax
  485a52:	e8 26 cf f7 ff       	call   0x40297d
  485a57:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  485a5a:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  485a5d:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  485a60:	83 c4 08             	add    esp,0x8
  485a63:	88 59 3e             	mov    BYTE PTR [ecx+0x3e],bl
  485a66:	5f                   	pop    edi
  485a67:	5e                   	pop    esi
  485a68:	5d                   	pop    ebp
  485a69:	5b                   	pop    ebx
  485a6a:	c3                   	ret
  485a6b:	90                   	nop
  485a6c:	90                   	nop
  485a6d:	90                   	nop
  485a6e:	90                   	nop
  485a6f:	90                   	nop
  485a70:	cc                   	int3
  485a71:	cc                   	int3
  485a72:	cc                   	int3
  485a73:	cc                   	int3
  485a74:	cc                   	int3
  485a75:	cc                   	int3
  485a76:	cc                   	int3
  485a77:	cc                   	int3
  485a78:	cc                   	int3
  485a79:	cc                   	int3
  485a7a:	cc                   	int3
  485a7b:	cc                   	int3
  485a7c:	cc                   	int3
  485a7d:	cc                   	int3
  485a7e:	cc                   	int3
  485a7f:	cc                   	int3
  485a80:	cc                   	int3
  485a81:	cc                   	int3
  485a82:	cc                   	int3
  485a83:	cc                   	int3
  485a84:	cc                   	int3
  485a85:	cc                   	int3
  485a86:	cc                   	int3
  485a87:	cc                   	int3
  485a88:	cc                   	int3
  485a89:	cc                   	int3
  485a8a:	cc                   	int3
  485a8b:	cc                   	int3
  485a8c:	cc                   	int3
  485a8d:	cc                   	int3
  485a8e:	cc                   	int3
  485a8f:	cc                   	int3
  485a90:	cc                   	int3
  485a91:	cc                   	int3
  485a92:	cc                   	int3
  485a93:	cc                   	int3
  485a94:	cc                   	int3
  485a95:	cc                   	int3
  485a96:	cc                   	int3
  485a97:	cc                   	int3
  485a98:	cc                   	int3
  485a99:	cc                   	int3
  485a9a:	cc                   	int3
  485a9b:	cc                   	int3
  485a9c:	cc                   	int3
  485a9d:	cc                   	int3
  485a9e:	cc                   	int3
  485a9f:	cc                   	int3
  485aa0:	cc                   	int3
  485aa1:	cc                   	int3
  485aa2:	cc                   	int3
  485aa3:	cc                   	int3
  485aa4:	cc                   	int3
  485aa5:	cc                   	int3
  485aa6:	cc                   	int3
  485aa7:	cc                   	int3
  485aa8:	cc                   	int3
  485aa9:	cc                   	int3
  485aaa:	cc                   	int3
  485aab:	cc                   	int3
  485aac:	cc                   	int3
  485aad:	cc                   	int3
  485aae:	cc                   	int3
  485aaf:	cc                   	int3
  485ab0:	cc                   	int3
  485ab1:	cc                   	int3
  485ab2:	cc                   	int3
  485ab3:	cc                   	int3
  485ab4:	cc                   	int3
  485ab5:	cc                   	int3
  485ab6:	cc                   	int3
  485ab7:	cc                   	int3
  485ab8:	cc                   	int3
  485ab9:	cc                   	int3
  485aba:	cc                   	int3
  485abb:	cc                   	int3
  485abc:	cc                   	int3
  485abd:	cc                   	int3
  485abe:	cc                   	int3
  485abf:	cc                   	int3
  485ac0:	83 ec 34             	sub    esp,0x34
  485ac3:	53                   	push   ebx
  485ac4:	56                   	push   esi
  485ac5:	8b 74 24 40          	mov    esi,DWORD PTR [esp+0x40]
  485ac9:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  485acf:	42                   	inc    edx
  485ad0:	8b c2                	mov    eax,edx
  485ad2:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  485ad8:	83 f8 1f             	cmp    eax,0x1f
  485adb:	7c 11                	jl     0x485aee
  485add:	6a 01                	push   0x1
  485adf:	56                   	push   esi
  485ae0:	e8 2a ba f7 ff       	call   0x40150f
  485ae5:	83 c4 08             	add    esp,0x8
  485ae8:	5e                   	pop    esi
  485ae9:	5b                   	pop    ebx
  485aea:	83 c4 34             	add    esp,0x34
  485aed:	c3                   	ret
  485aee:	8b 0e                	mov    ecx,DWORD PTR [esi]
  485af0:	33 db                	xor    ebx,ebx
  485af2:	99                   	cdq
  485af3:	2b c2                	sub    eax,edx
  485af5:	89 5c 24 40          	mov    DWORD PTR [esp+0x40],ebx
  485af9:	d1 f8                	sar    eax,1
  485afb:	3b cb                	cmp    ecx,ebx
  485afd:	89 44 24 0c          	mov    DWORD PTR [esp+0xc],eax
  485b01:	0f 86 b5 01 00 00    	jbe    0x485cbc
  485b07:	55                   	push   ebp
  485b08:	83 e0 07             	and    eax,0x7
  485b0b:	57                   	push   edi
  485b0c:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  485b10:	33 ff                	xor    edi,edi
  485b12:	eb 02                	jmp    0x485b16
  485b14:	33 db                	xor    ebx,ebx
  485b16:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  485b19:	8b ef                	mov    ebp,edi
  485b1b:	03 e8                	add    ebp,eax
  485b1d:	d9 45 0c             	fld    DWORD PTR [ebp+0xc]
  485b20:	d8 45 00             	fadd   DWORD PTR [ebp+0x0]
  485b23:	8d 45 0c             	lea    eax,[ebp+0xc]
  485b26:	8d 4d 18             	lea    ecx,[ebp+0x18]
  485b29:	51                   	push   ecx
  485b2a:	50                   	push   eax
  485b2b:	50                   	push   eax
  485b2c:	d9 5d 00             	fstp   DWORD PTR [ebp+0x0]
  485b2f:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  485b32:	d8 45 04             	fadd   DWORD PTR [ebp+0x4]
  485b35:	d9 5d 04             	fstp   DWORD PTR [ebp+0x4]
  485b38:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  485b3b:	d8 45 08             	fadd   DWORD PTR [ebp+0x8]
  485b3e:	d9 5d 08             	fstp   DWORD PTR [ebp+0x8]
  485b41:	e8 36 ca f7 ff       	call   0x40257c
  485b46:	8b 45 48             	mov    eax,DWORD PTR [ebp+0x48]
  485b49:	83 c4 0c             	add    esp,0xc
  485b4c:	40                   	inc    eax
  485b4d:	89 45 48             	mov    DWORD PTR [ebp+0x48],eax
  485b50:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  485b53:	db 44 17 48          	fild   DWORD PTR [edi+edx*1+0x48]
  485b57:	8d 0c 17             	lea    ecx,[edi+edx*1]
  485b5a:	8b c1                	mov    eax,ecx
  485b5c:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  485b5f:	8b 10                	mov    edx,DWORD PTR [eax]
  485b61:	8b 68 04             	mov    ebp,DWORD PTR [eax+0x4]
  485b64:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  485b67:	89 44 24 40          	mov    DWORD PTR [esp+0x40],eax
  485b6b:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  485b71:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  485b77:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  485b7d:	dc 0d e8 78 4c 00    	fmul   QWORD PTR ds:0x4c78e8
  485b83:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  485b89:	de c9                	fmulp  st(1),st
  485b8b:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  485b91:	df e0                	fnstsw ax
  485b93:	f6 c4 01             	test   ah,0x1
  485b96:	74 08                	je     0x485ba0
  485b98:	dd d8                	fstp   st(0)
  485b9a:	d9 05 84 70 4c 00    	fld    DWORD PTR ds:0x4c7084
  485ba0:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  485ba4:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  485ba7:	3b 44 24 14          	cmp    eax,DWORD PTR [esp+0x14]
  485bab:	75 37                	jne    0x485be4
  485bad:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  485bb1:	89 5c 24 1c          	mov    DWORD PTR [esp+0x1c],ebx
  485bb5:	df 6c 24 18          	fild   QWORD PTR [esp+0x18]
  485bb9:	40                   	inc    eax
  485bba:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
  485bbe:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  485bc2:	89 59 28             	mov    DWORD PTR [ecx+0x28],ebx
  485bc5:	dc 0d c8 79 4c 00    	fmul   QWORD PTR ds:0x4c79c8
  485bcb:	c7 41 30 00 00 00 3f 	mov    DWORD PTR [ecx+0x30],0x3f000000
  485bd2:	d9 59 24             	fstp   DWORD PTR [ecx+0x24]
  485bd5:	df 6c 24 20          	fild   QWORD PTR [esp+0x20]
  485bd9:	dc 0d c8 79 4c 00    	fmul   QWORD PTR ds:0x4c79c8
  485bdf:	d9 59 2c             	fstp   DWORD PTR [ecx+0x2c]
  485be2:	eb 39                	jmp    0x485c1d
  485be4:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  485be8:	89 5c 24 2c          	mov    DWORD PTR [esp+0x2c],ebx
  485bec:	df 6c 24 28          	fild   QWORD PTR [esp+0x28]
  485bf0:	40                   	inc    eax
  485bf1:	89 5c 24 34          	mov    DWORD PTR [esp+0x34],ebx
  485bf5:	89 44 24 30          	mov    DWORD PTR [esp+0x30],eax
  485bf9:	c7 41 28 00 00 00 3f 	mov    DWORD PTR [ecx+0x28],0x3f000000
  485c00:	dc 0d c8 79 4c 00    	fmul   QWORD PTR ds:0x4c79c8
  485c06:	c7 41 30 00 00 80 3f 	mov    DWORD PTR [ecx+0x30],0x3f800000
  485c0d:	d9 59 24             	fstp   DWORD PTR [ecx+0x24]
  485c10:	df 6c 24 30          	fild   QWORD PTR [esp+0x30]
  485c14:	dc 0d c8 79 4c 00    	fmul   QWORD PTR ds:0x4c79c8
  485c1a:	d9 59 2c             	fstp   DWORD PTR [ecx+0x2c]
  485c1d:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  485c20:	db 44 0f 48          	fild   DWORD PTR [edi+ecx*1+0x48]
  485c24:	8d 04 0f             	lea    eax,[edi+ecx*1]
  485c27:	d8 48 3c             	fmul   DWORD PTR [eax+0x3c]
  485c2a:	c7 40 44 ff ff ff ff 	mov    DWORD PTR [eax+0x44],0xffffffff
  485c31:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  485c34:	d8 0d 34 71 4c 00    	fmul   DWORD PTR ds:0x4c7134
  485c3a:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  485c3e:	d8 05 14 71 4c 00    	fadd   DWORD PTR ds:0x4c7114
  485c44:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  485c47:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  485c4a:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  485c4d:	8b 44 0f 54          	mov    eax,DWORD PTR [edi+ecx*1+0x54]
  485c51:	89 18                	mov    DWORD PTR [eax],ebx
  485c53:	89 58 04             	mov    DWORD PTR [eax+0x4],ebx
  485c56:	89 58 08             	mov    DWORD PTR [eax+0x8],ebx
  485c59:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  485c5c:	8b 44 07 54          	mov    eax,DWORD PTR [edi+eax*1+0x54]
  485c60:	8d 48 0c             	lea    ecx,[eax+0xc]
  485c63:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  485c67:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  485c6b:	66 89 58 3c          	mov    WORD PTR [eax+0x3c],bx
  485c6f:	89 11                	mov    DWORD PTR [ecx],edx
  485c71:	8b 54 24 40          	mov    edx,DWORD PTR [esp+0x40]
  485c75:	89 69 04             	mov    DWORD PTR [ecx+0x4],ebp
  485c78:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  485c7b:	8a 48 3f             	mov    cl,BYTE PTR [eax+0x3f]
  485c7e:	80 c9 1c             	or     cl,0x1c
  485c81:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  485c84:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  485c87:	8b 5c 07 44          	mov    ebx,DWORD PTR [edi+eax*1+0x44]
  485c8b:	8d 2c 07             	lea    ebp,[edi+eax*1]
  485c8e:	81 e3 ff ff ff 00    	and    ebx,0xffffff
  485c94:	e8 a7 d3 02 00       	call   0x4b3040
  485c99:	8b 4d 54             	mov    ecx,DWORD PTR [ebp+0x54]
  485c9c:	83 c7 60             	add    edi,0x60
  485c9f:	c1 e0 18             	shl    eax,0x18
  485ca2:	0b d8                	or     ebx,eax
  485ca4:	8b 44 24 48          	mov    eax,DWORD PTR [esp+0x48]
  485ca8:	89 59 34             	mov    DWORD PTR [ecx+0x34],ebx
  485cab:	8b 0e                	mov    ecx,DWORD PTR [esi]
  485cad:	40                   	inc    eax
  485cae:	3b c1                	cmp    eax,ecx
  485cb0:	89 44 24 48          	mov    DWORD PTR [esp+0x48],eax
  485cb4:	0f 82 5a fe ff ff    	jb     0x485b14
  485cba:	5f                   	pop    edi
  485cbb:	5d                   	pop    ebp
  485cbc:	5e                   	pop    esi
  485cbd:	5b                   	pop    ebx
  485cbe:	83 c4 34             	add    esp,0x34
  485cc1:	c3                   	ret
  485cc2:	90                   	nop
  485cc3:	90                   	nop
  485cc4:	90                   	nop
  485cc5:	90                   	nop
  485cc6:	90                   	nop
  485cc7:	90                   	nop
  485cc8:	90                   	nop
  485cc9:	90                   	nop
  485cca:	90                   	nop
  485ccb:	90                   	nop
  485ccc:	90                   	nop
  485ccd:	90                   	nop
  485cce:	90                   	nop
  485ccf:	90                   	nop
  485cd0:	cc                   	int3
  485cd1:	cc                   	int3
  485cd2:	cc                   	int3
  485cd3:	cc                   	int3
  485cd4:	cc                   	int3
  485cd5:	cc                   	int3
  485cd6:	cc                   	int3
  485cd7:	cc                   	int3
  485cd8:	cc                   	int3
  485cd9:	cc                   	int3
  485cda:	cc                   	int3
  485cdb:	cc                   	int3
  485cdc:	cc                   	int3
  485cdd:	cc                   	int3
  485cde:	cc                   	int3
  485cdf:	cc                   	int3
  485ce0:	cc                   	int3
  485ce1:	cc                   	int3
  485ce2:	cc                   	int3
  485ce3:	cc                   	int3
  485ce4:	cc                   	int3
  485ce5:	cc                   	int3
  485ce6:	cc                   	int3
  485ce7:	cc                   	int3
  485ce8:	cc                   	int3
  485ce9:	cc                   	int3
  485cea:	cc                   	int3
  485ceb:	cc                   	int3
  485cec:	cc                   	int3
  485ced:	cc                   	int3
  485cee:	cc                   	int3
  485cef:	cc                   	int3
  485cf0:	cc                   	int3
  485cf1:	cc                   	int3
  485cf2:	cc                   	int3
  485cf3:	cc                   	int3
  485cf4:	cc                   	int3
  485cf5:	cc                   	int3
  485cf6:	cc                   	int3
  485cf7:	cc                   	int3
  485cf8:	cc                   	int3
  485cf9:	cc                   	int3
  485cfa:	cc                   	int3
  485cfb:	cc                   	int3
  485cfc:	cc                   	int3
  485cfd:	cc                   	int3
  485cfe:	cc                   	int3
  485cff:	cc                   	int3
  485d00:	cc                   	int3
  485d01:	cc                   	int3
  485d02:	cc                   	int3
  485d03:	cc                   	int3
  485d04:	cc                   	int3
  485d05:	cc                   	int3
  485d06:	cc                   	int3
  485d07:	cc                   	int3
  485d08:	cc                   	int3
  485d09:	cc                   	int3
  485d0a:	cc                   	int3
  485d0b:	cc                   	int3
  485d0c:	cc                   	int3
  485d0d:	cc                   	int3
  485d0e:	cc                   	int3
  485d0f:	cc                   	int3
  485d10:	cc                   	int3
  485d11:	cc                   	int3
  485d12:	cc                   	int3
  485d13:	cc                   	int3
  485d14:	cc                   	int3
  485d15:	cc                   	int3
  485d16:	cc                   	int3
  485d17:	cc                   	int3
  485d18:	cc                   	int3
  485d19:	cc                   	int3
  485d1a:	cc                   	int3
  485d1b:	cc                   	int3
  485d1c:	cc                   	int3
  485d1d:	cc                   	int3
  485d1e:	cc                   	int3
  485d1f:	cc                   	int3
  485d20:	cc                   	int3
  485d21:	cc                   	int3
  485d22:	cc                   	int3
  485d23:	cc                   	int3
  485d24:	cc                   	int3
  485d25:	cc                   	int3
  485d26:	cc                   	int3
  485d27:	cc                   	int3
  485d28:	cc                   	int3
  485d29:	cc                   	int3
  485d2a:	cc                   	int3
  485d2b:	cc                   	int3
  485d2c:	cc                   	int3
  485d2d:	cc                   	int3
  485d2e:	cc                   	int3
  485d2f:	cc                   	int3
  485d30:	cc                   	int3
  485d31:	cc                   	int3
  485d32:	cc                   	int3
  485d33:	cc                   	int3
  485d34:	cc                   	int3
  485d35:	cc                   	int3
  485d36:	cc                   	int3
  485d37:	cc                   	int3
  485d38:	cc                   	int3
  485d39:	cc                   	int3
  485d3a:	cc                   	int3
  485d3b:	cc                   	int3
  485d3c:	cc                   	int3
  485d3d:	cc                   	int3
  485d3e:	cc                   	int3
  485d3f:	cc                   	int3
  485d40:	cc                   	int3
  485d41:	cc                   	int3
  485d42:	cc                   	int3
  485d43:	cc                   	int3
  485d44:	cc                   	int3
  485d45:	cc                   	int3
  485d46:	cc                   	int3
  485d47:	cc                   	int3
  485d48:	cc                   	int3
  485d49:	cc                   	int3
  485d4a:	cc                   	int3
  485d4b:	cc                   	int3
  485d4c:	cc                   	int3
  485d4d:	cc                   	int3
  485d4e:	cc                   	int3
  485d4f:	cc                   	int3
  485d50:	cc                   	int3
  485d51:	cc                   	int3
  485d52:	cc                   	int3
  485d53:	cc                   	int3
  485d54:	cc                   	int3
  485d55:	cc                   	int3
  485d56:	cc                   	int3
  485d57:	cc                   	int3
  485d58:	cc                   	int3
  485d59:	cc                   	int3
  485d5a:	cc                   	int3
  485d5b:	cc                   	int3
  485d5c:	cc                   	int3
  485d5d:	cc                   	int3
  485d5e:	cc                   	int3
  485d5f:	cc                   	int3
