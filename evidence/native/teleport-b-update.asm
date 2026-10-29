
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0048b830 <.text+0x8a830>:
  48b830:	83 ec 14             	sub    esp,0x14
  48b833:	53                   	push   ebx
  48b834:	55                   	push   ebp
  48b835:	56                   	push   esi
  48b836:	8b 74 24 24          	mov    esi,DWORD PTR [esp+0x24]
  48b83a:	33 db                	xor    ebx,ebx
  48b83c:	57                   	push   edi
  48b83d:	8b 96 88 00 00 00    	mov    edx,DWORD PTR [esi+0x88]
  48b843:	8b 06                	mov    eax,DWORD PTR [esi]
  48b845:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  48b848:	42                   	inc    edx
  48b849:	3b c1                	cmp    eax,ecx
  48b84b:	89 96 88 00 00 00    	mov    DWORD PTR [esi+0x88],edx
  48b851:	7d 31                	jge    0x48b884
  48b853:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  48b859:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  48b85f:	3b ca                	cmp    ecx,edx
  48b861:	7c 21                	jl     0x48b884
  48b863:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  48b866:	8d 04 40             	lea    eax,[eax+eax*2]
  48b869:	c1 e0 05             	shl    eax,0x5
  48b86c:	8d 56 1c             	lea    edx,[esi+0x1c]
  48b86f:	03 c7                	add    eax,edi
  48b871:	52                   	push   edx
  48b872:	50                   	push   eax
  48b873:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  48b876:	8b 06                	mov    eax,DWORD PTR [esi]
  48b878:	83 c4 08             	add    esp,0x8
  48b87b:	40                   	inc    eax
  48b87c:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  48b882:	89 06                	mov    DWORD PTR [esi],eax
  48b884:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  48b88a:	8d 46 1c             	lea    eax,[esi+0x1c]
  48b88d:	41                   	inc    ecx
  48b88e:	8b d0                	mov    edx,eax
  48b890:	89 8e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ecx
  48b896:	8d 48 24             	lea    ecx,[eax+0x24]
  48b899:	8b 3a                	mov    edi,DWORD PTR [edx]
  48b89b:	89 5c 24 14          	mov    DWORD PTR [esp+0x14],ebx
  48b89f:	89 39                	mov    DWORD PTR [ecx],edi
  48b8a1:	33 ed                	xor    ebp,ebp
  48b8a3:	8b 7a 04             	mov    edi,DWORD PTR [edx+0x4]
  48b8a6:	89 79 04             	mov    DWORD PTR [ecx+0x4],edi
  48b8a9:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  48b8ac:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  48b8af:	8b 48 34             	mov    ecx,DWORD PTR [eax+0x34]
  48b8b2:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  48b8b6:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  48b8ba:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  48b8c0:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  48b8c4:	dc 0d 68 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a68
  48b8ca:	d9 c1                	fld    st(1)
  48b8cc:	de f9                	fdivp  st(1),st
  48b8ce:	d9 fe                	fsin
  48b8d0:	dc 0d 28 71 4c 00    	fmul   QWORD PTR ds:0x4c7128
  48b8d6:	d8 40 0c             	fadd   DWORD PTR [eax+0xc]
  48b8d9:	d9 18                	fstp   DWORD PTR [eax]
  48b8db:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  48b8e1:	dc 0d 18 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a18
  48b8e7:	d9 fe                	fsin
  48b8e9:	dc 05 70 70 4c 00    	fadd   QWORD PTR ds:0x4c7070
  48b8ef:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  48b8f5:	dc 0d 30 70 4c 00    	fmul   QWORD PTR ds:0x4c7030
  48b8fb:	d8 40 10             	fadd   DWORD PTR [eax+0x10]
  48b8fe:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  48b901:	db 86 88 00 00 00    	fild   DWORD PTR [esi+0x88]
  48b907:	dc 0d 68 7a 4c 00    	fmul   QWORD PTR ds:0x4c7a68
  48b90d:	d9 c9                	fxch   st(1)
  48b90f:	de f9                	fdivp  st(1),st
  48b911:	d9 ff                	fcos
  48b913:	dc 0d 28 71 4c 00    	fmul   QWORD PTR ds:0x4c7128
  48b919:	d8 40 14             	fadd   DWORD PTR [eax+0x14]
  48b91c:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  48b91f:	39 1e                	cmp    DWORD PTR [esi],ebx
  48b921:	0f 86 4d 01 00 00    	jbe    0x48ba74
  48b927:	33 ff                	xor    edi,edi
  48b929:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48b92c:	8b c7                	mov    eax,edi
  48b92e:	03 c2                	add    eax,edx
  48b930:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48b933:	d8 00                	fadd   DWORD PTR [eax]
  48b935:	d9 18                	fstp   DWORD PTR [eax]
  48b937:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48b93a:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  48b93d:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  48b940:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48b943:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  48b946:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  48b949:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  48b94c:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  48b94f:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  48b952:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  48b955:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  48b958:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  48b95b:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  48b95e:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  48b961:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  48b964:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  48b967:	41                   	inc    ecx
  48b968:	89 48 48             	mov    DWORD PTR [eax+0x48],ecx
  48b96b:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  48b96e:	db 44 17 48          	fild   DWORD PTR [edi+edx*1+0x48]
  48b972:	8d 0c 17             	lea    ecx,[edi+edx*1]
  48b975:	da 71 4c             	fidiv  DWORD PTR [ecx+0x4c]
  48b978:	d9 54 24 28          	fst    DWORD PTR [esp+0x28]
  48b97c:	dc 1d 70 70 4c 00    	fcomp  QWORD PTR ds:0x4c7070
  48b982:	df e0                	fnstsw ax
  48b984:	f6 c4 41             	test   ah,0x41
  48b987:	75 08                	jne    0x48b991
  48b989:	c7 44 24 28 00 00 80 	mov    DWORD PTR [esp+0x28],0x3f800000
  48b990:	3f 
  48b991:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  48b995:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  48b99b:	8b c1                	mov    eax,ecx
  48b99d:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  48b9a3:	8b 10                	mov    edx,DWORD PTR [eax]
  48b9a5:	d9 c0                	fld    st(0)
  48b9a7:	d8 49 3c             	fmul   DWORD PTR [ecx+0x3c]
  48b9aa:	8b 58 04             	mov    ebx,DWORD PTR [eax+0x4]
  48b9ad:	dc 0d b8 79 4c 00    	fmul   QWORD PTR ds:0x4c79b8
  48b9b3:	d9 44 24 28          	fld    DWORD PTR [esp+0x28]
  48b9b7:	dc 1d 70 74 4c 00    	fcomp  QWORD PTR ds:0x4c7470
  48b9bd:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  48b9c0:	89 44 24 20          	mov    DWORD PTR [esp+0x20],eax
  48b9c4:	df e0                	fnstsw ax
  48b9c6:	f6 c4 01             	test   ah,0x1
  48b9c9:	74 0a                	je     0x48b9d5
  48b9cb:	d8 4c 24 28          	fmul   DWORD PTR [esp+0x28]
  48b9cf:	dc 0d 60 74 4c 00    	fmul   QWORD PTR ds:0x4c7460
  48b9d5:	8b 41 54             	mov    eax,DWORD PTR [ecx+0x54]
  48b9d8:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  48b9db:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  48b9de:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48b9e1:	8d 04 0f             	lea    eax,[edi+ecx*1]
  48b9e4:	8b 4c 0f 48          	mov    ecx,DWORD PTR [edi+ecx*1+0x48]
  48b9e8:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  48b9eb:	8d 4c 4d 00          	lea    ecx,[ebp+ecx*2+0x0]
  48b9ef:	8d 68 0c             	lea    ebp,[eax+0xc]
  48b9f2:	c1 e1 0a             	shl    ecx,0xa
  48b9f5:	89 55 00             	mov    DWORD PTR [ebp+0x0],edx
  48b9f8:	8b 54 24 20          	mov    edx,DWORD PTR [esp+0x20]
  48b9fc:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  48ba00:	89 5d 04             	mov    DWORD PTR [ebp+0x4],ebx
  48ba03:	33 db                	xor    ebx,ebx
  48ba05:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  48ba0b:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  48ba0f:	0f 94 c1             	sete   cl
  48ba12:	89 55 08             	mov    DWORD PTR [ebp+0x8],edx
  48ba15:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  48ba18:	80 e1 01             	and    cl,0x1
  48ba1b:	80 e2 ef             	and    dl,0xef
  48ba1e:	c0 e1 04             	shl    cl,0x4
  48ba21:	0a ca                	or     cl,dl
  48ba23:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  48ba27:	80 c9 0c             	or     cl,0xc
  48ba2a:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  48ba2d:	e8 0e 76 02 00       	call   0x4b3040
  48ba32:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  48ba35:	c1 e0 18             	shl    eax,0x18
  48ba38:	8b 54 0f 54          	mov    edx,DWORD PTR [edi+ecx*1+0x54]
  48ba3c:	0d ff ff ff 00       	or     eax,0xffffff
  48ba41:	89 42 34             	mov    DWORD PTR [edx+0x34],eax
  48ba44:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  48ba47:	03 c7                	add    eax,edi
  48ba49:	8b 48 48             	mov    ecx,DWORD PTR [eax+0x48]
  48ba4c:	8b 50 4c             	mov    edx,DWORD PTR [eax+0x4c]
  48ba4f:	3b ca                	cmp    ecx,edx
  48ba51:	7c 0b                	jl     0x48ba5e
  48ba53:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  48ba56:	51                   	push   ecx
  48ba57:	50                   	push   eax
  48ba58:	ff 56 0c             	call   DWORD PTR [esi+0xc]
  48ba5b:	83 c4 08             	add    esp,0x8
  48ba5e:	8b 6c 24 10          	mov    ebp,DWORD PTR [esp+0x10]
  48ba62:	8b 06                	mov    eax,DWORD PTR [esi]
  48ba64:	45                   	inc    ebp
  48ba65:	83 c7 60             	add    edi,0x60
  48ba68:	3b e8                	cmp    ebp,eax
  48ba6a:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  48ba6e:	0f 82 b5 fe ff ff    	jb     0x48b929
  48ba74:	8b 4e 64             	mov    ecx,DWORD PTR [esi+0x64]
  48ba77:	8d 46 1c             	lea    eax,[esi+0x1c]
  48ba7a:	3b cb                	cmp    ecx,ebx
  48ba7c:	74 10                	je     0x48ba8e
  48ba7e:	8b 96 98 00 00 00    	mov    edx,DWORD PTR [esi+0x98]
  48ba84:	50                   	push   eax
  48ba85:	52                   	push   edx
  48ba86:	e8 a6 56 f7 ff       	call   0x401131
  48ba8b:	83 c4 08             	add    esp,0x8
  48ba8e:	5f                   	pop    edi
  48ba8f:	5e                   	pop    esi
  48ba90:	5d                   	pop    ebp
  48ba91:	5b                   	pop    ebx
  48ba92:	83 c4 14             	add    esp,0x14
  48ba95:	c3                   	ret
  48ba96:	90                   	nop
  48ba97:	90                   	nop
  48ba98:	90                   	nop
  48ba99:	90                   	nop
  48ba9a:	90                   	nop
  48ba9b:	90                   	nop
  48ba9c:	90                   	nop
  48ba9d:	90                   	nop
  48ba9e:	90                   	nop
  48ba9f:	90                   	nop
  48baa0:	cc                   	int3
  48baa1:	cc                   	int3
  48baa2:	cc                   	int3
  48baa3:	cc                   	int3
  48baa4:	cc                   	int3
  48baa5:	cc                   	int3
  48baa6:	cc                   	int3
  48baa7:	cc                   	int3
  48baa8:	cc                   	int3
  48baa9:	cc                   	int3
  48baaa:	cc                   	int3
  48baab:	cc                   	int3
  48baac:	cc                   	int3
  48baad:	cc                   	int3
  48baae:	cc                   	int3
  48baaf:	cc                   	int3
  48bab0:	cc                   	int3
  48bab1:	cc                   	int3
  48bab2:	cc                   	int3
  48bab3:	cc                   	int3
  48bab4:	cc                   	int3
  48bab5:	cc                   	int3
  48bab6:	cc                   	int3
  48bab7:	cc                   	int3
  48bab8:	cc                   	int3
  48bab9:	cc                   	int3
  48baba:	cc                   	int3
  48babb:	cc                   	int3
  48babc:	cc                   	int3
  48babd:	cc                   	int3
  48babe:	cc                   	int3
  48babf:	cc                   	int3
  48bac0:	cc                   	int3
  48bac1:	cc                   	int3
  48bac2:	cc                   	int3
  48bac3:	cc                   	int3
  48bac4:	cc                   	int3
  48bac5:	cc                   	int3
  48bac6:	cc                   	int3
  48bac7:	cc                   	int3
  48bac8:	cc                   	int3
  48bac9:	cc                   	int3
  48baca:	cc                   	int3
  48bacb:	cc                   	int3
  48bacc:	cc                   	int3
  48bacd:	cc                   	int3
  48bace:	cc                   	int3
  48bacf:	cc                   	int3
  48bad0:	cc                   	int3
  48bad1:	cc                   	int3
  48bad2:	cc                   	int3
  48bad3:	cc                   	int3
  48bad4:	cc                   	int3
  48bad5:	cc                   	int3
  48bad6:	cc                   	int3
  48bad7:	cc                   	int3
  48bad8:	cc                   	int3
  48bad9:	cc                   	int3
  48bada:	cc                   	int3
  48badb:	cc                   	int3
  48badc:	cc                   	int3
  48badd:	cc                   	int3
  48bade:	cc                   	int3
  48badf:	cc                   	int3
  48bae0:	cc                   	int3
  48bae1:	cc                   	int3
  48bae2:	cc                   	int3
  48bae3:	cc                   	int3
  48bae4:	cc                   	int3
  48bae5:	cc                   	int3
  48bae6:	cc                   	int3
  48bae7:	cc                   	int3
  48bae8:	cc                   	int3
  48bae9:	cc                   	int3
  48baea:	cc                   	int3
  48baeb:	cc                   	int3
  48baec:	cc                   	int3
  48baed:	cc                   	int3
  48baee:	cc                   	int3
  48baef:	cc                   	int3
  48baf0:	cc                   	int3
  48baf1:	cc                   	int3
  48baf2:	cc                   	int3
  48baf3:	cc                   	int3
  48baf4:	cc                   	int3
  48baf5:	cc                   	int3
  48baf6:	cc                   	int3
  48baf7:	cc                   	int3
  48baf8:	cc                   	int3
  48baf9:	cc                   	int3
  48bafa:	cc                   	int3
  48bafb:	cc                   	int3
  48bafc:	cc                   	int3
  48bafd:	cc                   	int3
  48bafe:	cc                   	int3
  48baff:	cc                   	int3
