
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00464710 <.text+0x63710>:
  464710:	5d                   	pop    ebp
  464711:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  464717:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  46471d:	d9 c1                	fld    st(1)
  46471f:	d8 cb                	fmul   st,st(3)
  464721:	d9 c1                	fld    st(1)
  464723:	d8 cd                	fmul   st,st(5)
  464725:	de c1                	faddp  st(1),st
  464727:	d8 2d 38 8d 57 00    	fsubr  DWORD PTR ds:0x578d38
  46472d:	d9 1d 38 8d 57 00    	fstp   DWORD PTR ds:0x578d38
  464733:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
  464737:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  46473d:	d8 05 3c 8d 57 00    	fadd   DWORD PTR ds:0x578d3c
  464743:	d9 1d 3c 8d 57 00    	fstp   DWORD PTR ds:0x578d3c
  464749:	d8 ca                	fmul   st,st(2)
  46474b:	d9 c9                	fxch   st(1)
  46474d:	d8 cb                	fmul   st,st(3)
  46474f:	de e9                	fsubp  st(1),st
  464751:	d8 2d 40 8d 57 00    	fsubr  DWORD PTR ds:0x578d40
  464757:	d9 1d 40 8d 57 00    	fstp   DWORD PTR ds:0x578d40
  46475d:	dd d8                	fstp   st(0)
  46475f:	dd d8                	fstp   st(0)
  464761:	83 c4 18             	add    esp,0x18
  464764:	c3                   	ret
  464765:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
  464769:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
  46476d:	8b 15 ac 60 56 00    	mov    edx,DWORD PTR ds:0x5660ac
  464773:	50                   	push   eax
  464774:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  464778:	51                   	push   ecx
  464779:	8b 0d a4 60 56 00    	mov    ecx,DWORD PTR ds:0x5660a4
  46477f:	52                   	push   edx
  464780:	50                   	push   eax
  464781:	8d 54 24 18          	lea    edx,[esp+0x18]
  464785:	51                   	push   ecx
  464786:	52                   	push   edx
  464787:	68 d0 60 56 00       	push   0x5660d0
  46478c:	e8 0a e2 f9 ff       	call   0x40299b
  464791:	d9 05 50 59 56 00    	fld    DWORD PTR ds:0x565950
  464797:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  46479d:	8b 44 24 24          	mov    eax,DWORD PTR [esp+0x24]
  4647a1:	8b 4c 24 28          	mov    ecx,DWORD PTR [esp+0x28]
  4647a5:	8b 54 24 2c          	mov    edx,DWORD PTR [esp+0x2c]
  4647a9:	a3 b4 5a 56 00       	mov    ds:0x565ab4,eax
  4647ae:	d9 c0                	fld    st(0)
  4647b0:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  4647b4:	a1 6c 5a 56 00       	mov    eax,ds:0x565a6c
  4647b9:	83 c4 1c             	add    esp,0x1c
  4647bc:	89 0d b8 5a 56 00    	mov    DWORD PTR ds:0x565ab8,ecx
  4647c2:	66 8b 0d 1e 8d 57 00 	mov    cx,WORD PTR ds:0x578d1e
  4647c9:	3b c5                	cmp    eax,ebp
  4647cb:	89 15 bc 5a 56 00    	mov    DWORD PTR ds:0x565abc,edx
  4647d1:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  4647d5:	d9 c0                	fld    st(0)
  4647d7:	d8 4c 24 0c          	fmul   DWORD PTR [esp+0xc]
  4647db:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  4647df:	d8 4c 24 10          	fmul   DWORD PTR [esp+0x10]
  4647e3:	74 47                	je     0x46482c
  4647e5:	33 c0                	xor    eax,eax
  4647e7:	66 8b c1             	mov    ax,cx
  4647ea:	c1 e8 03             	shr    eax,0x3
  4647ed:	c1 e0 02             	shl    eax,0x2
  4647f0:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  4647f6:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  4647fc:	d9 c1                	fld    st(1)
  4647fe:	d8 cb                	fmul   st,st(3)
  464800:	d9 c1                	fld    st(1)
  464802:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  464806:	de c1                	faddp  st(1),st
  464808:	d8 2d 64 6c 56 00    	fsubr  DWORD PTR ds:0x566c64
  46480e:	d9 1d 64 6c 56 00    	fstp   DWORD PTR ds:0x566c64
  464814:	d8 ca                	fmul   st,st(2)
  464816:	d9 c9                	fxch   st(1)
  464818:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  46481c:	de e9                	fsubp  st(1),st
  46481e:	d8 2d 6c 6c 56 00    	fsubr  DWORD PTR ds:0x566c6c
  464824:	d9 1d 6c 6c 56 00    	fstp   DWORD PTR ds:0x566c6c
  46482a:	eb 11                	jmp    0x46483d
  46482c:	33 c0                	xor    eax,eax
  46482e:	a3 64 6c 56 00       	mov    ds:0x566c64,eax
  464833:	a3 68 6c 56 00       	mov    ds:0x566c68,eax
  464838:	a3 6c 6c 56 00       	mov    ds:0x566c6c,eax
  46483d:	d9 44 24 0c          	fld    DWORD PTR [esp+0xc]
  464841:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  464847:	df e0                	fnstsw ax
  464849:	f6 c4 41             	test   ah,0x41
  46484c:	74 3c                	je     0x46488a
  46484e:	39 2d 30 62 56 00    	cmp    DWORD PTR ds:0x566230,ebp
  464854:	75 28                	jne    0x46487e
  464856:	d9 05 b4 61 56 00    	fld    DWORD PTR ds:0x5661b4
  46485c:	d8 44 24 08          	fadd   DWORD PTR [esp+0x8]
  464860:	8b 54 24 0c          	mov    edx,DWORD PTR [esp+0xc]
  464864:	89 15 c4 5a 56 00    	mov    DWORD PTR ds:0x565ac4,edx
  46486a:	d9 1d c0 5a 56 00    	fstp   DWORD PTR ds:0x565ac0
  464870:	d9 05 a4 61 56 00    	fld    DWORD PTR ds:0x5661a4
  464876:	d8 c1                	fadd   st,st(1)
  464878:	d9 1d c8 5a 56 00    	fstp   DWORD PTR ds:0x565ac8
  46487e:	c7 05 30 62 56 00 01 	mov    DWORD PTR ds:0x566230,0x1
  464885:	00 00 00 
  464888:	eb 06                	jmp    0x464890
  46488a:	89 2d 30 62 56 00    	mov    DWORD PTR ds:0x566230,ebp
  464890:	66 89 4c 24 14       	mov    WORD PTR [esp+0x14],cx
  464895:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]
  464899:	25 ff ff 00 00       	and    eax,0xffff
  46489e:	c1 e8 03             	shr    eax,0x3
  4648a1:	c1 e0 02             	shl    eax,0x2
  4648a4:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  4648aa:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  4648b0:	d9 c0                	fld    st(0)
  4648b2:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  4648b6:	d9 c2                	fld    st(2)
  4648b8:	d8 cc                	fmul   st,st(4)
  4648ba:	de c1                	faddp  st(1),st
  4648bc:	d8 2d 24 8d 57 00    	fsubr  DWORD PTR ds:0x578d24
  4648c2:	d9 1d 24 8d 57 00    	fstp   DWORD PTR ds:0x578d24
  4648c8:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  4648ce:	d8 44 24 0c          	fadd   DWORD PTR [esp+0xc]
  4648d2:	d9 1d 28 8d 57 00    	fstp   DWORD PTR ds:0x578d28
  4648d8:	d8 ca                	fmul   st,st(2)
  4648da:	d9 c9                	fxch   st(1)
  4648dc:	d8 4c 24 08          	fmul   DWORD PTR [esp+0x8]
  4648e0:	de e9                	fsubp  st(1),st
  4648e2:	d8 2d 2c 8d 57 00    	fsubr  DWORD PTR ds:0x578d2c
  4648e8:	d9 1d 2c 8d 57 00    	fstp   DWORD PTR ds:0x578d2c
  4648ee:	dd d8                	fstp   st(0)
  4648f0:	d9 05 8c 60 56 00    	fld    DWORD PTR ds:0x56608c
  4648f6:	dc 1d b0 77 4c 00    	fcomp  QWORD PTR ds:0x4c77b0
  4648fc:	df e0                	fnstsw ax
  4648fe:	f6 c4 41             	test   ah,0x41
  464901:	74 75                	je     0x464978
  464903:	39 2d 98 61 56 00    	cmp    DWORD PTR ds:0x566198,ebp
  464909:	74 6d                	je     0x464978
  46490b:	d9 05 88 60 56 00    	fld    DWORD PTR ds:0x566088
  464911:	d9 05 90 60 56 00    	fld    DWORD PTR ds:0x566090
  464917:	d9 c0                	fld    st(0)
  464919:	d8 c9                	fmul   st,st(1)
  46491b:	d9 c2                	fld    st(2)
  46491d:	d8 cb                	fmul   st,st(3)
  46491f:	de c1                	faddp  st(1),st
  464921:	d9 fa                	fsqrt
  464923:	dd da                	fstp   st(2)
  464925:	dd d8                	fstp   st(0)
  464927:	d9 05 28 8d 57 00    	fld    DWORD PTR ds:0x578d28
  46492d:	d8 e1                	fsub   st,st(1)
  46492f:	d9 1d 28 8d 57 00    	fstp   DWORD PTR ds:0x578d28
  464935:	dc 15 50 76 4c 00    	fcom   QWORD PTR ds:0x4c7650
  46493b:	df e0                	fnstsw ax
  46493d:	f6 c4 41             	test   ah,0x41
  464940:	75 34                	jne    0x464976
  464942:	d9 05 88 60 56 00    	fld    DWORD PTR ds:0x566088
  464948:	d8 0d 8c 60 56 00    	fmul   DWORD PTR ds:0x56608c
  46494e:	d8 f1                	fdiv   st,st(1)
  464950:	d8 05 24 8d 57 00    	fadd   DWORD PTR ds:0x578d24
  464956:	d9 1d 24 8d 57 00    	fstp   DWORD PTR ds:0x578d24
  46495c:	d9 05 90 60 56 00    	fld    DWORD PTR ds:0x566090
  464962:	d8 0d 8c 60 56 00    	fmul   DWORD PTR ds:0x56608c
  464968:	d8 f1                	fdiv   st,st(1)
  46496a:	d8 05 2c 8d 57 00    	fadd   DWORD PTR ds:0x578d2c
  464970:	d9 1d 2c 8d 57 00    	fstp   DWORD PTR ds:0x578d2c
  464976:	dd d8                	fstp   st(0)
  464978:	5d                   	pop    ebp
  464979:	83 c4 18             	add    esp,0x18
  46497c:	c3                   	ret
  46497d:	90                   	nop
  46497e:	90                   	nop
  46497f:	90                   	nop
  464980:	cc                   	int3
  464981:	cc                   	int3
  464982:	cc                   	int3
  464983:	cc                   	int3
  464984:	cc                   	int3
  464985:	cc                   	int3
  464986:	cc                   	int3
  464987:	cc                   	int3
  464988:	cc                   	int3
  464989:	cc                   	int3
  46498a:	cc                   	int3
  46498b:	cc                   	int3
  46498c:	cc                   	int3
  46498d:	cc                   	int3
  46498e:	cc                   	int3
  46498f:	cc                   	int3
  464990:	cc                   	int3
  464991:	cc                   	int3
  464992:	cc                   	int3
  464993:	cc                   	int3
  464994:	cc                   	int3
  464995:	cc                   	int3
  464996:	cc                   	int3
  464997:	cc                   	int3
  464998:	cc                   	int3
  464999:	cc                   	int3
  46499a:	cc                   	int3
  46499b:	cc                   	int3
  46499c:	cc                   	int3
  46499d:	cc                   	int3
  46499e:	cc                   	int3
  46499f:	cc                   	int3
  4649a0:	cc                   	int3
  4649a1:	cc                   	int3
  4649a2:	cc                   	int3
  4649a3:	cc                   	int3
  4649a4:	cc                   	int3
  4649a5:	cc                   	int3
  4649a6:	cc                   	int3
  4649a7:	cc                   	int3
  4649a8:	cc                   	int3
  4649a9:	cc                   	int3
  4649aa:	cc                   	int3
  4649ab:	cc                   	int3
  4649ac:	cc                   	int3
  4649ad:	cc                   	int3
  4649ae:	cc                   	int3
  4649af:	cc                   	int3
  4649b0:	cc                   	int3
  4649b1:	cc                   	int3
  4649b2:	cc                   	int3
  4649b3:	cc                   	int3
  4649b4:	cc                   	int3
  4649b5:	cc                   	int3
  4649b6:	cc                   	int3
  4649b7:	cc                   	int3
  4649b8:	cc                   	int3
  4649b9:	cc                   	int3
  4649ba:	cc                   	int3
  4649bb:	cc                   	int3
  4649bc:	cc                   	int3
  4649bd:	cc                   	int3
  4649be:	cc                   	int3
  4649bf:	cc                   	int3
  4649c0:	cc                   	int3
  4649c1:	cc                   	int3
  4649c2:	cc                   	int3
  4649c3:	cc                   	int3
  4649c4:	cc                   	int3
  4649c5:	cc                   	int3
  4649c6:	cc                   	int3
  4649c7:	cc                   	int3
  4649c8:	cc                   	int3
  4649c9:	cc                   	int3
  4649ca:	cc                   	int3
  4649cb:	cc                   	int3
  4649cc:	cc                   	int3
  4649cd:	cc                   	int3
  4649ce:	cc                   	int3
  4649cf:	cc                   	int3
  4649d0:	cc                   	int3
  4649d1:	cc                   	int3
  4649d2:	cc                   	int3
  4649d3:	cc                   	int3
  4649d4:	cc                   	int3
  4649d5:	cc                   	int3
  4649d6:	cc                   	int3
  4649d7:	cc                   	int3
  4649d8:	cc                   	int3
  4649d9:	cc                   	int3
  4649da:	cc                   	int3
  4649db:	cc                   	int3
  4649dc:	cc                   	int3
  4649dd:	cc                   	int3
  4649de:	cc                   	int3
  4649df:	cc                   	int3
  4649e0:	cc                   	int3
  4649e1:	cc                   	int3
  4649e2:	cc                   	int3
  4649e3:	cc                   	int3
  4649e4:	cc                   	int3
  4649e5:	cc                   	int3
  4649e6:	cc                   	int3
  4649e7:	cc                   	int3
  4649e8:	cc                   	int3
  4649e9:	cc                   	int3
  4649ea:	cc                   	int3
  4649eb:	cc                   	int3
  4649ec:	cc                   	int3
  4649ed:	cc                   	int3
  4649ee:	cc                   	int3
  4649ef:	cc                   	int3
  4649f0:	cc                   	int3
  4649f1:	cc                   	int3
  4649f2:	cc                   	int3
  4649f3:	cc                   	int3
  4649f4:	cc                   	int3
  4649f5:	cc                   	int3
  4649f6:	cc                   	int3
  4649f7:	cc                   	int3
  4649f8:	cc                   	int3
  4649f9:	cc                   	int3
  4649fa:	cc                   	int3
  4649fb:	cc                   	int3
  4649fc:	cc                   	int3
  4649fd:	cc                   	int3
  4649fe:	cc                   	int3
  4649ff:	cc                   	int3
  464a00:	cc                   	int3
  464a01:	cc                   	int3
  464a02:	cc                   	int3
  464a03:	cc                   	int3
  464a04:	cc                   	int3
  464a05:	cc                   	int3
  464a06:	cc                   	int3
  464a07:	cc                   	int3
  464a08:	cc                   	int3
  464a09:	cc                   	int3
  464a0a:	cc                   	int3
  464a0b:	cc                   	int3
  464a0c:	cc                   	int3
  464a0d:	cc                   	int3
  464a0e:	cc                   	int3
  464a0f:	cc                   	int3
  464a10:	cc                   	int3
  464a11:	cc                   	int3
  464a12:	cc                   	int3
  464a13:	cc                   	int3
  464a14:	cc                   	int3
  464a15:	cc                   	int3
  464a16:	cc                   	int3
  464a17:	cc                   	int3
  464a18:	cc                   	int3
  464a19:	cc                   	int3
  464a1a:	cc                   	int3
  464a1b:	cc                   	int3
  464a1c:	cc                   	int3
  464a1d:	cc                   	int3
  464a1e:	cc                   	int3
  464a1f:	cc                   	int3
  464a20:	cc                   	int3
  464a21:	cc                   	int3
  464a22:	cc                   	int3
  464a23:	cc                   	int3
  464a24:	cc                   	int3
  464a25:	cc                   	int3
  464a26:	cc                   	int3
  464a27:	cc                   	int3
  464a28:	cc                   	int3
  464a29:	cc                   	int3
  464a2a:	cc                   	int3
  464a2b:	cc                   	int3
  464a2c:	cc                   	int3
  464a2d:	cc                   	int3
  464a2e:	cc                   	int3
  464a2f:	cc                   	int3
  464a30:	cc                   	int3
  464a31:	cc                   	int3
  464a32:	cc                   	int3
  464a33:	cc                   	int3
  464a34:	cc                   	int3
  464a35:	cc                   	int3
  464a36:	cc                   	int3
  464a37:	cc                   	int3
  464a38:	cc                   	int3
  464a39:	cc                   	int3
  464a3a:	cc                   	int3
  464a3b:	cc                   	int3
  464a3c:	cc                   	int3
  464a3d:	cc                   	int3
  464a3e:	cc                   	int3
  464a3f:	cc                   	int3
  464a40:	cc                   	int3
  464a41:	cc                   	int3
  464a42:	cc                   	int3
  464a43:	cc                   	int3
  464a44:	cc                   	int3
  464a45:	cc                   	int3
  464a46:	cc                   	int3
  464a47:	cc                   	int3
  464a48:	cc                   	int3
  464a49:	cc                   	int3
  464a4a:	cc                   	int3
  464a4b:	cc                   	int3
  464a4c:	cc                   	int3
  464a4d:	cc                   	int3
  464a4e:	cc                   	int3
  464a4f:	cc                   	int3
  464a50:	cc                   	int3
  464a51:	cc                   	int3
  464a52:	cc                   	int3
  464a53:	cc                   	int3
  464a54:	cc                   	int3
  464a55:	cc                   	int3
  464a56:	cc                   	int3
  464a57:	cc                   	int3
  464a58:	cc                   	int3
  464a59:	cc                   	int3
  464a5a:	cc                   	int3
  464a5b:	cc                   	int3
  464a5c:	cc                   	int3
  464a5d:	cc                   	int3
  464a5e:	cc                   	int3
  464a5f:	cc                   	int3
  464a60:	cc                   	int3
  464a61:	cc                   	int3
  464a62:	cc                   	int3
  464a63:	cc                   	int3
  464a64:	cc                   	int3
  464a65:	cc                   	int3
  464a66:	cc                   	int3
  464a67:	cc                   	int3
  464a68:	cc                   	int3
  464a69:	cc                   	int3
  464a6a:	cc                   	int3
  464a6b:	cc                   	int3
  464a6c:	cc                   	int3
  464a6d:	cc                   	int3
  464a6e:	cc                   	int3
  464a6f:	cc                   	int3
  464a70:	cc                   	int3
  464a71:	cc                   	int3
  464a72:	cc                   	int3
  464a73:	cc                   	int3
  464a74:	cc                   	int3
  464a75:	cc                   	int3
  464a76:	cc                   	int3
  464a77:	cc                   	int3
  464a78:	cc                   	int3
  464a79:	cc                   	int3
  464a7a:	cc                   	int3
  464a7b:	cc                   	int3
  464a7c:	cc                   	int3
  464a7d:	cc                   	int3
  464a7e:	cc                   	int3
  464a7f:	cc                   	int3
  464a80:	cc                   	int3
  464a81:	cc                   	int3
  464a82:	cc                   	int3
  464a83:	cc                   	int3
  464a84:	cc                   	int3
  464a85:	cc                   	int3
  464a86:	cc                   	int3
  464a87:	cc                   	int3
  464a88:	cc                   	int3
  464a89:	cc                   	int3
  464a8a:	cc                   	int3
  464a8b:	cc                   	int3
  464a8c:	cc                   	int3
  464a8d:	cc                   	int3
  464a8e:	cc                   	int3
  464a8f:	cc                   	int3
  464a90:	cc                   	int3
  464a91:	cc                   	int3
  464a92:	cc                   	int3
  464a93:	cc                   	int3
  464a94:	cc                   	int3
  464a95:	cc                   	int3
  464a96:	cc                   	int3
  464a97:	cc                   	int3
  464a98:	cc                   	int3
  464a99:	cc                   	int3
  464a9a:	cc                   	int3
  464a9b:	cc                   	int3
  464a9c:	cc                   	int3
  464a9d:	cc                   	int3
  464a9e:	cc                   	int3
  464a9f:	cc                   	int3
  464aa0:	cc                   	int3
  464aa1:	cc                   	int3
  464aa2:	cc                   	int3
  464aa3:	cc                   	int3
  464aa4:	cc                   	int3
  464aa5:	cc                   	int3
  464aa6:	cc                   	int3
  464aa7:	cc                   	int3
  464aa8:	cc                   	int3
  464aa9:	cc                   	int3
  464aaa:	cc                   	int3
  464aab:	cc                   	int3
  464aac:	cc                   	int3
  464aad:	cc                   	int3
  464aae:	cc                   	int3
  464aaf:	cc                   	int3
  464ab0:	db 05 bc 6b 56 00    	fild   DWORD PTR ds:0x566bbc
  464ab6:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  464aba:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]
  464abe:	a3 24 59 56 00       	mov    ds:0x565924,eax
  464ac3:	8b 44 24 0c          	mov    eax,DWORD PTR [esp+0xc]
  464ac7:	d8 4c 24 20          	fmul   DWORD PTR [esp+0x20]
  464acb:	85 c0                	test   eax,eax
  464acd:	89 0d 50 59 56 00    	mov    DWORD PTR ds:0x565950,ecx
  464ad3:	c7 05 18 8d 57 00 00 	mov    DWORD PTR ds:0x578d18,0x0
  464ada:	00 00 00 
  464add:	a3 70 6b 56 00       	mov    ds:0x566b70,eax
  464ae2:	d9 1d 48 5d 56 00    	fstp   DWORD PTR ds:0x565d48
  464ae8:	d9 05 e8 5f 56 00    	fld    DWORD PTR ds:0x565fe8
  464aee:	d8 4c 24 1c          	fmul   DWORD PTR [esp+0x1c]
  464af2:	d9 1d 48 6b 56 00    	fstp   DWORD PTR ds:0x566b48
  464af8:	d9 05 60 6b 56 00    	fld    DWORD PTR ds:0x566b60
  464afe:	d8 4c 24 18          	fmul   DWORD PTR [esp+0x18]
  464b02:	d9 1d dc 5f 56 00    	fstp   DWORD PTR ds:0x565fdc
  464b08:	d9 05 24 6a 56 00    	fld    DWORD PTR ds:0x566a24
  464b0e:	d8 4c 24 24          	fmul   DWORD PTR [esp+0x24]
  464b12:	d9 1d 78 5c 56 00    	fstp   DWORD PTR ds:0x565c78
  464b18:	75 2a                	jne    0x464b44
  464b1a:	8b 44 24 08          	mov    eax,DWORD PTR [esp+0x8]
  464b1e:	8b 4c 24 04          	mov    ecx,DWORD PTR [esp+0x4]
  464b22:	a3 08 8d 57 00       	mov    ds:0x578d08,eax
  464b27:	40                   	inc    eax
  464b28:	33 d2                	xor    edx,edx
  464b2a:	89 0d a4 60 56 00    	mov    DWORD PTR ds:0x5660a4,ecx
  464b30:	f7 34 8d 5c 5d 56 00 	div    DWORD PTR [ecx*4+0x565d5c]
  464b37:	89 0d ac 60 56 00    	mov    DWORD PTR ds:0x5660ac,ecx
  464b3d:	89 15 0c 8d 57 00    	mov    DWORD PTR ds:0x578d0c,edx
  464b43:	c3                   	ret
  464b44:	8b 54 24 08          	mov    edx,DWORD PTR [esp+0x8]
  464b48:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
  464b4c:	89 15 0c 8d 57 00    	mov    DWORD PTR ds:0x578d0c,edx
  464b52:	a3 ac 60 56 00       	mov    ds:0x5660ac,eax
  464b57:	c3                   	ret
  464b58:	90                   	nop
  464b59:	90                   	nop
  464b5a:	90                   	nop
  464b5b:	90                   	nop
  464b5c:	90                   	nop
  464b5d:	90                   	nop
  464b5e:	90                   	nop
  464b5f:	90                   	nop
  464b60:	cc                   	int3
  464b61:	cc                   	int3
  464b62:	cc                   	int3
  464b63:	cc                   	int3
  464b64:	cc                   	int3
  464b65:	cc                   	int3
  464b66:	cc                   	int3
  464b67:	cc                   	int3
  464b68:	cc                   	int3
  464b69:	cc                   	int3
  464b6a:	cc                   	int3
  464b6b:	cc                   	int3
  464b6c:	cc                   	int3
  464b6d:	cc                   	int3
  464b6e:	cc                   	int3
  464b6f:	cc                   	int3
  464b70:	cc                   	int3
  464b71:	cc                   	int3
  464b72:	cc                   	int3
  464b73:	cc                   	int3
  464b74:	cc                   	int3
  464b75:	cc                   	int3
  464b76:	cc                   	int3
  464b77:	cc                   	int3
  464b78:	cc                   	int3
  464b79:	cc                   	int3
  464b7a:	cc                   	int3
  464b7b:	cc                   	int3
  464b7c:	cc                   	int3
  464b7d:	cc                   	int3
  464b7e:	cc                   	int3
  464b7f:	cc                   	int3
  464b80:	cc                   	int3
  464b81:	cc                   	int3
  464b82:	cc                   	int3
  464b83:	cc                   	int3
  464b84:	cc                   	int3
  464b85:	cc                   	int3
  464b86:	cc                   	int3
  464b87:	cc                   	int3
  464b88:	cc                   	int3
  464b89:	cc                   	int3
  464b8a:	cc                   	int3
  464b8b:	cc                   	int3
  464b8c:	cc                   	int3
  464b8d:	cc                   	int3
  464b8e:	cc                   	int3
  464b8f:	cc                   	int3
