
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00427640 <.text+0x26640>:
  427640:	00 00                	add    BYTE PTR [eax],al
  427642:	43                   	inc    ebx
  427643:	83 fb 01             	cmp    ebx,0x1
  427646:	0f 86 ae fe ff ff    	jbe    0x4274fa
  42764c:	d9 05 10 49 52 00    	fld    DWORD PTR ds:0x524910
  427652:	d8 25 c0 48 52 00    	fsub   DWORD PTR ds:0x5248c0
  427658:	d9 05 ac 48 52 00    	fld    DWORD PTR ds:0x5248ac
  42765e:	d8 25 c4 48 52 00    	fsub   DWORD PTR ds:0x5248c4
  427664:	d9 05 18 49 52 00    	fld    DWORD PTR ds:0x524918
  42766a:	d8 25 c8 48 52 00    	fsub   DWORD PTR ds:0x5248c8
  427670:	66 a1 dc 48 52 00    	mov    ax,ds:0x5248dc
  427676:	8b 15 ac 48 52 00    	mov    edx,DWORD PTR ds:0x5248ac
  42767c:	66 a3 1c 49 52 00    	mov    ds:0x52491c,ax
  427682:	89 15 14 49 52 00    	mov    DWORD PTR ds:0x524914,edx
  427688:	d9 54 24 38          	fst    DWORD PTR [esp+0x38]
  42768c:	d8 4c 24 38          	fmul   DWORD PTR [esp+0x38]
  427690:	d9 c1                	fld    st(1)
  427692:	d8 ca                	fmul   st,st(2)
  427694:	de c1                	faddp  st(1),st
  427696:	d9 c2                	fld    st(2)
  427698:	d8 cb                	fmul   st,st(3)
  42769a:	de c1                	faddp  st(1),st
  42769c:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  4276a2:	df e0                	fnstsw ax
  4276a4:	f6 c4 41             	test   ah,0x41
  4276a7:	dd d8                	fstp   st(0)
  4276a9:	0f 85 0f 01 00 00    	jne    0x4277be
  4276af:	d9 44 24 38          	fld    DWORD PTR [esp+0x38]
  4276b3:	d9 f3                	fpatan
  4276b5:	dc 0d 30 76 4c 00    	fmul   QWORD PTR ds:0x4c7630
  4276bb:	dc 0d 20 76 4c 00    	fmul   QWORD PTR ds:0x4c7620
  4276c1:	e8 7a b9 08 00       	call   0x4b3040
  4276c6:	b9 00 80 00 00       	mov    ecx,0x8000
  4276cb:	2b c8                	sub    ecx,eax
  4276cd:	66 89 0d 1c 49 52 00 	mov    WORD PTR ds:0x52491c,cx
  4276d4:	e9 e7 00 00 00       	jmp    0x4277c0
  4276d9:	83 fb 01             	cmp    ebx,0x1
  4276dc:	0f 87 6a ff ff ff    	ja     0x42764c
  4276e2:	55                   	push   ebp
  4276e3:	68 3c f9 4c 00       	push   0x4cf93c
  4276e8:	e8 22 b7 fd ff       	call   0x402e0f
  4276ed:	d9 05 d0 48 52 00    	fld    DWORD PTR ds:0x5248d0
  4276f3:	d8 25 c0 48 52 00    	fsub   DWORD PTR ds:0x5248c0
  4276f9:	a1 d4 48 52 00       	mov    eax,ds:0x5248d4
  4276fe:	8b 0d 68 48 52 00    	mov    ecx,DWORD PTR ds:0x524868
  427704:	8b 15 d0 48 52 00    	mov    edx,DWORD PTR ds:0x5248d0
  42770a:	a3 cc 48 52 00       	mov    ds:0x5248cc,eax
  42770f:	66 a1 ec 48 52 00    	mov    ax,ds:0x5248ec
  427715:	89 0d 98 48 52 00    	mov    DWORD PTR ds:0x524898,ecx
  42771b:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  42771f:	d9 05 d4 48 52 00    	fld    DWORD PTR ds:0x5248d4
  427725:	d8 25 c4 48 52 00    	fsub   DWORD PTR ds:0x5248c4
  42772b:	8b 0d d4 48 52 00    	mov    ecx,DWORD PTR ds:0x5248d4
  427731:	66 a3 f4 48 52 00    	mov    ds:0x5248f4,ax
  427737:	66 a3 1c 49 52 00    	mov    ds:0x52491c,ax
  42773d:	89 15 10 49 52 00    	mov    DWORD PTR ds:0x524910,edx
  427743:	8b 15 d8 48 52 00    	mov    edx,DWORD PTR ds:0x5248d8
  427749:	8d 44 24 20          	lea    eax,[esp+0x20]
  42774d:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  427751:	d9 05 d8 48 52 00    	fld    DWORD PTR ds:0x5248d8
  427757:	d8 25 c8 48 52 00    	fsub   DWORD PTR ds:0x5248c8
  42775d:	50                   	push   eax
  42775e:	89 0d 14 49 52 00    	mov    DWORD PTR ds:0x524914,ecx
  427764:	89 15 18 49 52 00    	mov    DWORD PTR ds:0x524918,edx
  42776a:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  42776e:	e8 63 b8 fd ff       	call   0x402fd6
  427773:	dc 1d 80 72 4c 00    	fcomp  QWORD PTR ds:0x4c7280
  427779:	83 c4 0c             	add    esp,0xc
  42777c:	df e0                	fnstsw ax
  42777e:	f6 c4 41             	test   ah,0x41
  427781:	75 29                	jne    0x4277ac
  427783:	d9 44 24 18          	fld    DWORD PTR [esp+0x18]
  427787:	d9 44 24 20          	fld    DWORD PTR [esp+0x20]
  42778b:	d9 f3                	fpatan
  42778d:	dc 0d 30 76 4c 00    	fmul   QWORD PTR ds:0x4c7630
  427793:	dc 0d 20 76 4c 00    	fmul   QWORD PTR ds:0x4c7620
  427799:	e8 a2 b8 08 00       	call   0x4b3040
  42779e:	b9 00 80 00 00       	mov    ecx,0x8000
  4277a3:	2b c8                	sub    ecx,eax
  4277a5:	66 89 0d 1c 49 52 00 	mov    WORD PTR ds:0x52491c,cx
  4277ac:	5f                   	pop    edi
  4277ad:	5e                   	pop    esi
  4277ae:	5d                   	pop    ebp
  4277af:	c7 05 08 48 52 00 00 	mov    DWORD PTR ds:0x524808,0x0
  4277b6:	00 00 00 
  4277b9:	5b                   	pop    ebx
  4277ba:	83 c4 38             	add    esp,0x38
  4277bd:	c3                   	ret
  4277be:	dd d8                	fstp   st(0)
  4277c0:	a1 08 48 52 00       	mov    eax,ds:0x524808
  4277c5:	83 f8 04             	cmp    eax,0x4
  4277c8:	72 10                	jb     0x4277da
  4277ca:	83 c0 fc             	add    eax,0xfffffffc
  4277cd:	33 d2                	xor    edx,edx
  4277cf:	b9 03 00 00 00       	mov    ecx,0x3
  4277d4:	f7 f1                	div    ecx
  4277d6:	8b c2                	mov    eax,edx
  4277d8:	eb 05                	jmp    0x4277df
  4277da:	b8 02 00 00 00       	mov    eax,0x2
  4277df:	33 f6                	xor    esi,esi
  4277e1:	2b c6                	sub    eax,esi
  4277e3:	0f 84 ff 02 00 00    	je     0x427ae8
  4277e9:	48                   	dec    eax
  4277ea:	0f 84 60 02 00 00    	je     0x427a50
  4277f0:	48                   	dec    eax
  4277f1:	0f 85 8d 03 00 00    	jne    0x427b84
  4277f7:	a1 f4 48 52 00       	mov    eax,ds:0x5248f4
  4277fc:	8b 15 c0 48 52 00    	mov    edx,DWORD PTR ds:0x5248c0
  427802:	25 ff ff 00 00       	and    eax,0xffff
  427807:	8b 0d c8 48 52 00    	mov    ecx,DWORD PTR ds:0x5248c8
  42780d:	c1 e8 03             	shr    eax,0x3
  427810:	c1 e0 02             	shl    eax,0x2
  427813:	89 15 70 48 52 00    	mov    DWORD PTR ds:0x524870,edx
  427819:	6a 03                	push   0x3
  42781b:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  427821:	d8 0d 68 48 52 00    	fmul   DWORD PTR ds:0x524868
  427827:	89 0d 78 48 52 00    	mov    DWORD PTR ds:0x524878,ecx
  42782d:	d8 05 88 48 52 00    	fadd   DWORD PTR ds:0x524888
  427833:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  427837:	d9 05 cc 48 52 00    	fld    DWORD PTR ds:0x5248cc
  42783d:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  427841:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  427847:	a1 c4 48 52 00       	mov    eax,ds:0x5248c4
  42784c:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
  427850:	d8 0d 68 48 52 00    	fmul   DWORD PTR ds:0x524868
  427856:	a3 74 48 52 00       	mov    ds:0x524874,eax
  42785b:	8b 44 24 20          	mov    eax,DWORD PTR [esp+0x20]
  42785f:	89 15 7c 48 52 00    	mov    DWORD PTR ds:0x52487c,edx
  427865:	8d 54 24 1c          	lea    edx,[esp+0x1c]
  427869:	d8 2d 90 48 52 00    	fsubr  DWORD PTR ds:0x524890
  42786f:	a3 80 48 52 00       	mov    ds:0x524880,eax
  427874:	52                   	push   edx
  427875:	8d 44 24 2c          	lea    eax,[esp+0x2c]
  427879:	68 c0 48 52 00       	push   0x5248c0
  42787e:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  427882:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
  427886:	50                   	push   eax
  427887:	68 b0 48 52 00       	push   0x5248b0
  42788c:	89 0d 84 48 52 00    	mov    DWORD PTR ds:0x524884,ecx
  427892:	e8 f5 ab fd ff       	call   0x40248c
  427897:	83 c4 14             	add    esp,0x14
  42789a:	85 c0                	test   eax,eax
  42789c:	0f 85 dc 00 00 00    	jne    0x42797e
  4278a2:	8b 54 24 28          	mov    edx,DWORD PTR [esp+0x28]
  4278a6:	8b 4c 24 24          	mov    ecx,DWORD PTR [esp+0x24]
  4278aa:	8b 44 24 2c          	mov    eax,DWORD PTR [esp+0x2c]
  4278ae:	89 15 14 48 52 00    	mov    DWORD PTR ds:0x524814,edx
  4278b4:	ba b0 48 52 00       	mov    edx,0x5248b0
  4278b9:	89 35 0c 48 52 00    	mov    DWORD PTR ds:0x52480c,esi
  4278bf:	85 d2                	test   edx,edx
  4278c1:	89 0d 10 48 52 00    	mov    DWORD PTR ds:0x524810,ecx
  4278c7:	a3 18 48 52 00       	mov    ds:0x524818,eax
  4278cc:	0f 84 ca 00 00 00    	je     0x42799c
  4278d2:	52                   	push   edx
  4278d3:	68 c0 48 52 00       	push   0x5248c0
  4278d8:	e8 92 a5 fd ff       	call   0x401e6f
  4278dd:	d9 e1                	fabs
  4278df:	dd 54 24 18          	fst    QWORD PTR [esp+0x18]
  4278e3:	dc 1d 20 70 4c 00    	fcomp  QWORD PTR ds:0x4c7020
  4278e9:	83 c4 08             	add    esp,0x8
  4278ec:	df e0                	fnstsw ax
  4278ee:	f6 c4 41             	test   ah,0x41
  4278f1:	0f 85 a5 00 00 00    	jne    0x42799c
  4278f7:	8d 44 24 24          	lea    eax,[esp+0x24]
  4278fb:	8d 4c 24 3c          	lea    ecx,[esp+0x3c]
  4278ff:	50                   	push   eax
  427900:	68 c0 48 52 00       	push   0x5248c0
  427905:	51                   	push   ecx
  427906:	e8 7a a3 fd ff       	call   0x401c85
  42790b:	8d 54 24 48          	lea    edx,[esp+0x48]
  42790f:	52                   	push   edx
  427910:	e8 6e a0 fd ff       	call   0x401983
  427915:	d9 5c 24 60          	fstp   DWORD PTR [esp+0x60]
  427919:	d9 44 24 60          	fld    DWORD PTR [esp+0x60]
  42791d:	d8 0d 88 76 4c 00    	fmul   DWORD PTR ds:0x4c7688
  427923:	83 c4 10             	add    esp,0x10
  427926:	8d 44 24 3c          	lea    eax,[esp+0x3c]
  42792a:	8d 4c 24 24          	lea    ecx,[esp+0x24]
  42792e:	8d 54 24 30          	lea    edx,[esp+0x30]
  427932:	dc 74 24 10          	fdiv   QWORD PTR [esp+0x10]
  427936:	50                   	push   eax
  427937:	83 ec 08             	sub    esp,0x8
  42793a:	d8 74 24 5c          	fdiv   DWORD PTR [esp+0x5c]
  42793e:	dd 1c 24             	fstp   QWORD PTR [esp]
  427941:	51                   	push   ecx
  427942:	52                   	push   edx
  427943:	e8 64 a9 fd ff       	call   0x4022ac
  427948:	d9 44 24 48          	fld    DWORD PTR [esp+0x48]
  42794c:	8b 44 24 44          	mov    eax,DWORD PTR [esp+0x44]
  427950:	8b 4c 24 48          	mov    ecx,DWORD PTR [esp+0x48]
  427954:	8b 54 24 4c          	mov    edx,DWORD PTR [esp+0x4c]
  427958:	83 c4 0c             	add    esp,0xc
  42795b:	a3 d0 48 52 00       	mov    ds:0x5248d0,eax
  427960:	89 0d d4 48 52 00    	mov    DWORD PTR ds:0x5248d4,ecx
  427966:	dd 1c 24             	fstp   QWORD PTR [esp]
  427969:	68 08 f9 4c 00       	push   0x4cf908
  42796e:	89 15 d8 48 52 00    	mov    DWORD PTR ds:0x5248d8,edx
  427974:	e8 96 b4 fd ff       	call   0x402e0f
  427979:	83 c4 0c             	add    esp,0xc
  42797c:	eb 3b                	jmp    0x4279b9
  42797e:	33 c9                	xor    ecx,ecx
  427980:	c7 05 0c 48 52 00 01 	mov    DWORD PTR ds:0x52480c,0x1
  427987:	00 00 00 
  42798a:	89 0d 10 48 52 00    	mov    DWORD PTR ds:0x524810,ecx
  427990:	89 0d 14 48 52 00    	mov    DWORD PTR ds:0x524814,ecx
  427996:	89 0d 18 48 52 00    	mov    DWORD PTR ds:0x524818,ecx
  42799c:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  4279a0:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  4279a4:	8b 54 24 20          	mov    edx,DWORD PTR [esp+0x20]
  4279a8:	a3 d0 48 52 00       	mov    ds:0x5248d0,eax
  4279ad:	89 0d d4 48 52 00    	mov    DWORD PTR ds:0x5248d4,ecx
  4279b3:	89 15 d8 48 52 00    	mov    DWORD PTR ds:0x5248d8,edx
  4279b9:	d9 05 d0 48 52 00    	fld    DWORD PTR ds:0x5248d0
  4279bf:	d8 25 c0 48 52 00    	fsub   DWORD PTR ds:0x5248c0
  4279c5:	d9 05 d8 48 52 00    	fld    DWORD PTR ds:0x5248d8
  4279cb:	d8 25 c8 48 52 00    	fsub   DWORD PTR ds:0x5248c8
  4279d1:	d9 c0                	fld    st(0)
  4279d3:	d8 c9                	fmul   st,st(1)
  4279d5:	d9 c2                	fld    st(2)
  4279d7:	d8 cb                	fmul   st,st(3)
  4279d9:	de c1                	faddp  st(1),st
  4279db:	d9 fa                	fsqrt
  4279dd:	dd da                	fstp   st(2)
  4279df:	dd d8                	fstp   st(0)
  4279e1:	d8 15 68 48 52 00    	fcom   DWORD PTR ds:0x524868
  4279e7:	df e0                	fnstsw ax
  4279e9:	f6 c4 01             	test   ah,0x1
  4279ec:	74 08                	je     0x4279f6
  4279ee:	d9 1d 68 48 52 00    	fstp   DWORD PTR ds:0x524868
  4279f4:	eb 1f                	jmp    0x427a15
  4279f6:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
  4279fa:	8b 4c 24 1c          	mov    ecx,DWORD PTR [esp+0x1c]
  4279fe:	8b 54 24 20          	mov    edx,DWORD PTR [esp+0x20]
  427a02:	a3 d0 48 52 00       	mov    ds:0x5248d0,eax
  427a07:	dd d8                	fstp   st(0)
  427a09:	89 0d d4 48 52 00    	mov    DWORD PTR ds:0x5248d4,ecx
  427a0f:	89 15 d8 48 52 00    	mov    DWORD PTR ds:0x5248d8,edx
  427a15:	8b 0d f4 48 52 00    	mov    ecx,DWORD PTR ds:0x5248f4
  427a1b:	66 a1 f4 48 52 00    	mov    ax,ds:0x5248f4
  427a21:	d9 05 68 48 52 00    	fld    DWORD PTR ds:0x524868
  427a27:	81 e1 ff ff 00 00    	and    ecx,0xffff
  427a2d:	66 a3 ec 48 52 00    	mov    ds:0x5248ec,ax
  427a33:	51                   	push   ecx
  427a34:	83 ec 08             	sub    esp,0x8
  427a37:	dd 1c 24             	fstp   QWORD PTR [esp]
  427a3a:	d9 05 d4 48 52 00    	fld    DWORD PTR ds:0x5248d4
  427a40:	83 ec 08             	sub    esp,0x8
  427a43:	dd 1c 24             	fstp   QWORD PTR [esp]
  427a46:	68 e0 f8 4c 00       	push   0x4cf8e0
  427a4b:	e9 2c 01 00 00       	jmp    0x427b7c
  427a50:	68 cc f8 4c 00       	push   0x4cf8cc
  427a55:	e8 b5 b3 fd ff       	call   0x402e0f
  427a5a:	8b 0d dc 48 52 00    	mov    ecx,DWORD PTR ds:0x5248dc
  427a60:	83 c4 04             	add    esp,0x4
  427a63:	81 e1 ff ff 00 00    	and    ecx,0xffff
  427a69:	66 8b 15 dc 48 52 00 	mov    dx,WORD PTR ds:0x5248dc
  427a70:	8b c1                	mov    eax,ecx
  427a72:	51                   	push   ecx
  427a73:	c1 e8 03             	shr    eax,0x3
  427a76:	c1 e0 02             	shl    eax,0x2
  427a79:	68 00 00 34 40       	push   0x40340000
  427a7e:	56                   	push   esi
  427a7f:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  427a85:	d8 0d dc 71 4c 00    	fmul   DWORD PTR ds:0x4c71dc
  427a8b:	83 ec 08             	sub    esp,0x8
  427a8e:	66 89 15 ec 48 52 00 	mov    WORD PTR ds:0x5248ec,dx
  427a95:	c7 05 68 48 52 00 00 	mov    DWORD PTR ds:0x524868,0x41a00000
  427a9c:	00 a0 41 
  427a9f:	d8 05 88 48 52 00    	fadd   DWORD PTR ds:0x524888
  427aa5:	d9 1d d0 48 52 00    	fstp   DWORD PTR ds:0x5248d0
  427aab:	d9 05 ac 48 52 00    	fld    DWORD PTR ds:0x5248ac
  427ab1:	dc 05 78 76 4c 00    	fadd   QWORD PTR ds:0x4c7678
  427ab7:	d9 1d d4 48 52 00    	fstp   DWORD PTR ds:0x5248d4
  427abd:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  427ac3:	d8 0d dc 71 4c 00    	fmul   DWORD PTR ds:0x4c71dc
  427ac9:	d8 2d 90 48 52 00    	fsubr  DWORD PTR ds:0x524890
  427acf:	d9 1d d8 48 52 00    	fstp   DWORD PTR ds:0x5248d8
  427ad5:	d9 05 d4 48 52 00    	fld    DWORD PTR ds:0x5248d4
  427adb:	dd 1c 24             	fstp   QWORD PTR [esp]
  427ade:	68 a8 f8 4c 00       	push   0x4cf8a8
  427ae3:	e9 94 00 00 00       	jmp    0x427b7c
  427ae8:	68 94 f8 4c 00       	push   0x4cf894
  427aed:	e8 1d b3 fd ff       	call   0x402e0f
  427af2:	8b 0d 1c 48 52 00    	mov    ecx,DWORD PTR ds:0x52481c
  427af8:	66 a1 dc 48 52 00    	mov    ax,ds:0x5248dc
  427afe:	89 0d 68 48 52 00    	mov    DWORD PTR ds:0x524868,ecx
  427b04:	8b 0d dc 48 52 00    	mov    ecx,DWORD PTR ds:0x5248dc
  427b0a:	81 e1 ff ff 00 00    	and    ecx,0xffff
  427b10:	66 a3 ec 48 52 00    	mov    ds:0x5248ec,ax
  427b16:	8b c1                	mov    eax,ecx
  427b18:	83 c4 04             	add    esp,0x4
  427b1b:	c1 e8 03             	shr    eax,0x3
  427b1e:	c1 e0 02             	shl    eax,0x2
  427b21:	51                   	push   ecx
  427b22:	8b 15 ac 48 52 00    	mov    edx,DWORD PTR ds:0x5248ac
  427b28:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  427b2e:	d8 0d 1c 48 52 00    	fmul   DWORD PTR ds:0x52481c
  427b34:	83 ec 08             	sub    esp,0x8
  427b37:	89 15 d4 48 52 00    	mov    DWORD PTR ds:0x5248d4,edx
  427b3d:	83 ec 08             	sub    esp,0x8
  427b40:	d8 05 88 48 52 00    	fadd   DWORD PTR ds:0x524888
  427b46:	d9 1d d0 48 52 00    	fstp   DWORD PTR ds:0x5248d0
  427b4c:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  427b52:	d8 0d 1c 48 52 00    	fmul   DWORD PTR ds:0x52481c
  427b58:	d8 2d 90 48 52 00    	fsubr  DWORD PTR ds:0x524890
  427b5e:	d9 1d d8 48 52 00    	fstp   DWORD PTR ds:0x5248d8
  427b64:	d9 05 1c 48 52 00    	fld    DWORD PTR ds:0x52481c
  427b6a:	dd 5c 24 08          	fstp   QWORD PTR [esp+0x8]
  427b6e:	d9 05 ac 48 52 00    	fld    DWORD PTR ds:0x5248ac
  427b74:	dd 1c 24             	fstp   QWORD PTR [esp]
  427b77:	68 c0 f9 4c 00       	push   0x4cf9c0
  427b7c:	e8 8e b2 fd ff       	call   0x402e0f
  427b81:	83 c4 18             	add    esp,0x18
  427b84:	a1 68 48 52 00       	mov    eax,ds:0x524868
  427b89:	50                   	push   eax
  427b8a:	68 c0 48 52 00       	push   0x5248c0
  427b8f:	68 d0 48 52 00       	push   0x5248d0
  427b94:	e8 17 05 00 00       	call   0x4280b0
  427b99:	83 c4 0c             	add    esp,0xc
  427b9c:	85 c0                	test   eax,eax
  427b9e:	0f 84 aa 01 00 00    	je     0x427d4e
  427ba4:	68 80 f8 4c 00       	push   0x4cf880
  427ba9:	e8 61 b2 fd ff       	call   0x402e0f
  427bae:	8b 0d d4 48 52 00    	mov    ecx,DWORD PTR ds:0x5248d4
  427bb4:	8b 15 68 48 52 00    	mov    edx,DWORD PTR ds:0x524868
  427bba:	66 a1 ec 48 52 00    	mov    ax,ds:0x5248ec
  427bc0:	89 0d cc 48 52 00    	mov    DWORD PTR ds:0x5248cc,ecx
  427bc6:	8b 0d 9c f6 4c 00    	mov    ecx,DWORD PTR ds:0x4cf69c
  427bcc:	89 15 98 48 52 00    	mov    DWORD PTR ds:0x524898,edx
  427bd2:	66 8b 15 dc 48 52 00 	mov    dx,WORD PTR ds:0x5248dc
  427bd9:	51                   	push   ecx
  427bda:	68 00 01 00 00       	push   0x100
  427bdf:	6a 01                	push   0x1
  427be1:	52                   	push   edx
  427be2:	50                   	push   eax
  427be3:	66 a3 f4 48 52 00    	mov    ds:0x5248f4,ax
  427be9:	e8 42 09 00 00       	call   0x428530
  427bee:	8b 0d ac 48 52 00    	mov    ecx,DWORD PTR ds:0x5248ac
  427bf4:	8b 15 cc 48 52 00    	mov    edx,DWORD PTR ds:0x5248cc
  427bfa:	66 a3 ec 48 52 00    	mov    ds:0x5248ec,ax
  427c00:	a1 a4 f6 4c 00       	mov    eax,ds:0x4cf6a4
  427c05:	50                   	push   eax
  427c06:	68 00 00 20 41       	push   0x41200000
  427c0b:	6a 01                	push   0x1
  427c0d:	51                   	push   ecx
  427c0e:	52                   	push   edx
  427c0f:	e8 7c 08 00 00       	call   0x428490
  427c14:	a1 a0 f6 4c 00       	mov    eax,ds:0x4cf6a0
  427c19:	8b 0d 1c 48 52 00    	mov    ecx,DWORD PTR ds:0x52481c
  427c1f:	8b 15 98 48 52 00    	mov    edx,DWORD PTR ds:0x524898
  427c25:	50                   	push   eax
  427c26:	d9 9c 24 80 00 00 00 	fstp   DWORD PTR [esp+0x80]
  427c2d:	68 00 00 a0 40       	push   0x40a00000
  427c32:	6a 01                	push   0x1
  427c34:	51                   	push   ecx
  427c35:	52                   	push   edx
  427c36:	e8 55 08 00 00       	call   0x428490
  427c3b:	8b 0d ec 48 52 00    	mov    ecx,DWORD PTR ds:0x5248ec
  427c41:	83 c4 40             	add    esp,0x40
  427c44:	d9 1d 68 48 52 00    	fstp   DWORD PTR ds:0x524868
  427c4a:	81 e1 ff ff 00 00    	and    ecx,0xffff
  427c50:	8b 54 24 50          	mov    edx,DWORD PTR [esp+0x50]
  427c54:	8b c1                	mov    eax,ecx
  427c56:	51                   	push   ecx
  427c57:	c1 e8 03             	shr    eax,0x3
  427c5a:	c1 e0 02             	shl    eax,0x2
  427c5d:	83 ec 08             	sub    esp,0x8
  427c60:	89 15 d4 48 52 00    	mov    DWORD PTR ds:0x5248d4,edx
  427c66:	d9 80 7c 8c 62 00    	fld    DWORD PTR [eax+0x628c7c]
  427c6c:	d8 0d 68 48 52 00    	fmul   DWORD PTR ds:0x524868
  427c72:	83 ec 08             	sub    esp,0x8
  427c75:	d8 05 88 48 52 00    	fadd   DWORD PTR ds:0x524888
  427c7b:	d9 1d d0 48 52 00    	fstp   DWORD PTR ds:0x5248d0
  427c81:	d9 80 7c ac 62 00    	fld    DWORD PTR [eax+0x62ac7c]
  427c87:	d8 0d 68 48 52 00    	fmul   DWORD PTR ds:0x524868
  427c8d:	d8 2d 90 48 52 00    	fsubr  DWORD PTR ds:0x524890
  427c93:	d9 1d d8 48 52 00    	fstp   DWORD PTR ds:0x5248d8
  427c99:	d9 05 68 48 52 00    	fld    DWORD PTR ds:0x524868
  427c9f:	dd 5c 24 08          	fstp   QWORD PTR [esp+0x8]
  427ca3:	d9 44 24 64          	fld    DWORD PTR [esp+0x64]
  427ca7:	dd 1c 24             	fstp   QWORD PTR [esp]
  427caa:	6a ff                	push   0xffffffff
  427cac:	68 54 f8 4c 00       	push   0x4cf854
  427cb1:	e8 59 b1 fd ff       	call   0x402e0f
  427cb6:	a1 68 48 52 00       	mov    eax,ds:0x524868
  427cbb:	50                   	push   eax
  427cbc:	68 c0 48 52 00       	push   0x5248c0
  427cc1:	68 d0 48 52 00       	push   0x5248d0
  427cc6:	e8 e5 03 00 00       	call   0x4280b0
  427ccb:	8b 0d ec 48 52 00    	mov    ecx,DWORD PTR ds:0x5248ec
  427cd1:	83 c4 28             	add    esp,0x28
  427cd4:	d9 05 68 48 52 00    	fld    DWORD PTR ds:0x524868
  427cda:	81 e1 ff ff 00 00    	and    ecx,0xffff
  427ce0:	51                   	push   ecx
  427ce1:	83 ec 08             	sub    esp,0x8
  427ce4:	dd 1c 24             	fstp   QWORD PTR [esp]
  427ce7:	d9 05 d4 48 52 00    	fld    DWORD PTR ds:0x5248d4
  427ced:	83 ec 08             	sub    esp,0x8
  427cf0:	dd 1c 24             	fstp   QWORD PTR [esp]
  427cf3:	50                   	push   eax
  427cf4:	68 54 f8 4c 00       	push   0x4cf854
  427cf9:	e8 11 b1 fd ff       	call   0x402e0f
  427cfe:	d9 05 10 49 52 00    	fld    DWORD PTR ds:0x524910
  427d04:	d8 25 c0 48 52 00    	fsub   DWORD PTR ds:0x5248c0
  427d0a:	8d 54 24 4c          	lea    edx,[esp+0x4c]
  427d0e:	89 35 08 48 52 00    	mov    DWORD PTR ds:0x524808,esi
  427d14:	52                   	push   edx
  427d15:	68 1c 49 52 00       	push   0x52491c
  427d1a:	d9 5c 24 54          	fstp   DWORD PTR [esp+0x54]
  427d1e:	d9 05 14 49 52 00    	fld    DWORD PTR ds:0x524914
  427d24:	d8 25 c4 48 52 00    	fsub   DWORD PTR ds:0x5248c4
  427d2a:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  427d2e:	d9 05 18 49 52 00    	fld    DWORD PTR ds:0x524918
  427d34:	d8 25 c8 48 52 00    	fsub   DWORD PTR ds:0x5248c8
  427d3a:	d9 5c 24 5c          	fstp   DWORD PTR [esp+0x5c]
  427d3e:	e8 3e b2 fd ff       	call   0x402f81
  427d43:	83 c4 24             	add    esp,0x24
  427d46:	5f                   	pop    edi
  427d47:	5e                   	pop    esi
  427d48:	5d                   	pop    ebp
  427d49:	5b                   	pop    ebx
  427d4a:	83 c4 38             	add    esp,0x38
  427d4d:	c3                   	ret
  427d4e:	a1 08 48 52 00       	mov    eax,ds:0x524808
  427d53:	5f                   	pop    edi
  427d54:	40                   	inc    eax
  427d55:	5e                   	pop    esi
  427d56:	5d                   	pop    ebp
  427d57:	a3 08 48 52 00       	mov    ds:0x524808,eax
  427d5c:	5b                   	pop    ebx
  427d5d:	83 c4 38             	add    esp,0x38
  427d60:	c3                   	ret
  427d61:	90                   	nop
  427d62:	90                   	nop
  427d63:	90                   	nop
  427d64:	90                   	nop
  427d65:	90                   	nop
  427d66:	90                   	nop
  427d67:	90                   	nop
  427d68:	90                   	nop
  427d69:	90                   	nop
  427d6a:	90                   	nop
  427d6b:	90                   	nop
  427d6c:	90                   	nop
  427d6d:	90                   	nop
  427d6e:	90                   	nop
  427d6f:	90                   	nop
  427d70:	cc                   	int3
  427d71:	cc                   	int3
  427d72:	cc                   	int3
  427d73:	cc                   	int3
  427d74:	cc                   	int3
  427d75:	cc                   	int3
  427d76:	cc                   	int3
  427d77:	cc                   	int3
  427d78:	cc                   	int3
  427d79:	cc                   	int3
  427d7a:	cc                   	int3
  427d7b:	cc                   	int3
  427d7c:	cc                   	int3
  427d7d:	cc                   	int3
  427d7e:	cc                   	int3
  427d7f:	cc                   	int3
  427d80:	cc                   	int3
  427d81:	cc                   	int3
  427d82:	cc                   	int3
  427d83:	cc                   	int3
  427d84:	cc                   	int3
  427d85:	cc                   	int3
  427d86:	cc                   	int3
  427d87:	cc                   	int3
  427d88:	cc                   	int3
  427d89:	cc                   	int3
  427d8a:	cc                   	int3
  427d8b:	cc                   	int3
  427d8c:	cc                   	int3
  427d8d:	cc                   	int3
  427d8e:	cc                   	int3
  427d8f:	cc                   	int3
