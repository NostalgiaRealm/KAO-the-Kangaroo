
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

10005760 <.text+0x4760>:
10005760:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
10005764:	83 ec 08             	sub    esp,0x8
10005767:	8b 0c 85 44 e1 0d 10 	mov    ecx,DWORD PTR [eax*4+0x100de144]
1000576e:	56                   	push   esi
1000576f:	8b 74 24 14          	mov    esi,DWORD PTR [esp+0x14]
10005773:	3b ce                	cmp    ecx,esi
10005775:	0f 84 c1 03 00 00    	je     0x10005b3c
1000577b:	83 f8 10             	cmp    eax,0x10
1000577e:	89 34 85 44 e1 0d 10 	mov    DWORD PTR [eax*4+0x100de144],esi
10005785:	0f 87 ab 03 00 00    	ja     0x10005b36
1000578b:	ff 24 85 44 5b 00 10 	jmp    DWORD PTR [eax*4+0x10005b44]
10005792:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005797:	f7 de                	neg    esi
10005799:	8b 08                	mov    ecx,DWORD PTR [eax]
1000579b:	1b f6                	sbb    esi,esi
1000579d:	83 c6 02             	add    esi,0x2
100057a0:	56                   	push   esi
100057a1:	6a 10                	push   0x10
100057a3:	6a 00                	push   0x0
100057a5:	50                   	push   eax
100057a6:	ff 91 a0 00 00 00    	call   DWORD PTR [ecx+0xa0]
100057ac:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100057b1:	56                   	push   esi
100057b2:	6a 11                	push   0x11
100057b4:	6a 00                	push   0x0
100057b6:	8b 10                	mov    edx,DWORD PTR [eax]
100057b8:	50                   	push   eax
100057b9:	ff 92 a0 00 00 00    	call   DWORD PTR [edx+0xa0]
100057bf:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100057c4:	5e                   	pop    esi
100057c5:	40                   	inc    eax
100057c6:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
100057cb:	83 c4 08             	add    esp,0x8
100057ce:	c3                   	ret
100057cf:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100057d4:	56                   	push   esi
100057d5:	6a 0e                	push   0xe
100057d7:	50                   	push   eax
100057d8:	8b 08                	mov    ecx,DWORD PTR [eax]
100057da:	ff 51 58             	call   DWORD PTR [ecx+0x58]
100057dd:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100057e2:	5e                   	pop    esi
100057e3:	40                   	inc    eax
100057e4:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
100057e9:	83 c4 08             	add    esp,0x8
100057ec:	c3                   	ret
100057ed:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100057f2:	56                   	push   esi
100057f3:	6a 17                	push   0x17
100057f5:	50                   	push   eax
100057f6:	8b 10                	mov    edx,DWORD PTR [eax]
100057f8:	ff 52 58             	call   DWORD PTR [edx+0x58]
100057fb:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
10005800:	5e                   	pop    esi
10005801:	40                   	inc    eax
10005802:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005807:	83 c4 08             	add    esp,0x8
1000580a:	c3                   	ret
1000580b:	8b 0d 78 e1 0d 10    	mov    ecx,DWORD PTR ds:0x100de178
10005811:	a1 8c e1 0d 10       	mov    eax,ds:0x100de18c
10005816:	41                   	inc    ecx
10005817:	85 c0                	test   eax,eax
10005819:	89 0d 78 e1 0d 10    	mov    DWORD PTR ds:0x100de178,ecx
1000581f:	75 4c                	jne    0x1000586d
10005821:	85 f6                	test   esi,esi
10005823:	74 48                	je     0x1000586d
10005825:	8d 04 76             	lea    eax,[esi+esi*2]
10005828:	c1 e0 04             	shl    eax,0x4
1000582b:	2b c6                	sub    eax,esi
1000582d:	8d 34 40             	lea    esi,[eax+eax*2]
10005830:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005835:	c1 e6 02             	shl    esi,0x2
10005838:	8b 08                	mov    ecx,DWORD PTR [eax]
1000583a:	8b 96 34 1d 03 10    	mov    edx,DWORD PTR [esi+0x10031d34]
10005840:	52                   	push   edx
10005841:	6a 00                	push   0x0
10005843:	50                   	push   eax
10005844:	ff 91 98 00 00 00    	call   DWORD PTR [ecx+0x98]
1000584a:	83 be 40 1d 03 10 01 	cmp    DWORD PTR [esi+0x10031d40],0x1
10005851:	75 2c                	jne    0x1000587f
10005853:	6a 01                	push   0x1
10005855:	e8 18 b9 ff ff       	call   0x10001172
1000585a:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
1000585f:	83 c4 04             	add    esp,0x4
10005862:	40                   	inc    eax
10005863:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005868:	5e                   	pop    esi
10005869:	83 c4 08             	add    esp,0x8
1000586c:	c3                   	ret
1000586d:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005872:	6a 00                	push   0x0
10005874:	6a 00                	push   0x0
10005876:	50                   	push   eax
10005877:	8b 08                	mov    ecx,DWORD PTR [eax]
10005879:	ff 91 98 00 00 00    	call   DWORD PTR [ecx+0x98]
1000587f:	6a 00                	push   0x0
10005881:	e8 ec b8 ff ff       	call   0x10001172
10005886:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
1000588b:	83 c4 04             	add    esp,0x4
1000588e:	40                   	inc    eax
1000588f:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005894:	5e                   	pop    esi
10005895:	83 c4 08             	add    esp,0x8
10005898:	c3                   	ret
10005899:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000589e:	56                   	push   esi
1000589f:	6a 16                	push   0x16
100058a1:	50                   	push   eax
100058a2:	8b 10                	mov    edx,DWORD PTR [eax]
100058a4:	ff 52 58             	call   DWORD PTR [edx+0x58]
100058a7:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100058ac:	5e                   	pop    esi
100058ad:	40                   	inc    eax
100058ae:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
100058b3:	83 c4 08             	add    esp,0x8
100058b6:	c3                   	ret
100058b7:	a1 2c 5d 02 10       	mov    eax,ds:0x10025d2c
100058bc:	85 c0                	test   eax,eax
100058be:	75 28                	jne    0x100058e8
100058c0:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100058c5:	56                   	push   esi
100058c6:	6a 2f                	push   0x2f
100058c8:	50                   	push   eax
100058c9:	8b 08                	mov    ecx,DWORD PTR [eax]
100058cb:	ff 51 58             	call   DWORD PTR [ecx+0x58]
100058ce:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100058d3:	c7 05 40 e1 0d 10 00 	mov    DWORD PTR ds:0x100de140,0x0
100058da:	00 00 00 
100058dd:	40                   	inc    eax
100058de:	5e                   	pop    esi
100058df:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
100058e4:	83 c4 08             	add    esp,0x8
100058e7:	c3                   	ret
100058e8:	89 74 24 04          	mov    DWORD PTR [esp+0x4],esi
100058ec:	c7 44 24 08 00 00 00 	mov    DWORD PTR [esp+0x8],0x0
100058f3:	00 
100058f4:	df 6c 24 04          	fild   QWORD PTR [esp+0x4]
100058f8:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100058fd:	5e                   	pop    esi
100058fe:	40                   	inc    eax
100058ff:	dc 0d 80 80 01 10    	fmul   QWORD PTR ds:0x10018080
10005905:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
1000590a:	dc 0d 60 80 01 10    	fmul   QWORD PTR ds:0x10018060
10005910:	d9 1d 40 e1 0d 10    	fstp   DWORD PTR ds:0x100de140
10005916:	83 c4 08             	add    esp,0x8
10005919:	c3                   	ret
1000591a:	83 fe 03             	cmp    esi,0x3
1000591d:	0f 87 13 02 00 00    	ja     0x10005b36
10005923:	ff 24 b5 88 5b 00 10 	jmp    DWORD PTR [esi*4+0x10005b88]
1000592a:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000592f:	6a 00                	push   0x0
10005931:	6a 1b                	push   0x1b
10005933:	50                   	push   eax
10005934:	8b 10                	mov    edx,DWORD PTR [eax]
10005936:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005939:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000593e:	6a 02                	push   0x2
10005940:	6a 13                	push   0x13
10005942:	50                   	push   eax
10005943:	8b 08                	mov    ecx,DWORD PTR [eax]
10005945:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005948:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000594d:	6a 01                	push   0x1
1000594f:	6a 14                	push   0x14
10005951:	50                   	push   eax
10005952:	8b 10                	mov    edx,DWORD PTR [eax]
10005954:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005957:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
1000595c:	85 c0                	test   eax,eax
1000595e:	74 0f                	je     0x1000596f
10005960:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005965:	6a 01                	push   0x1
10005967:	6a 1c                	push   0x1c
10005969:	50                   	push   eax
1000596a:	8b 08                	mov    ecx,DWORD PTR [eax]
1000596c:	ff 51 58             	call   DWORD PTR [ecx+0x58]
1000596f:	6a 00                	push   0x0
10005971:	6a 08                	push   0x8
10005973:	e8 c9 b6 ff ff       	call   0x10001041
10005978:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
1000597d:	83 c4 08             	add    esp,0x8
10005980:	40                   	inc    eax
10005981:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005986:	5e                   	pop    esi
10005987:	83 c4 08             	add    esp,0x8
1000598a:	c3                   	ret
1000598b:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005990:	6a 01                	push   0x1
10005992:	6a 1b                	push   0x1b
10005994:	50                   	push   eax
10005995:	8b 10                	mov    edx,DWORD PTR [eax]
10005997:	ff 52 58             	call   DWORD PTR [edx+0x58]
1000599a:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
1000599f:	6a 05                	push   0x5
100059a1:	6a 13                	push   0x13
100059a3:	50                   	push   eax
100059a4:	8b 08                	mov    ecx,DWORD PTR [eax]
100059a6:	ff 51 58             	call   DWORD PTR [ecx+0x58]
100059a9:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100059ae:	6a 06                	push   0x6
100059b0:	6a 14                	push   0x14
100059b2:	50                   	push   eax
100059b3:	8b 10                	mov    edx,DWORD PTR [eax]
100059b5:	ff 52 58             	call   DWORD PTR [edx+0x58]
100059b8:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
100059bd:	85 c0                	test   eax,eax
100059bf:	74 0f                	je     0x100059d0
100059c1:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100059c6:	6a 01                	push   0x1
100059c8:	6a 1c                	push   0x1c
100059ca:	50                   	push   eax
100059cb:	8b 08                	mov    ecx,DWORD PTR [eax]
100059cd:	ff 51 58             	call   DWORD PTR [ecx+0x58]
100059d0:	6a 01                	push   0x1
100059d2:	6a 08                	push   0x8
100059d4:	e8 68 b6 ff ff       	call   0x10001041
100059d9:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
100059de:	83 c4 08             	add    esp,0x8
100059e1:	40                   	inc    eax
100059e2:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
100059e7:	5e                   	pop    esi
100059e8:	83 c4 08             	add    esp,0x8
100059eb:	c3                   	ret
100059ec:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
100059f1:	6a 01                	push   0x1
100059f3:	6a 1b                	push   0x1b
100059f5:	50                   	push   eax
100059f6:	8b 10                	mov    edx,DWORD PTR [eax]
100059f8:	ff 52 58             	call   DWORD PTR [edx+0x58]
100059fb:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a00:	6a 01                	push   0x1
10005a02:	6a 13                	push   0x13
10005a04:	50                   	push   eax
10005a05:	8b 08                	mov    ecx,DWORD PTR [eax]
10005a07:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005a0a:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a0f:	6a 03                	push   0x3
10005a11:	6a 14                	push   0x14
10005a13:	50                   	push   eax
10005a14:	8b 10                	mov    edx,DWORD PTR [eax]
10005a16:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005a19:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
10005a1e:	85 c0                	test   eax,eax
10005a20:	74 0f                	je     0x10005a31
10005a22:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a27:	6a 00                	push   0x0
10005a29:	6a 1c                	push   0x1c
10005a2b:	50                   	push   eax
10005a2c:	8b 08                	mov    ecx,DWORD PTR [eax]
10005a2e:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005a31:	6a 02                	push   0x2
10005a33:	6a 08                	push   0x8
10005a35:	e8 07 b6 ff ff       	call   0x10001041
10005a3a:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
10005a3f:	83 c4 08             	add    esp,0x8
10005a42:	40                   	inc    eax
10005a43:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005a48:	5e                   	pop    esi
10005a49:	83 c4 08             	add    esp,0x8
10005a4c:	c3                   	ret
10005a4d:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a52:	6a 01                	push   0x1
10005a54:	6a 1b                	push   0x1b
10005a56:	50                   	push   eax
10005a57:	8b 10                	mov    edx,DWORD PTR [eax]
10005a59:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005a5c:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a61:	6a 02                	push   0x2
10005a63:	6a 13                	push   0x13
10005a65:	50                   	push   eax
10005a66:	8b 08                	mov    ecx,DWORD PTR [eax]
10005a68:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005a6b:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a70:	6a 02                	push   0x2
10005a72:	6a 14                	push   0x14
10005a74:	50                   	push   eax
10005a75:	8b 10                	mov    edx,DWORD PTR [eax]
10005a77:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005a7a:	a1 60 e1 0d 10       	mov    eax,ds:0x100de160
10005a7f:	85 c0                	test   eax,eax
10005a81:	74 ae                	je     0x10005a31
10005a83:	eb 9d                	jmp    0x10005a22
10005a85:	85 f6                	test   esi,esi
10005a87:	74 0f                	je     0x10005a98
10005a89:	a1 58 e1 0d 10       	mov    eax,ds:0x100de158
10005a8e:	33 d2                	xor    edx,edx
10005a90:	83 f8 01             	cmp    eax,0x1
10005a93:	0f 95 c2             	setne  dl
10005a96:	8b f2                	mov    esi,edx
10005a98:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005a9d:	56                   	push   esi
10005a9e:	6a 1c                	push   0x1c
10005aa0:	50                   	push   eax
10005aa1:	8b 08                	mov    ecx,DWORD PTR [eax]
10005aa3:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005aa6:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
10005aab:	5e                   	pop    esi
10005aac:	40                   	inc    eax
10005aad:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005ab2:	83 c4 08             	add    esp,0x8
10005ab5:	c3                   	ret
10005ab6:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005abb:	8b ce                	mov    ecx,esi
10005abd:	d1 e9                	shr    ecx,1
10005abf:	8b 10                	mov    edx,DWORD PTR [eax]
10005ac1:	51                   	push   ecx
10005ac2:	6a 08                	push   0x8
10005ac4:	50                   	push   eax
10005ac5:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005ac8:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
10005acd:	83 e6 01             	and    esi,0x1
10005ad0:	40                   	inc    eax
10005ad1:	89 35 8c e1 0d 10    	mov    DWORD PTR ds:0x100de18c,esi
10005ad7:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005adc:	5e                   	pop    esi
10005add:	83 c4 08             	add    esp,0x8
10005ae0:	c3                   	ret
10005ae1:	a1 10 5e 02 10       	mov    eax,ds:0x10025e10
10005ae6:	85 c0                	test   eax,eax
10005ae8:	74 4c                	je     0x10005b36
10005aea:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005aef:	56                   	push   esi
10005af0:	6a 34                	push   0x34
10005af2:	50                   	push   eax
10005af3:	8b 10                	mov    edx,DWORD PTR [eax]
10005af5:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005af8:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005afd:	f7 de                	neg    esi
10005aff:	8b 08                	mov    ecx,DWORD PTR [eax]
10005b01:	1b f6                	sbb    esi,esi
10005b03:	83 e6 fd             	and    esi,0xfffffffd
10005b06:	83 c6 08             	add    esi,0x8
10005b09:	56                   	push   esi
10005b0a:	6a 38                	push   0x38
10005b0c:	50                   	push   eax
10005b0d:	ff 51 58             	call   DWORD PTR [ecx+0x58]
10005b10:	a1 7c e1 0d 10       	mov    eax,ds:0x100de17c
10005b15:	5e                   	pop    esi
10005b16:	40                   	inc    eax
10005b17:	a3 7c e1 0d 10       	mov    ds:0x100de17c,eax
10005b1c:	83 c4 08             	add    esp,0x8
10005b1f:	c3                   	ret
10005b20:	a1 48 ed 0b 10       	mov    eax,ds:0x100bed48
10005b25:	f7 de                	neg    esi
10005b27:	8b 10                	mov    edx,DWORD PTR [eax]
10005b29:	1b f6                	sbb    esi,esi
10005b2b:	83 e6 02             	and    esi,0x2
10005b2e:	46                   	inc    esi
10005b2f:	56                   	push   esi
10005b30:	6a 03                	push   0x3
10005b32:	50                   	push   eax
10005b33:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005b36:	ff 05 7c e1 0d 10    	inc    DWORD PTR ds:0x100de17c
10005b3c:	5e                   	pop    esi
10005b3d:	83 c4 08             	add    esp,0x8
10005b40:	c3                   	ret
10005b41:	8d 49 00             	lea    ecx,[ecx+0x0]
10005b44:	92                   	xchg   edx,eax
10005b45:	57                   	push   edi
10005b46:	00 10                	add    BYTE PTR [eax],dl
10005b48:	cf                   	iret
10005b49:	57                   	push   edi
10005b4a:	00 10                	add    BYTE PTR [eax],dl
10005b4c:	ed                   	in     eax,dx
10005b4d:	57                   	push   edi
10005b4e:	00 10                	add    BYTE PTR [eax],dl
10005b50:	0b 58 00             	or     ebx,DWORD PTR [eax+0x0]
10005b53:	10 99 58 00 10 1a    	adc    BYTE PTR [ecx+0x1a100058],bl
10005b59:	59                   	pop    ecx
10005b5a:	00 10                	add    BYTE PTR [eax],dl
10005b5c:	36 5b                	ss pop ebx
10005b5e:	00 10                	add    BYTE PTR [eax],dl
10005b60:	85 5a 00             	test   DWORD PTR [edx+0x0],ebx
10005b63:	10 b7 58 00 10 36    	adc    BYTE PTR [edi+0x36100058],dh
10005b69:	5b                   	pop    ebx
10005b6a:	00 10                	add    BYTE PTR [eax],dl
10005b6c:	b6 5a                	mov    dh,0x5a
10005b6e:	00 10                	add    BYTE PTR [eax],dl
10005b70:	36 5b                	ss pop ebx
10005b72:	00 10                	add    BYTE PTR [eax],dl
10005b74:	36 5b                	ss pop ebx
10005b76:	00 10                	add    BYTE PTR [eax],dl
10005b78:	36 5b                	ss pop ebx
10005b7a:	00 10                	add    BYTE PTR [eax],dl
10005b7c:	36 5b                	ss pop ebx
10005b7e:	00 10                	add    BYTE PTR [eax],dl
10005b80:	e1 5a                	loope  0x10005bdc
10005b82:	00 10                	add    BYTE PTR [eax],dl
10005b84:	20 5b 00             	and    BYTE PTR [ebx+0x0],bl
10005b87:	10 2a                	adc    BYTE PTR [edx],ch
10005b89:	59                   	pop    ecx
10005b8a:	00 10                	add    BYTE PTR [eax],dl
10005b8c:	4d                   	dec    ebp
10005b8d:	5a                   	pop    edx
10005b8e:	00 10                	add    BYTE PTR [eax],dl
10005b90:	8b 59 00             	mov    ebx,DWORD PTR [ecx+0x0]
10005b93:	10 ec                	adc    ah,ch
10005b95:	59                   	pop    ecx
10005b96:	00 10                	add    BYTE PTR [eax],dl
