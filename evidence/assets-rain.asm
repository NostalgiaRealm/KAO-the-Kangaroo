
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004796a0 <.text+0x786a0>:
  4796a0:	83 ec 30             	sub    esp,0x30
  4796a3:	53                   	push   ebx
  4796a4:	55                   	push   ebp
  4796a5:	56                   	push   esi
  4796a6:	8b 74 24 40          	mov    esi,DWORD PTR [esp+0x40]
  4796aa:	57                   	push   edi
  4796ab:	8b 7c 24 48          	mov    edi,DWORD PTR [esp+0x48]
  4796af:	33 db                	xor    ebx,ebx
  4796b1:	89 5e 48             	mov    DWORD PTR [esi+0x48],ebx
  4796b4:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  4796b7:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  4796ba:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  4796be:	e8 03 81 f8 ff       	call   0x4017c6
  4796c3:	d8 4c 24 44          	fmul   DWORD PTR [esp+0x44]
  4796c7:	d8 47 0c             	fadd   DWORD PTR [edi+0xc]
  4796ca:	89 5e 04             	mov    DWORD PTR [esi+0x4],ebx
  4796cd:	d9 1e                	fstp   DWORD PTR [esi]
  4796cf:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  4796d2:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  4796d5:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  4796d9:	e8 e8 80 f8 ff       	call   0x4017c6
  4796de:	d8 4c 24 44          	fmul   DWORD PTR [esp+0x44]
  4796e2:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  4796e5:	bd 01 00 00 00       	mov    ebp,0x1
  4796ea:	83 f8 ff             	cmp    eax,0xffffffff
  4796ed:	d8 47 14             	fadd   DWORD PTR [edi+0x14]
  4796f0:	d9 5e 08             	fstp   DWORD PTR [esi+0x8]
  4796f3:	75 18                	jne    0x47970d
  4796f5:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  4796f8:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  4796fb:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  4796ff:	e8 c2 80 f8 ff       	call   0x4017c6
  479704:	d8 4c 24 44          	fmul   DWORD PTR [esp+0x44]
  479708:	d8 47 10             	fadd   DWORD PTR [edi+0x10]
  47970b:	eb 1b                	jmp    0x479728
  47970d:	39 6f 48             	cmp    DWORD PTR [edi+0x48],ebp
  479710:	75 08                	jne    0x47971a
  479712:	8b 47 1c             	mov    eax,DWORD PTR [edi+0x1c]
  479715:	89 46 04             	mov    DWORD PTR [esi+0x4],eax
  479718:	eb 11                	jmp    0x47972b
  47971a:	e8 a7 80 f8 ff       	call   0x4017c6
  47971f:	dc 0d b0 71 4c 00    	fmul   QWORD PTR ds:0x4c71b0
  479725:	d8 47 1c             	fadd   DWORD PTR [edi+0x1c]
  479728:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]
  47972b:	8b d6                	mov    edx,esi
  47972d:	8d 4e 24             	lea    ecx,[esi+0x24]
  479730:	8b 02                	mov    eax,DWORD PTR [edx]
  479732:	89 01                	mov    DWORD PTR [ecx],eax
  479734:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
  479737:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  47973a:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  47973d:	89 51 08             	mov    DWORD PTR [ecx+0x8],edx
  479740:	e8 81 80 f8 ff       	call   0x4017c6
  479745:	dc 0d 98 78 4c 00    	fmul   QWORD PTR ds:0x4c7898
  47974b:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  47974e:	e8 73 80 f8 ff       	call   0x4017c6
  479753:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  479759:	89 5e 14             	mov    DWORD PTR [esi+0x14],ebx
  47975c:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  47975f:	dc 25 b0 74 4c 00    	fsub   QWORD PTR ds:0x4c74b0
  479765:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  479768:	e8 59 80 f8 ff       	call   0x4017c6
  47976d:	8b c6                	mov    eax,esi
  47976f:	53                   	push   ebx
  479770:	dc 0d 88 78 4c 00    	fmul   QWORD PTR ds:0x4c7888
  479776:	8b 08                	mov    ecx,DWORD PTR [eax]
  479778:	55                   	push   ebp
  479779:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
  47977d:	8b ce                	mov    ecx,esi
  47977f:	8b 50 04             	mov    edx,DWORD PTR [eax+0x4]
  479782:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  479785:	dc 25 18 78 4c 00    	fsub   QWORD PTR ds:0x4c7818
  47978b:	8b 40 08             	mov    eax,DWORD PTR [eax+0x8]
  47978e:	89 54 24 24          	mov    DWORD PTR [esp+0x24],edx
  479792:	8b 11                	mov    edx,DWORD PTR [ecx]
  479794:	89 44 24 28          	mov    DWORD PTR [esp+0x28],eax
  479798:	8d 46 30             	lea    eax,[esi+0x30]
  47979b:	dc 0d c0 76 4c 00    	fmul   QWORD PTR ds:0x4c76c0
  4797a1:	89 10                	mov    DWORD PTR [eax],edx
  4797a3:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  4797a6:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  4797a9:	89 50 04             	mov    DWORD PTR [eax+0x4],edx
  4797ac:	d9 5e 1c             	fstp   DWORD PTR [esi+0x1c]
  4797af:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  4797b2:	8d 54 24 2c          	lea    edx,[esp+0x2c]
  4797b6:	8d 44 24 20          	lea    eax,[esp+0x20]
  4797ba:	52                   	push   edx
  4797bb:	50                   	push   eax
  4797bc:	e8 3b 7c f8 ff       	call   0x4013fc
  4797c1:	83 c4 10             	add    esp,0x10
  4797c4:	85 c0                	test   eax,eax
  4797c6:	74 0c                	je     0x4797d4
  4797c8:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  4797cc:	89 5e 5c             	mov    DWORD PTR [esi+0x5c],ebx
  4797cf:	89 4e 34             	mov    DWORD PTR [esi+0x34],ecx
  4797d2:	eb 09                	jmp    0x4797dd
  4797d4:	8b 57 10             	mov    edx,DWORD PTR [edi+0x10]
  4797d7:	89 6e 5c             	mov    DWORD PTR [esi+0x5c],ebp
  4797da:	89 56 34             	mov    DWORD PTR [esi+0x34],edx
  4797dd:	8d 5f 5c             	lea    ebx,[edi+0x5c]
  4797e0:	8d 6f 50             	lea    ebp,[edi+0x50]
  4797e3:	56                   	push   esi
  4797e4:	53                   	push   ebx
  4797e5:	55                   	push   ebp
  4797e6:	e8 1a 91 f8 ff       	call   0x402905
  4797eb:	8d 46 30             	lea    eax,[esi+0x30]
  4797ee:	50                   	push   eax
  4797ef:	53                   	push   ebx
  4797f0:	55                   	push   ebp
  4797f1:	e8 0f 91 f8 ff       	call   0x402905
  4797f6:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  4797f9:	53                   	push   ebx
  4797fa:	55                   	push   ebp
  4797fb:	50                   	push   eax
  4797fc:	e8 f9 78 f8 ff       	call   0x4010fa
  479801:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  479804:	83 c4 24             	add    esp,0x24
  479807:	83 f8 ff             	cmp    eax,0xffffffff
  47980a:	0f 85 9e 00 00 00    	jne    0x4798ae
  479810:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  479813:	51                   	push   ecx
  479814:	e8 88 95 f8 ff       	call   0x402da1
  479819:	33 ed                	xor    ebp,ebp
  47981b:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47981e:	89 6e 58             	mov    DWORD PTR [esi+0x58],ebp
  479821:	c6 40 20 02          	mov    BYTE PTR [eax+0x20],0x2
  479825:	8b 7f 44             	mov    edi,DWORD PTR [edi+0x44]
  479828:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  47982c:	8b d7                	mov    edx,edi
  47982e:	83 c4 04             	add    esp,0x4
  479831:	c1 ea 10             	shr    edx,0x10
  479834:	81 e2 ff 00 00 00    	and    edx,0xff
  47983a:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  47983e:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  479842:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  479848:	e8 f3 97 03 00       	call   0x4b3040
  47984d:	8b d8                	mov    ebx,eax
  47984f:	8b c7                	mov    eax,edi
  479851:	c1 e8 08             	shr    eax,0x8
  479854:	25 ff 00 00 00       	and    eax,0xff
  479859:	89 6c 24 14          	mov    DWORD PTR [esp+0x14],ebp
  47985d:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  479861:	81 cb 00 80 ff ff    	or     ebx,0xffff8000
  479867:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  47986b:	c1 e3 08             	shl    ebx,0x8
  47986e:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  479874:	e8 c7 97 03 00       	call   0x4b3040
  479879:	8b cf                	mov    ecx,edi
  47987b:	89 6c 24 14          	mov    DWORD PTR [esp+0x14],ebp
  47987f:	81 e1 ff 00 00 00    	and    ecx,0xff
  479885:	0b d8                	or     ebx,eax
  479887:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  47988b:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  47988f:	c1 e3 08             	shl    ebx,0x8
  479892:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  479898:	e8 a3 97 03 00       	call   0x4b3040
  47989d:	8b 76 54             	mov    esi,DWORD PTR [esi+0x54]
  4798a0:	0b d8                	or     ebx,eax
  4798a2:	81 cf 00 00 00 80    	or     edi,0x80000000
  4798a8:	89 7e 18             	mov    DWORD PTR [esi+0x18],edi
  4798ab:	89 5e 1c             	mov    DWORD PTR [esi+0x1c],ebx
  4798ae:	5f                   	pop    edi
  4798af:	5e                   	pop    esi
  4798b0:	5d                   	pop    ebp
  4798b1:	5b                   	pop    ebx
  4798b2:	83 c4 30             	add    esp,0x30
  4798b5:	c3                   	ret
  4798b6:	90                   	nop
  4798b7:	90                   	nop
  4798b8:	90                   	nop
  4798b9:	90                   	nop
  4798ba:	90                   	nop
  4798bb:	90                   	nop
  4798bc:	90                   	nop
  4798bd:	90                   	nop
  4798be:	90                   	nop
  4798bf:	90                   	nop
  4798c0:	cc                   	int3
  4798c1:	cc                   	int3
  4798c2:	cc                   	int3
  4798c3:	cc                   	int3
  4798c4:	cc                   	int3
  4798c5:	cc                   	int3
  4798c6:	cc                   	int3
  4798c7:	cc                   	int3
  4798c8:	cc                   	int3
  4798c9:	cc                   	int3
  4798ca:	cc                   	int3
  4798cb:	cc                   	int3
  4798cc:	cc                   	int3
  4798cd:	cc                   	int3
  4798ce:	cc                   	int3
  4798cf:	cc                   	int3
  4798d0:	cc                   	int3
  4798d1:	cc                   	int3
  4798d2:	cc                   	int3
  4798d3:	cc                   	int3
  4798d4:	cc                   	int3
  4798d5:	cc                   	int3
  4798d6:	cc                   	int3
  4798d7:	cc                   	int3
  4798d8:	cc                   	int3
  4798d9:	cc                   	int3
  4798da:	cc                   	int3
  4798db:	cc                   	int3
  4798dc:	cc                   	int3
  4798dd:	cc                   	int3
  4798de:	cc                   	int3
  4798df:	cc                   	int3
  4798e0:	cc                   	int3
  4798e1:	cc                   	int3
  4798e2:	cc                   	int3
  4798e3:	cc                   	int3
  4798e4:	cc                   	int3
  4798e5:	cc                   	int3
  4798e6:	cc                   	int3
  4798e7:	cc                   	int3
  4798e8:	cc                   	int3
  4798e9:	cc                   	int3
  4798ea:	cc                   	int3
  4798eb:	cc                   	int3
  4798ec:	cc                   	int3
  4798ed:	cc                   	int3
  4798ee:	cc                   	int3
  4798ef:	cc                   	int3
  4798f0:	cc                   	int3
  4798f1:	cc                   	int3
  4798f2:	cc                   	int3
  4798f3:	cc                   	int3
  4798f4:	cc                   	int3
  4798f5:	cc                   	int3
  4798f6:	cc                   	int3
  4798f7:	cc                   	int3
  4798f8:	cc                   	int3
  4798f9:	cc                   	int3
  4798fa:	cc                   	int3
  4798fb:	cc                   	int3
  4798fc:	cc                   	int3
  4798fd:	cc                   	int3
  4798fe:	cc                   	int3
  4798ff:	cc                   	int3
  479900:	cc                   	int3
  479901:	cc                   	int3
  479902:	cc                   	int3
  479903:	cc                   	int3
  479904:	cc                   	int3
  479905:	cc                   	int3
  479906:	cc                   	int3
  479907:	cc                   	int3
  479908:	cc                   	int3
  479909:	cc                   	int3
  47990a:	cc                   	int3
  47990b:	cc                   	int3
  47990c:	cc                   	int3
  47990d:	cc                   	int3
  47990e:	cc                   	int3
  47990f:	cc                   	int3
  479910:	cc                   	int3
  479911:	cc                   	int3
  479912:	cc                   	int3
  479913:	cc                   	int3
  479914:	cc                   	int3
  479915:	cc                   	int3
  479916:	cc                   	int3
  479917:	cc                   	int3
  479918:	cc                   	int3
  479919:	cc                   	int3
  47991a:	cc                   	int3
  47991b:	cc                   	int3
  47991c:	cc                   	int3
  47991d:	cc                   	int3
  47991e:	cc                   	int3
  47991f:	cc                   	int3
  479920:	cc                   	int3
  479921:	cc                   	int3
  479922:	cc                   	int3
  479923:	cc                   	int3
  479924:	cc                   	int3
  479925:	cc                   	int3
  479926:	cc                   	int3
  479927:	cc                   	int3
  479928:	cc                   	int3
  479929:	cc                   	int3
  47992a:	cc                   	int3
  47992b:	cc                   	int3
  47992c:	cc                   	int3
  47992d:	cc                   	int3
  47992e:	cc                   	int3
  47992f:	cc                   	int3
  479930:	cc                   	int3
  479931:	cc                   	int3
  479932:	cc                   	int3
  479933:	cc                   	int3
  479934:	cc                   	int3
  479935:	cc                   	int3
  479936:	cc                   	int3
  479937:	cc                   	int3
  479938:	cc                   	int3
  479939:	cc                   	int3
  47993a:	cc                   	int3
  47993b:	cc                   	int3
  47993c:	cc                   	int3
  47993d:	cc                   	int3
  47993e:	cc                   	int3
  47993f:	cc                   	int3
  479940:	cc                   	int3
  479941:	cc                   	int3
  479942:	cc                   	int3
  479943:	cc                   	int3
  479944:	cc                   	int3
  479945:	cc                   	int3
  479946:	cc                   	int3
  479947:	cc                   	int3
  479948:	cc                   	int3
  479949:	cc                   	int3
  47994a:	cc                   	int3
  47994b:	cc                   	int3
  47994c:	cc                   	int3
  47994d:	cc                   	int3
  47994e:	cc                   	int3
  47994f:	cc                   	int3
  479950:	81 ec ac 00 00 00    	sub    esp,0xac
  479956:	53                   	push   ebx
  479957:	8b 9c 24 b4 00 00 00 	mov    ebx,DWORD PTR [esp+0xb4]
  47995e:	55                   	push   ebp
  47995f:	56                   	push   esi
  479960:	8b 03                	mov    eax,DWORD PTR [ebx]
  479962:	8b 4b 04             	mov    ecx,DWORD PTR [ebx+0x4]
  479965:	3b c1                	cmp    eax,ecx
  479967:	57                   	push   edi
  479968:	7d 1d                	jge    0x479987
  47996a:	8b 7b 14             	mov    edi,DWORD PTR [ebx+0x14]
  47996d:	8d 14 40             	lea    edx,[eax+eax*2]
  479970:	c1 e2 05             	shl    edx,0x5
  479973:	8d 4b 1c             	lea    ecx,[ebx+0x1c]
  479976:	03 d7                	add    edx,edi
  479978:	51                   	push   ecx
  479979:	52                   	push   edx
  47997a:	e8 b5 7e f8 ff       	call   0x401834
  47997f:	8b 03                	mov    eax,DWORD PTR [ebx]
  479981:	83 c4 08             	add    esp,0x8
  479984:	40                   	inc    eax
  479985:	89 03                	mov    DWORD PTR [ebx],eax
  479987:	8b 03                	mov    eax,DWORD PTR [ebx]
  479989:	33 ed                	xor    ebp,ebp
  47998b:	3b c5                	cmp    eax,ebp
  47998d:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  479991:	0f 86 d6 01 00 00    	jbe    0x479b6d
  479997:	89 6c 24 14          	mov    DWORD PTR [esp+0x14],ebp
  47999b:	8b 43 14             	mov    eax,DWORD PTR [ebx+0x14]
  47999e:	8b f5                	mov    esi,ebp
  4799a0:	03 f0                	add    esi,eax
  4799a2:	8d 44 24 30          	lea    eax,[esp+0x30]
  4799a6:	8d 4c 24 3c          	lea    ecx,[esp+0x3c]
  4799aa:	50                   	push   eax
  4799ab:	db 46 48             	fild   DWORD PTR [esi+0x48]
  4799ae:	8d 54 24 4c          	lea    edx,[esp+0x4c]
  4799b2:	51                   	push   ecx
  4799b3:	52                   	push   edx
  4799b4:	d9 c0                	fld    st(0)
  4799b6:	d8 4e 0c             	fmul   DWORD PTR [esi+0xc]
  4799b9:	d9 5c 24 48          	fstp   DWORD PTR [esp+0x48]
  4799bd:	d9 c0                	fld    st(0)
  4799bf:	d8 4e 10             	fmul   DWORD PTR [esi+0x10]
  4799c2:	d9 5c 24 4c          	fstp   DWORD PTR [esp+0x4c]
  4799c6:	d9 c0                	fld    st(0)
  4799c8:	d8 4e 14             	fmul   DWORD PTR [esi+0x14]
  4799cb:	d9 5c 24 50          	fstp   DWORD PTR [esp+0x50]
  4799cf:	d8 25 7c 70 4c 00    	fsub   DWORD PTR ds:0x4c707c
  4799d5:	dc 0d 08 71 4c 00    	fmul   QWORD PTR ds:0x4c7108
  4799db:	d9 c0                	fld    st(0)
  4799dd:	d8 4e 18             	fmul   DWORD PTR [esi+0x18]
  4799e0:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  4799e4:	d9 c0                	fld    st(0)
  4799e6:	d8 4e 1c             	fmul   DWORD PTR [esi+0x1c]
  4799e9:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  4799ed:	d8 4e 20             	fmul   DWORD PTR [esi+0x20]
  4799f0:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  4799f4:	e8 83 8b f8 ff       	call   0x40257c
  4799f9:	8d 44 24 54          	lea    eax,[esp+0x54]
  4799fd:	8d 4e 24             	lea    ecx,[esi+0x24]
  479a00:	50                   	push   eax
  479a01:	51                   	push   ecx
  479a02:	56                   	push   esi
  479a03:	e8 74 8b f8 ff       	call   0x40257c
  479a08:	8b 15 b4 95 5a 00    	mov    edx,DWORD PTR ds:0x5a95b4
  479a0e:	c7 44 24 44 00 00 00 	mov    DWORD PTR [esp+0x44],0x0
  479a15:	00 
  479a16:	89 54 24 40          	mov    DWORD PTR [esp+0x40],edx
  479a1a:	83 c4 18             	add    esp,0x18
  479a1d:	df 6c 24 28          	fild   QWORD PTR [esp+0x28]
  479a21:	dc 0d 40 71 4c 00    	fmul   QWORD PTR ds:0x4c7140
  479a27:	da 46 48             	fiadd  DWORD PTR [esi+0x48]
  479a2a:	e8 11 96 03 00       	call   0x4b3040
  479a2f:	89 46 48             	mov    DWORD PTR [esi+0x48],eax
  479a32:	8b 43 14             	mov    eax,DWORD PTR [ebx+0x14]
  479a35:	d9 44 28 04          	fld    DWORD PTR [eax+ebp*1+0x4]
  479a39:	d8 5c 28 34          	fcomp  DWORD PTR [eax+ebp*1+0x34]
  479a3d:	8d 0c 28             	lea    ecx,[eax+ebp*1]
  479a40:	df e0                	fnstsw ax
  479a42:	f6 c4 41             	test   ah,0x41
  479a45:	0f 84 ab 00 00 00    	je     0x479af6
  479a4b:	8b 41 5c             	mov    eax,DWORD PTR [ecx+0x5c]
  479a4e:	85 c0                	test   eax,eax
  479a50:	0f 85 8a 00 00 00    	jne    0x479ae0
  479a56:	d9 01                	fld    DWORD PTR [ecx]
  479a58:	d8 25 24 8d 57 00    	fsub   DWORD PTR ds:0x578d24
  479a5e:	d9 41 04             	fld    DWORD PTR [ecx+0x4]
  479a61:	d8 25 28 8d 57 00    	fsub   DWORD PTR ds:0x578d28
  479a67:	d9 41 08             	fld    DWORD PTR [ecx+0x8]
  479a6a:	d8 25 2c 8d 57 00    	fsub   DWORD PTR ds:0x578d2c
  479a70:	d9 c0                	fld    st(0)
  479a72:	d8 c9                	fmul   st,st(1)
  479a74:	d9 c2                	fld    st(2)
  479a76:	d8 cb                	fmul   st,st(3)
  479a78:	de c1                	faddp  st(1),st
  479a7a:	d9 c3                	fld    st(3)
  479a7c:	d8 cc                	fmul   st,st(4)
  479a7e:	de c1                	faddp  st(1),st
  479a80:	d9 fa                	fsqrt
  479a82:	dc 1d e0 71 4c 00    	fcomp  QWORD PTR ds:0x4c71e0
  479a88:	dd d8                	fstp   st(0)
  479a8a:	df e0                	fnstsw ax
  479a8c:	dd d8                	fstp   st(0)
  479a8e:	f6 c4 01             	test   ah,0x1
  479a91:	dd d8                	fstp   st(0)
  479a93:	74 4b                	je     0x479ae0
  479a95:	8b d1                	mov    edx,ecx
  479a97:	8d 74 24 54          	lea    esi,[esp+0x54]
  479a9b:	8b 02                	mov    eax,DWORD PTR [edx]
  479a9d:	89 44 24 54          	mov    DWORD PTR [esp+0x54],eax
  479aa1:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
  479aa4:	89 44 24 58          	mov    DWORD PTR [esp+0x58],eax
  479aa8:	8b 41 34             	mov    eax,DWORD PTR [ecx+0x34]
  479aab:	8b 52 08             	mov    edx,DWORD PTR [edx+0x8]
  479aae:	8d 4c 24 24          	lea    ecx,[esp+0x24]
  479ab2:	51                   	push   ecx
  479ab3:	b9 1a 00 00 00       	mov    ecx,0x1a
  479ab8:	83 ec 68             	sub    esp,0x68
  479abb:	89 94 24 c8 00 00 00 	mov    DWORD PTR [esp+0xc8],edx
  479ac2:	8b fc                	mov    edi,esp
  479ac4:	89 84 24 c4 00 00 00 	mov    DWORD PTR [esp+0xc4],eax
  479acb:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  479acd:	c7 84 24 90 00 00 00 	mov    DWORD PTR [esp+0x90],0x3f19999a
  479ad4:	9a 99 19 3f 
  479ad8:	e8 37 89 f8 ff       	call   0x402414
  479add:	83 c4 6c             	add    esp,0x6c
  479ae0:	8d 53 1c             	lea    edx,[ebx+0x1c]
  479ae3:	8b c5                	mov    eax,ebp
  479ae5:	52                   	push   edx
  479ae6:	8b 53 14             	mov    edx,DWORD PTR [ebx+0x14]
  479ae9:	03 c2                	add    eax,edx
  479aeb:	50                   	push   eax
  479aec:	e8 43 7d f8 ff       	call   0x401834
  479af1:	83 c4 08             	add    esp,0x8
  479af4:	eb 5d                	jmp    0x479b53
  479af6:	8b f9                	mov    edi,ecx
  479af8:	8b f1                	mov    esi,ecx
  479afa:	8b 49 54             	mov    ecx,DWORD PTR [ecx+0x54]
  479afd:	8b 2f                	mov    ebp,DWORD PTR [edi]
  479aff:	8b 06                	mov    eax,DWORD PTR [esi]
  479b01:	89 6c 24 18          	mov    DWORD PTR [esp+0x18],ebp
  479b05:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  479b09:	dc 25 70 70 4c 00    	fsub   QWORD PTR ds:0x4c7070
  479b0f:	8b 6f 04             	mov    ebp,DWORD PTR [edi+0x4]
  479b12:	8b 56 04             	mov    edx,DWORD PTR [esi+0x4]
  479b15:	89 6c 24 1c          	mov    DWORD PTR [esp+0x1c],ebp
  479b19:	8b e9                	mov    ebp,ecx
  479b1b:	8b 76 08             	mov    esi,DWORD PTR [esi+0x8]
  479b1e:	8b 7f 08             	mov    edi,DWORD PTR [edi+0x8]
  479b21:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  479b25:	d9 44 24 1c          	fld    DWORD PTR [esp+0x1c]
  479b29:	dc 05 a8 78 4c 00    	fadd   QWORD PTR ds:0x4c78a8
  479b2f:	89 45 00             	mov    DWORD PTR [ebp+0x0],eax
  479b32:	83 c1 0c             	add    ecx,0xc
  479b35:	89 55 04             	mov    DWORD PTR [ebp+0x4],edx
  479b38:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]
  479b3c:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  479b40:	8b 44 24 1c          	mov    eax,DWORD PTR [esp+0x1c]
  479b44:	89 11                	mov    DWORD PTR [ecx],edx
  479b46:	89 75 08             	mov    DWORD PTR [ebp+0x8],esi
  479b49:	8b 6c 24 14          	mov    ebp,DWORD PTR [esp+0x14]
  479b4d:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  479b50:	89 79 08             	mov    DWORD PTR [ecx+0x8],edi
  479b53:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
  479b57:	8b 0b                	mov    ecx,DWORD PTR [ebx]
  479b59:	40                   	inc    eax
  479b5a:	83 c5 60             	add    ebp,0x60
  479b5d:	3b c1                	cmp    eax,ecx
  479b5f:	89 44 24 10          	mov    DWORD PTR [esp+0x10],eax
  479b63:	89 6c 24 14          	mov    DWORD PTR [esp+0x14],ebp
  479b67:	0f 82 2e fe ff ff    	jb     0x47999b
  479b6d:	5f                   	pop    edi
  479b6e:	5e                   	pop    esi
  479b6f:	5d                   	pop    ebp
  479b70:	5b                   	pop    ebx
  479b71:	81 c4 ac 00 00 00    	add    esp,0xac
  479b77:	c3                   	ret
  479b78:	90                   	nop
  479b79:	90                   	nop
  479b7a:	90                   	nop
  479b7b:	90                   	nop
  479b7c:	90                   	nop
  479b7d:	90                   	nop
  479b7e:	90                   	nop
  479b7f:	90                   	nop
  479b80:	cc                   	int3
  479b81:	cc                   	int3
  479b82:	cc                   	int3
  479b83:	cc                   	int3
  479b84:	cc                   	int3
  479b85:	cc                   	int3
  479b86:	cc                   	int3
  479b87:	cc                   	int3
  479b88:	cc                   	int3
  479b89:	cc                   	int3
  479b8a:	cc                   	int3
  479b8b:	cc                   	int3
  479b8c:	cc                   	int3
  479b8d:	cc                   	int3
  479b8e:	cc                   	int3
  479b8f:	cc                   	int3
  479b90:	cc                   	int3
  479b91:	cc                   	int3
  479b92:	cc                   	int3
  479b93:	cc                   	int3
  479b94:	cc                   	int3
  479b95:	cc                   	int3
  479b96:	cc                   	int3
  479b97:	cc                   	int3
  479b98:	cc                   	int3
  479b99:	cc                   	int3
  479b9a:	cc                   	int3
  479b9b:	cc                   	int3
  479b9c:	cc                   	int3
  479b9d:	cc                   	int3
  479b9e:	cc                   	int3
  479b9f:	cc                   	int3
  479ba0:	cc                   	int3
  479ba1:	cc                   	int3
  479ba2:	cc                   	int3
  479ba3:	cc                   	int3
  479ba4:	cc                   	int3
  479ba5:	cc                   	int3
  479ba6:	cc                   	int3
  479ba7:	cc                   	int3
  479ba8:	cc                   	int3
  479ba9:	cc                   	int3
  479baa:	cc                   	int3
  479bab:	cc                   	int3
  479bac:	cc                   	int3
  479bad:	cc                   	int3
  479bae:	cc                   	int3
  479baf:	cc                   	int3
  479bb0:	cc                   	int3
  479bb1:	cc                   	int3
  479bb2:	cc                   	int3
  479bb3:	cc                   	int3
  479bb4:	cc                   	int3
  479bb5:	cc                   	int3
  479bb6:	cc                   	int3
  479bb7:	cc                   	int3
  479bb8:	cc                   	int3
  479bb9:	cc                   	int3
  479bba:	cc                   	int3
  479bbb:	cc                   	int3
  479bbc:	cc                   	int3
  479bbd:	cc                   	int3
  479bbe:	cc                   	int3
  479bbf:	cc                   	int3
  479bc0:	cc                   	int3
  479bc1:	cc                   	int3
  479bc2:	cc                   	int3
  479bc3:	cc                   	int3
  479bc4:	cc                   	int3
  479bc5:	cc                   	int3
  479bc6:	cc                   	int3
  479bc7:	cc                   	int3
  479bc8:	cc                   	int3
  479bc9:	cc                   	int3
  479bca:	cc                   	int3
  479bcb:	cc                   	int3
  479bcc:	cc                   	int3
  479bcd:	cc                   	int3
  479bce:	cc                   	int3
  479bcf:	cc                   	int3
  479bd0:	cc                   	int3
  479bd1:	cc                   	int3
  479bd2:	cc                   	int3
  479bd3:	cc                   	int3
  479bd4:	cc                   	int3
  479bd5:	cc                   	int3
  479bd6:	cc                   	int3
  479bd7:	cc                   	int3
  479bd8:	cc                   	int3
  479bd9:	cc                   	int3
  479bda:	cc                   	int3
  479bdb:	cc                   	int3
  479bdc:	cc                   	int3
  479bdd:	cc                   	int3
  479bde:	cc                   	int3
  479bdf:	cc                   	int3
  479be0:	cc                   	int3
  479be1:	cc                   	int3
  479be2:	cc                   	int3
  479be3:	cc                   	int3
  479be4:	cc                   	int3
  479be5:	cc                   	int3
  479be6:	cc                   	int3
  479be7:	cc                   	int3
  479be8:	cc                   	int3
  479be9:	cc                   	int3
  479bea:	cc                   	int3
  479beb:	cc                   	int3
  479bec:	cc                   	int3
  479bed:	cc                   	int3
  479bee:	cc                   	int3
  479bef:	cc                   	int3
  479bf0:	cc                   	int3
  479bf1:	cc                   	int3
  479bf2:	cc                   	int3
  479bf3:	cc                   	int3
  479bf4:	cc                   	int3
  479bf5:	cc                   	int3
  479bf6:	cc                   	int3
  479bf7:	cc                   	int3
  479bf8:	cc                   	int3
  479bf9:	cc                   	int3
  479bfa:	cc                   	int3
  479bfb:	cc                   	int3
  479bfc:	cc                   	int3
  479bfd:	cc                   	int3
  479bfe:	cc                   	int3
  479bff:	cc                   	int3
  479c00:	cc                   	int3
  479c01:	cc                   	int3
  479c02:	cc                   	int3
  479c03:	cc                   	int3
  479c04:	cc                   	int3
  479c05:	cc                   	int3
  479c06:	cc                   	int3
  479c07:	cc                   	int3
  479c08:	cc                   	int3
  479c09:	cc                   	int3
  479c0a:	cc                   	int3
  479c0b:	cc                   	int3
  479c0c:	cc                   	int3
  479c0d:	cc                   	int3
  479c0e:	cc                   	int3
  479c0f:	cc                   	int3
  479c10:	83 ec 0c             	sub    esp,0xc
  479c13:	33 c0                	xor    eax,eax
  479c15:	b9 c0 d5 58 00       	mov    ecx,0x58d5c0
  479c1a:	53                   	push   ebx
  479c1b:	55                   	push   ebp
  479c1c:	56                   	push   esi
  479c1d:	57                   	push   edi
  479c1e:	83 39 00             	cmp    DWORD PTR [ecx],0x0
  479c21:	0f 84 ce 00 00 00    	je     0x479cf5
  479c27:	81 c1 e0 00 00 00    	add    ecx,0xe0
  479c2d:	40                   	inc    eax
  479c2e:	81 f9 c0 95 5a 00    	cmp    ecx,0x5a95c0
  479c34:	7c e8                	jl     0x479c1e
  479c36:	68 24 df 4d 00       	push   0x4ddf24
  479c3b:	e8 a4 85 f8 ff       	call   0x4021e4
  479c40:	83 c4 04             	add    esp,0x4
  479c43:	83 cd ff             	or     ebp,0xffffffff
  479c46:	8b 44 24 30          	mov    eax,DWORD PTR [esp+0x30]
  479c4a:	8b 54 24 2c          	mov    edx,DWORD PTR [esp+0x2c]
  479c4e:	89 44 24 74          	mov    DWORD PTR [esp+0x74],eax
  479c52:	8b 44 24 3c          	mov    eax,DWORD PTR [esp+0x3c]
  479c56:	8b 4c 24 34          	mov    ecx,DWORD PTR [esp+0x34]
  479c5a:	89 84 24 80 00 00 00 	mov    DWORD PTR [esp+0x80],eax
  479c61:	8b 44 24 54          	mov    eax,DWORD PTR [esp+0x54]
  479c65:	6a 00                	push   0x0
  479c67:	6a 00                	push   0x0
  479c69:	50                   	push   eax
  479c6a:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  479c71:	6a 00                	push   0x0
  479c73:	68 34 18 40 00       	push   0x401834
  479c78:	2b dd                	sub    ebx,ebp
  479c7a:	68 02 13 40 00       	push   0x401302
  479c7f:	89 94 24 88 00 00 00 	mov    DWORD PTR [esp+0x88],edx
  479c86:	8b 54 24 50          	mov    edx,DWORD PTR [esp+0x50]
  479c8a:	89 8c 24 90 00 00 00 	mov    DWORD PTR [esp+0x90],ecx
  479c91:	8b 4c 24 58          	mov    ecx,DWORD PTR [esp+0x58]
  479c95:	83 ec 68             	sub    esp,0x68
  479c98:	c1 e3 05             	shl    ebx,0x5
  479c9b:	89 94 24 fc 00 00 00 	mov    DWORD PTR [esp+0xfc],edx
  479ca2:	89 8c 24 04 01 00 00 	mov    DWORD PTR [esp+0x104],ecx
  479ca9:	8b fc                	mov    edi,esp
  479cab:	b9 1a 00 00 00       	mov    ecx,0x1a
  479cb0:	8d b4 24 a0 00 00 00 	lea    esi,[esp+0xa0]
  479cb7:	50                   	push   eax
  479cb8:	8d 93 a8 d5 58 00    	lea    edx,[ebx+0x58d5a8]
  479cbe:	50                   	push   eax
  479cbf:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  479cc1:	52                   	push   edx
  479cc2:	e8 0d 77 f8 ff       	call   0x4013d4
  479cc7:	8b 84 24 f4 00 00 00 	mov    eax,DWORD PTR [esp+0xf4]
  479cce:	be 01 00 00 00       	mov    esi,0x1
  479cd3:	81 c4 8c 00 00 00    	add    esp,0x8c
  479cd9:	3b c6                	cmp    eax,esi
  479cdb:	75 58                	jne    0x479d35
  479cdd:	d9 05 b4 78 4c 00    	fld    DWORD PTR ds:0x4c78b4
  479ce3:	c7 44 24 14 00 00 fa 	mov    DWORD PTR [esp+0x14],0x46fa0000
  479cea:	46 
  479ceb:	c7 44 24 18 00 00 fa 	mov    DWORD PTR [esp+0x18],0x46fa0000
  479cf2:	46 
  479cf3:	eb 56                	jmp    0x479d4b
  479cf5:	8d 0c c5 00 00 00 00 	lea    ecx,[eax*8+0x0]
  479cfc:	2b c8                	sub    ecx,eax
  479cfe:	c1 e1 05             	shl    ecx,0x5
  479d01:	c7 81 c0 d5 58 00 01 	mov    DWORD PTR [ecx+0x58d5c0],0x1
  479d08:	00 00 00 
  479d0b:	89 81 34 d6 58 00    	mov    DWORD PTR [ecx+0x58d634],eax
  479d11:	3b 05 7c b2 5a 00    	cmp    eax,DWORD PTR ds:0x5ab27c
  479d17:	7e 05                	jle    0x479d1e
  479d19:	a3 7c b2 5a 00       	mov    ds:0x5ab27c,eax
  479d1e:	66 0f be 0d b0 95 5a 	movsx  cx,BYTE PTR ds:0x5a95b0
  479d25:	00 
  479d26:	66 89 0c 45 d0 cc 58 	mov    WORD PTR [eax*2+0x58ccd0],cx
  479d2d:	00 
  479d2e:	8b e8                	mov    ebp,eax
  479d30:	e9 11 ff ff ff       	jmp    0x479c46
  479d35:	d9 05 f0 74 4c 00    	fld    DWORD PTR ds:0x4c74f0
  479d3b:	c7 44 24 14 00 00 80 	mov    DWORD PTR [esp+0x14],0x43800000
  479d42:	43 
  479d43:	c7 44 24 18 00 00 80 	mov    DWORD PTR [esp+0x18],0x43800000
  479d4a:	43 
  479d4b:	d9 c0                	fld    st(0)
  479d4d:	d8 44 24 38          	fadd   DWORD PTR [esp+0x38]
  479d51:	8b 15 d0 d0 58 00    	mov    edx,DWORD PTR ds:0x58d0d0
  479d57:	6a 00                	push   0x0
  479d59:	8d 44 24 3c          	lea    eax,[esp+0x3c]
  479d5d:	6a 00                	push   0x0
  479d5f:	8d 4c 24 34          	lea    ecx,[esp+0x34]
  479d63:	50                   	push   eax
  479d64:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  479d68:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  479d6c:	d8 44 24 20          	fadd   DWORD PTR [esp+0x20]
  479d70:	51                   	push   ecx
  479d71:	52                   	push   edx
  479d72:	d9 5c 24 50          	fstp   DWORD PTR [esp+0x50]
  479d76:	d9 44 24 54          	fld    DWORD PTR [esp+0x54]
  479d7a:	d8 44 24 2c          	fadd   DWORD PTR [esp+0x2c]
  479d7e:	d9 5c 24 54          	fstp   DWORD PTR [esp+0x54]
  479d82:	d9 44 24 40          	fld    DWORD PTR [esp+0x40]
  479d86:	d8 e1                	fsub   st,st(1)
  479d88:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  479d8c:	dd d8                	fstp   st(0)
  479d8e:	d9 44 24 44          	fld    DWORD PTR [esp+0x44]
  479d92:	d8 64 24 28          	fsub   DWORD PTR [esp+0x28]
  479d96:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  479d9a:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  479d9e:	d8 64 24 2c          	fsub   DWORD PTR [esp+0x2c]
  479da2:	d9 5c 24 48          	fstp   DWORD PTR [esp+0x48]
  479da6:	e8 fc 93 f8 ff       	call   0x4031a7
  479dab:	83 c4 14             	add    esp,0x14
  479dae:	89 83 44 d6 58 00    	mov    DWORD PTR [ebx+0x58d644],eax
  479db4:	89 b3 6c d6 58 00    	mov    DWORD PTR [ebx+0x58d66c],esi
  479dba:	89 b3 74 d6 58 00    	mov    DWORD PTR [ebx+0x58d674],esi
  479dc0:	5f                   	pop    edi
  479dc1:	8b c5                	mov    eax,ebp
  479dc3:	5e                   	pop    esi
  479dc4:	5d                   	pop    ebp
  479dc5:	5b                   	pop    ebx
  479dc6:	83 c4 0c             	add    esp,0xc
  479dc9:	c3                   	ret
  479dca:	90                   	nop
  479dcb:	90                   	nop
  479dcc:	90                   	nop
  479dcd:	90                   	nop
  479dce:	90                   	nop
  479dcf:	90                   	nop
  479dd0:	cc                   	int3
  479dd1:	cc                   	int3
  479dd2:	cc                   	int3
  479dd3:	cc                   	int3
  479dd4:	cc                   	int3
  479dd5:	cc                   	int3
  479dd6:	cc                   	int3
  479dd7:	cc                   	int3
  479dd8:	cc                   	int3
  479dd9:	cc                   	int3
  479dda:	cc                   	int3
  479ddb:	cc                   	int3
  479ddc:	cc                   	int3
  479ddd:	cc                   	int3
  479dde:	cc                   	int3
  479ddf:	cc                   	int3
  479de0:	cc                   	int3
  479de1:	cc                   	int3
  479de2:	cc                   	int3
  479de3:	cc                   	int3
  479de4:	cc                   	int3
  479de5:	cc                   	int3
  479de6:	cc                   	int3
  479de7:	cc                   	int3
  479de8:	cc                   	int3
  479de9:	cc                   	int3
  479dea:	cc                   	int3
  479deb:	cc                   	int3
  479dec:	cc                   	int3
  479ded:	cc                   	int3
  479dee:	cc                   	int3
  479def:	cc                   	int3
