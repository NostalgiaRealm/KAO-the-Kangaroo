
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047c800 <.text+0x7b800>:
  47c800:	55                   	push   ebp
  47c801:	56                   	push   esi
  47c802:	57                   	push   edi
  47c803:	e8 be 4f f8 ff       	call   0x4017c6
  47c808:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]
  47c80c:	8b 6c 24 14          	mov    ebp,DWORD PTR [esp+0x14]
  47c810:	33 ff                	xor    edi,edi
  47c812:	89 7e 48             	mov    DWORD PTR [esi+0x48],edi
  47c815:	8b 45 00             	mov    eax,DWORD PTR [ebp+0x0]
  47c818:	89 06                	mov    DWORD PTR [esi],eax
  47c81a:	8b 4d 04             	mov    ecx,DWORD PTR [ebp+0x4]
  47c81d:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  47c820:	8b 55 08             	mov    edx,DWORD PTR [ebp+0x8]
  47c823:	dd d8                	fstp   st(0)
  47c825:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  47c828:	e8 99 4f f8 ff       	call   0x4017c6
  47c82d:	dc 0d b0 74 4c 00    	fmul   QWORD PTR ds:0x4c74b0
  47c833:	c7 46 10 00 00 a0 40 	mov    DWORD PTR [esi+0x10],0x40a00000
  47c83a:	d8 2d f8 74 4c 00    	fsubr  DWORD PTR ds:0x4c74f8
  47c840:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  47c843:	e8 7e 4f f8 ff       	call   0x4017c6
  47c848:	dc 0d b0 74 4c 00    	fmul   QWORD PTR ds:0x4c74b0
  47c84e:	89 7e 18             	mov    DWORD PTR [esi+0x18],edi
  47c851:	c7 46 1c 9a 99 99 bf 	mov    DWORD PTR [esi+0x1c],0xbf99999a
  47c858:	89 7e 20             	mov    DWORD PTR [esi+0x20],edi
  47c85b:	d8 2d f8 74 4c 00    	fsubr  DWORD PTR ds:0x4c74f8
  47c861:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  47c864:	e8 5d 4f f8 ff       	call   0x4017c6
  47c869:	dc 05 08 71 4c 00    	fadd   QWORD PTR ds:0x4c7108
  47c86f:	d9 5e 3c             	fstp   DWORD PTR [esi+0x3c]
  47c872:	e8 4f 4f f8 ff       	call   0x4017c6
  47c877:	dc 0d 40 77 4c 00    	fmul   QWORD PTR ds:0x4c7740
  47c87d:	e8 be 67 03 00       	call   0x4b3040
  47c882:	2b c7                	sub    eax,edi
  47c884:	0f 84 91 00 00 00    	je     0x47c91b
  47c88a:	48                   	dec    eax
  47c88b:	74 71                	je     0x47c8fe
  47c88d:	48                   	dec    eax
  47c88e:	74 54                	je     0x47c8e4
  47c890:	e8 31 4f f8 ff       	call   0x4017c6
  47c895:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c89b:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  47c89f:	e8 22 4f f8 ff       	call   0x4017c6
  47c8a4:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c8aa:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  47c8ae:	e8 13 4f f8 ff       	call   0x4017c6
  47c8b3:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c8b9:	e8 82 67 03 00       	call   0x4b3040
  47c8be:	d9 44 24 10          	fld    DWORD PTR [esp+0x10]
  47c8c2:	8b f8                	mov    edi,eax
  47c8c4:	81 cf 00 ff ff ff    	or     edi,0xffffff00
  47c8ca:	c1 e7 08             	shl    edi,0x8
  47c8cd:	e8 6e 67 03 00       	call   0x4b3040
  47c8d2:	d9 44 24 14          	fld    DWORD PTR [esp+0x14]
  47c8d6:	0b f8                	or     edi,eax
  47c8d8:	c1 e7 08             	shl    edi,0x8
  47c8db:	e8 60 67 03 00       	call   0x4b3040
  47c8e0:	0b f8                	or     edi,eax
  47c8e2:	eb 3c                	jmp    0x47c920
  47c8e4:	e8 dd 4e f8 ff       	call   0x4017c6
  47c8e9:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c8ef:	e8 4c 67 03 00       	call   0x4b3040
  47c8f4:	8b f8                	mov    edi,eax
  47c8f6:	81 cf 00 64 64 ff    	or     edi,0xff646400
  47c8fc:	eb 22                	jmp    0x47c920
  47c8fe:	e8 c3 4e f8 ff       	call   0x4017c6
  47c903:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47c909:	e8 32 67 03 00       	call   0x4b3040
  47c90e:	8b f8                	mov    edi,eax
  47c910:	c1 e7 08             	shl    edi,0x8
  47c913:	81 cf 64 00 64 ff    	or     edi,0xff640064
  47c919:	eb 05                	jmp    0x47c920
  47c91b:	bf 64 64 ff ff       	mov    edi,0xffff6464
  47c920:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47c923:	89 7e 44             	mov    DWORD PTR [esi+0x44],edi
  47c926:	83 f8 ff             	cmp    eax,0xffffffff
  47c929:	75 2a                	jne    0x47c955
  47c92b:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47c932:	a1 10 cc 58 00       	mov    eax,ds:0x58cc10
  47c937:	8b 4d 4c             	mov    ecx,DWORD PTR [ebp+0x4c]
  47c93a:	50                   	push   eax
  47c93b:	51                   	push   ecx
  47c93c:	e8 3c 60 f8 ff       	call   0x40297d
  47c941:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47c944:	c7 40 34 00 00 00 00 	mov    DWORD PTR [eax+0x34],0x0
  47c94b:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  47c94e:	83 c4 08             	add    esp,0x8
  47c951:	c6 42 3e 01          	mov    BYTE PTR [edx+0x3e],0x1
  47c955:	5f                   	pop    edi
  47c956:	5e                   	pop    esi
  47c957:	5d                   	pop    ebp
  47c958:	c3                   	ret
  47c959:	90                   	nop
  47c95a:	90                   	nop
  47c95b:	90                   	nop
  47c95c:	90                   	nop
  47c95d:	90                   	nop
  47c95e:	90                   	nop
  47c95f:	90                   	nop
  47c960:	cc                   	int3
  47c961:	cc                   	int3
  47c962:	cc                   	int3
  47c963:	cc                   	int3
  47c964:	cc                   	int3
  47c965:	cc                   	int3
  47c966:	cc                   	int3
  47c967:	cc                   	int3
  47c968:	cc                   	int3
  47c969:	cc                   	int3
  47c96a:	cc                   	int3
  47c96b:	cc                   	int3
  47c96c:	cc                   	int3
  47c96d:	cc                   	int3
  47c96e:	cc                   	int3
  47c96f:	cc                   	int3
  47c970:	cc                   	int3
  47c971:	cc                   	int3
  47c972:	cc                   	int3
  47c973:	cc                   	int3
  47c974:	cc                   	int3
  47c975:	cc                   	int3
  47c976:	cc                   	int3
  47c977:	cc                   	int3
  47c978:	cc                   	int3
  47c979:	cc                   	int3
  47c97a:	cc                   	int3
  47c97b:	cc                   	int3
  47c97c:	cc                   	int3
  47c97d:	cc                   	int3
  47c97e:	cc                   	int3
  47c97f:	cc                   	int3
  47c980:	cc                   	int3
  47c981:	cc                   	int3
  47c982:	cc                   	int3
  47c983:	cc                   	int3
  47c984:	cc                   	int3
  47c985:	cc                   	int3
  47c986:	cc                   	int3
  47c987:	cc                   	int3
  47c988:	cc                   	int3
  47c989:	cc                   	int3
  47c98a:	cc                   	int3
  47c98b:	cc                   	int3
  47c98c:	cc                   	int3
  47c98d:	cc                   	int3
  47c98e:	cc                   	int3
  47c98f:	cc                   	int3
  47c990:	cc                   	int3
  47c991:	cc                   	int3
  47c992:	cc                   	int3
  47c993:	cc                   	int3
  47c994:	cc                   	int3
  47c995:	cc                   	int3
  47c996:	cc                   	int3
  47c997:	cc                   	int3
  47c998:	cc                   	int3
  47c999:	cc                   	int3
  47c99a:	cc                   	int3
  47c99b:	cc                   	int3
  47c99c:	cc                   	int3
  47c99d:	cc                   	int3
  47c99e:	cc                   	int3
  47c99f:	cc                   	int3
  47c9a0:	cc                   	int3
  47c9a1:	cc                   	int3
  47c9a2:	cc                   	int3
  47c9a3:	cc                   	int3
  47c9a4:	cc                   	int3
  47c9a5:	cc                   	int3
  47c9a6:	cc                   	int3
  47c9a7:	cc                   	int3
  47c9a8:	cc                   	int3
  47c9a9:	cc                   	int3
  47c9aa:	cc                   	int3
  47c9ab:	cc                   	int3
  47c9ac:	cc                   	int3
  47c9ad:	cc                   	int3
  47c9ae:	cc                   	int3
  47c9af:	cc                   	int3
  47c9b0:	cc                   	int3
  47c9b1:	cc                   	int3
  47c9b2:	cc                   	int3
  47c9b3:	cc                   	int3
  47c9b4:	cc                   	int3
  47c9b5:	cc                   	int3
  47c9b6:	cc                   	int3
  47c9b7:	cc                   	int3
  47c9b8:	cc                   	int3
  47c9b9:	cc                   	int3
  47c9ba:	cc                   	int3
  47c9bb:	cc                   	int3
  47c9bc:	cc                   	int3
  47c9bd:	cc                   	int3
  47c9be:	cc                   	int3
  47c9bf:	cc                   	int3
