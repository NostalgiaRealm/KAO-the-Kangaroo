
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004485b0 <.text+0x475b0>:
  4485b0:	55                   	push   ebp
  4485b1:	8b ec                	mov    ebp,esp
  4485b3:	83 ec 08             	sub    esp,0x8
  4485b6:	56                   	push   esi
  4485b7:	57                   	push   edi
  4485b8:	e8 9a 92 fb ff       	call   0x401857
  4485bd:	8b 35 3c 7d 55 00    	mov    esi,DWORD PTR ds:0x557d3c
  4485c3:	33 ff                	xor    edi,edi
  4485c5:	2b f0                	sub    esi,eax
  4485c7:	a1 44 7d 55 00       	mov    eax,ds:0x557d44
  4485cc:	3b c7                	cmp    eax,edi
  4485ce:	74 28                	je     0x4485f8
  4485d0:	e8 21 9e fb ff       	call   0x4023f6
  4485d5:	85 c0                	test   eax,eax
  4485d7:	75 1f                	jne    0x4485f8
  4485d9:	39 3d e8 ac 55 00    	cmp    DWORD PTR ds:0x55ace8,edi
  4485df:	75 17                	jne    0x4485f8
  4485e1:	81 fe bb 00 00 00    	cmp    esi,0xbb
  4485e7:	7d 0f                	jge    0x4485f8
  4485e9:	83 fe 04             	cmp    esi,0x4
  4485ec:	c7 05 d8 81 55 00 01 	mov    DWORD PTR ds:0x5581d8,0x1
  4485f3:	00 00 00 
  4485f6:	7d 06                	jge    0x4485fe
  4485f8:	89 3d d8 81 55 00    	mov    DWORD PTR ds:0x5581d8,edi
  4485fe:	a1 dc 81 55 00       	mov    eax,ds:0x5581dc
  448603:	83 f8 02             	cmp    eax,0x2
  448606:	75 28                	jne    0x448630
  448608:	a1 e0 81 55 00       	mov    eax,ds:0x5581e0
  44860d:	40                   	inc    eax
  44860e:	3d 68 01 00 00       	cmp    eax,0x168
  448613:	a3 e0 81 55 00       	mov    ds:0x5581e0,eax
  448618:	72 21                	jb     0x44863b
  44861a:	c7 05 e0 81 55 00 68 	mov    DWORD PTR ds:0x5581e0,0x168
  448621:	01 00 00 
  448624:	c7 05 dc 81 55 00 03 	mov    DWORD PTR ds:0x5581dc,0x3
  44862b:	00 00 00 
  44862e:	eb 0b                	jmp    0x44863b
  448630:	83 f8 03             	cmp    eax,0x3
  448633:	74 06                	je     0x44863b
  448635:	89 3d e0 81 55 00    	mov    DWORD PTR ds:0x5581e0,edi
  44863b:	53                   	push   ebx
  44863c:	e8 bd a4 fb ff       	call   0x402afe
  448641:	0f 31                	rdtsc
  448643:	8b 1d 3c 7d 55 00    	mov    ebx,DWORD PTR ds:0x557d3c
  448649:	89 45 f8             	mov    DWORD PTR [ebp-0x8],eax
  44864c:	a1 ac 81 55 00       	mov    eax,ds:0x5581ac
  448651:	83 e3 03             	and    ebx,0x3
  448654:	3b c7                	cmp    eax,edi
  448656:	89 55 fc             	mov    DWORD PTR [ebp-0x4],edx
  448659:	7e 06                	jle    0x448661
  44865b:	48                   	dec    eax
  44865c:	a3 ac 81 55 00       	mov    ds:0x5581ac,eax
  448661:	a1 b0 81 55 00       	mov    eax,ds:0x5581b0
  448666:	3b c7                	cmp    eax,edi
  448668:	7e 06                	jle    0x448670
  44866a:	48                   	dec    eax
  44866b:	a3 b0 81 55 00       	mov    ds:0x5581b0,eax
  448670:	39 3d a4 81 55 00    	cmp    DWORD PTR ds:0x5581a4,edi
  448676:	74 05                	je     0x44867d
  448678:	e8 34 97 fb ff       	call   0x401db1
  44867d:	89 3d 54 2d 4d 00    	mov    DWORD PTR ds:0x4d2d54,edi
  448683:	e8 4b a7 fb ff       	call   0x402dd3
  448688:	3b df                	cmp    ebx,edi
  44868a:	75 07                	jne    0x448693
  44868c:	e8 dc 9e fb ff       	call   0x40256d
  448691:	eb 05                	jmp    0x448698
  448693:	e8 0e 8e fb ff       	call   0x4014a6
  448698:	39 3d d8 81 55 00    	cmp    DWORD PTR ds:0x5581d8,edi
  44869e:	75 18                	jne    0x4486b8
  4486a0:	53                   	push   ebx
  4486a1:	e8 60 a1 fb ff       	call   0x402806
  4486a6:	53                   	push   ebx
  4486a7:	e8 05 9c fb ff       	call   0x4022b1
  4486ac:	83 c4 08             	add    esp,0x8
  4486af:	3b df                	cmp    ebx,edi
  4486b1:	75 05                	jne    0x4486b8
  4486b3:	e8 f1 8a fb ff       	call   0x4011a9
  4486b8:	53                   	push   ebx
  4486b9:	e8 04 9f fb ff       	call   0x4025c2
  4486be:	53                   	push   ebx
  4486bf:	e8 1d 99 fb ff       	call   0x401fe1
  4486c4:	a1 cc aa 4d 00       	mov    eax,ds:0x4daacc
  4486c9:	83 c4 08             	add    esp,0x8
  4486cc:	3b c7                	cmp    eax,edi
  4486ce:	74 05                	je     0x4486d5
  4486d0:	e8 78 a5 fb ff       	call   0x402c4d
  4486d5:	0f 31                	rdtsc
  4486d7:	8b f8                	mov    edi,eax
  4486d9:	a1 80 f6 4c 00       	mov    eax,ds:0x4cf680
  4486de:	85 c0                	test   eax,eax
  4486e0:	8b f2                	mov    esi,edx
  4486e2:	74 09                	je     0x4486ed
  4486e4:	53                   	push   ebx
  4486e5:	e8 51 8a fb ff       	call   0x40113b
  4486ea:	83 c4 04             	add    esp,0x4
  4486ed:	0f 31                	rdtsc
  4486ef:	2b c7                	sub    eax,edi
  4486f1:	1b d6                	sbb    edx,esi
  4486f3:	8b f0                	mov    esi,eax
  4486f5:	a1 d8 81 55 00       	mov    eax,ds:0x5581d8
  4486fa:	8b fa                	mov    edi,edx
  4486fc:	85 c0                	test   eax,eax
  4486fe:	0f 85 c1 01 00 00    	jne    0x4488c5
  448704:	e8 9a 9a fb ff       	call   0x4021a3
  448709:	a1 94 81 55 00       	mov    eax,ds:0x558194
  44870e:	85 c0                	test   eax,eax
  448710:	0f 85 af 01 00 00    	jne    0x4488c5
  448716:	a1 7c b0 55 00       	mov    eax,ds:0x55b07c
  44871b:	85 c0                	test   eax,eax
  44871d:	0f 84 a2 01 00 00    	je     0x4488c5
  448723:	a1 38 7d 55 00       	mov    eax,ds:0x557d38
  448728:	85 c0                	test   eax,eax
  44872a:	0f 85 95 01 00 00    	jne    0x4488c5
  448730:	8b 0d 64 5c 56 00    	mov    ecx,DWORD PTR ds:0x565c64
  448736:	81 f9 f4 01 00 00    	cmp    ecx,0x1f4
  44873c:	76 38                	jbe    0x448776
  44873e:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  448743:	85 c0                	test   eax,eax
  448745:	7e 0f                	jle    0x448756
  448747:	8a 15 24 a9 55 00    	mov    dl,BYTE PTR ds:0x55a924
  44874d:	33 c0                	xor    eax,eax
  44874f:	84 d2                	test   dl,dl
  448751:	0f 94 c0             	sete   al
  448754:	eb 10                	jmp    0x448766
  448756:	e8 55 8d fb ff       	call   0x4014b0
  44875b:	8b 0d 64 5c 56 00    	mov    ecx,DWORD PTR ds:0x565c64
  448761:	f7 d8                	neg    eax
  448763:	1b c0                	sbb    eax,eax
  448765:	40                   	inc    eax
  448766:	85 c0                	test   eax,eax
  448768:	74 0c                	je     0x448776
  44876a:	c7 05 38 7d 55 00 07 	mov    DWORD PTR ds:0x557d38,0x7
  448771:	00 00 00 
  448774:	eb 7f                	jmp    0x4487f5
  448776:	81 f9 5e 01 00 00    	cmp    ecx,0x15e
  44877c:	76 77                	jbe    0x4487f5
  44877e:	81 f9 68 01 00 00    	cmp    ecx,0x168
  448784:	73 6f                	jae    0x4487f5
  448786:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  44878b:	85 c0                	test   eax,eax
  44878d:	7e 0f                	jle    0x44879e
  44878f:	8a 0d 24 a9 55 00    	mov    cl,BYTE PTR ds:0x55a924
  448795:	33 c0                	xor    eax,eax
  448797:	84 c9                	test   cl,cl
  448799:	0f 94 c0             	sete   al
  44879c:	eb 0a                	jmp    0x4487a8
  44879e:	e8 0d 8d fb ff       	call   0x4014b0
  4487a3:	f7 d8                	neg    eax
  4487a5:	1b c0                	sbb    eax,eax
  4487a7:	40                   	inc    eax
  4487a8:	85 c0                	test   eax,eax
  4487aa:	74 49                	je     0x4487f5
  4487ac:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  4487b1:	c7 05 f0 81 55 00 01 	mov    DWORD PTR ds:0x5581f0,0x1
  4487b8:	00 00 00 
  4487bb:	85 c0                	test   eax,eax
  4487bd:	75 22                	jne    0x4487e1
  4487bf:	6a 01                	push   0x1
  4487c1:	68 f4 01 00 00       	push   0x1f4
  4487c6:	e8 ce a8 fb ff       	call   0x403099
  4487cb:	6a ff                	push   0xffffffff
  4487cd:	e8 60 8d fb ff       	call   0x401532
  4487d2:	68 f4 01 00 00       	push   0x1f4
  4487d7:	e8 18 94 fb ff       	call   0x401bf4
  4487dc:	83 c4 10             	add    esp,0x10
  4487df:	eb 14                	jmp    0x4487f5
  4487e1:	6a ff                	push   0xffffffff
  4487e3:	e8 4a 8d fb ff       	call   0x401532
  4487e8:	68 f4 01 00 00       	push   0x1f4
  4487ed:	e8 02 94 fb ff       	call   0x401bf4
  4487f2:	83 c4 08             	add    esp,0x8
  4487f5:	a1 44 7d 55 00       	mov    eax,ds:0x557d44
  4487fa:	83 c8 01             	or     eax,0x1
  4487fd:	0f 84 c2 00 00 00    	je     0x4488c5
  448803:	8b 0d 84 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d84
  448809:	81 f9 f4 01 00 00    	cmp    ecx,0x1f4
  44880f:	76 38                	jbe    0x448849
  448811:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  448816:	85 c0                	test   eax,eax
  448818:	7e 0f                	jle    0x448829
  44881a:	8a 15 24 a9 55 00    	mov    dl,BYTE PTR ds:0x55a924
  448820:	33 c0                	xor    eax,eax
  448822:	84 d2                	test   dl,dl
  448824:	0f 94 c0             	sete   al
  448827:	eb 10                	jmp    0x448839
  448829:	e8 82 8c fb ff       	call   0x4014b0
  44882e:	8b 0d 84 8d 57 00    	mov    ecx,DWORD PTR ds:0x578d84
  448834:	f7 d8                	neg    eax
  448836:	1b c0                	sbb    eax,eax
  448838:	40                   	inc    eax
  448839:	85 c0                	test   eax,eax
  44883b:	74 0c                	je     0x448849
  44883d:	c7 05 38 7d 55 00 07 	mov    DWORD PTR ds:0x557d38,0x7
  448844:	00 00 00 
  448847:	eb 7c                	jmp    0x4488c5
  448849:	83 f9 7d             	cmp    ecx,0x7d
  44884c:	76 77                	jbe    0x4488c5
  44884e:	81 f9 87 00 00 00    	cmp    ecx,0x87
  448854:	73 6f                	jae    0x4488c5
  448856:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  44885b:	85 c0                	test   eax,eax
  44885d:	7e 0f                	jle    0x44886e
  44885f:	8a 0d 24 a9 55 00    	mov    cl,BYTE PTR ds:0x55a924
  448865:	33 c0                	xor    eax,eax
  448867:	84 c9                	test   cl,cl
  448869:	0f 94 c0             	sete   al
  44886c:	eb 0a                	jmp    0x448878
  44886e:	e8 3d 8c fb ff       	call   0x4014b0
  448873:	f7 d8                	neg    eax
  448875:	1b c0                	sbb    eax,eax
  448877:	40                   	inc    eax
  448878:	85 c0                	test   eax,eax
  44887a:	74 49                	je     0x4488c5
  44887c:	a1 0c 60 56 00       	mov    eax,ds:0x56600c
  448881:	c7 05 f0 81 55 00 01 	mov    DWORD PTR ds:0x5581f0,0x1
  448888:	00 00 00 
  44888b:	85 c0                	test   eax,eax
  44888d:	75 22                	jne    0x4488b1
  44888f:	6a 01                	push   0x1
  448891:	68 f4 01 00 00       	push   0x1f4
  448896:	e8 fe a7 fb ff       	call   0x403099
  44889b:	6a ff                	push   0xffffffff
  44889d:	e8 90 8c fb ff       	call   0x401532
  4488a2:	68 f4 01 00 00       	push   0x1f4
  4488a7:	e8 48 93 fb ff       	call   0x401bf4
  4488ac:	83 c4 10             	add    esp,0x10
  4488af:	eb 14                	jmp    0x4488c5
  4488b1:	68 00 00 00 ff       	push   0xff000000
  4488b6:	e8 77 8c fb ff       	call   0x401532
  4488bb:	6a 7d                	push   0x7d
  4488bd:	e8 32 93 fb ff       	call   0x401bf4
  4488c2:	83 c4 08             	add    esp,0x8
  4488c5:	e8 a4 a5 fb ff       	call   0x402e6e
  4488ca:	85 db                	test   ebx,ebx
  4488cc:	75 12                	jne    0x4488e0
  4488ce:	d9 05 a8 fb 5e 00    	fld    DWORD PTR ds:0x5efba8
  4488d4:	dc 05 00 77 4c 00    	fadd   QWORD PTR ds:0x4c7700
  4488da:	d9 1d a8 fb 5e 00    	fstp   DWORD PTR ds:0x5efba8
  4488e0:	a1 d8 81 55 00       	mov    eax,ds:0x5581d8
  4488e5:	85 c0                	test   eax,eax
  4488e7:	75 0f                	jne    0x4488f8
  4488e9:	53                   	push   ebx
  4488ea:	e8 0e a8 fb ff       	call   0x4030fd
  4488ef:	53                   	push   ebx
  4488f0:	e8 63 8e fb ff       	call   0x401758
  4488f5:	83 c4 08             	add    esp,0x8
  4488f8:	85 db                	test   ebx,ebx
  4488fa:	75 05                	jne    0x448901
  4488fc:	e8 3a 9c fb ff       	call   0x40253b
  448901:	a1 a4 81 55 00       	mov    eax,ds:0x5581a4
  448906:	85 c0                	test   eax,eax
  448908:	74 05                	je     0x44890f
  44890a:	e8 bd a1 fb ff       	call   0x402acc
  44890f:	0f 31                	rdtsc
  448911:	8b 4d f8             	mov    ecx,DWORD PTR [ebp-0x8]
  448914:	8b 5d fc             	mov    ebx,DWORD PTR [ebp-0x4]
  448917:	2b c1                	sub    eax,ecx
  448919:	8b 0d 60 7d 55 00    	mov    ecx,DWORD PTR ds:0x557d60
  44891f:	1b d3                	sbb    edx,ebx
  448921:	8b 1d 64 7d 55 00    	mov    ebx,DWORD PTR ds:0x557d64
  448927:	03 c8                	add    ecx,eax
  448929:	89 0d 60 7d 55 00    	mov    DWORD PTR ds:0x557d60,ecx
  44892f:	8b 0d 68 7d 55 00    	mov    ecx,DWORD PTR ds:0x557d68
  448935:	13 da                	adc    ebx,edx
  448937:	03 ce                	add    ecx,esi
  448939:	89 1d 64 7d 55 00    	mov    DWORD PTR ds:0x557d64,ebx
  44893f:	8b 1d 6c 7d 55 00    	mov    ebx,DWORD PTR ds:0x557d6c
  448945:	89 0d 68 7d 55 00    	mov    DWORD PTR ds:0x557d68,ecx
  44894b:	8b 0d 50 7d 55 00    	mov    ecx,DWORD PTR ds:0x557d50
  448951:	13 df                	adc    ebx,edi
  448953:	03 c8                	add    ecx,eax
  448955:	a1 5c 7d 55 00       	mov    eax,ds:0x557d5c
  44895a:	89 1d 6c 7d 55 00    	mov    DWORD PTR ds:0x557d6c,ebx
  448960:	8b 1d 54 7d 55 00    	mov    ebx,DWORD PTR ds:0x557d54
  448966:	89 0d 50 7d 55 00    	mov    DWORD PTR ds:0x557d50,ecx
  44896c:	8b 0d 58 7d 55 00    	mov    ecx,DWORD PTR ds:0x557d58
  448972:	13 da                	adc    ebx,edx
  448974:	03 ce                	add    ecx,esi
  448976:	13 c7                	adc    eax,edi
  448978:	89 0d 58 7d 55 00    	mov    DWORD PTR ds:0x557d58,ecx
  44897e:	8b 0d 74 7d 55 00    	mov    ecx,DWORD PTR ds:0x557d74
  448984:	a3 5c 7d 55 00       	mov    ds:0x557d5c,eax
  448989:	a1 70 7d 55 00       	mov    eax,ds:0x557d70
  44898e:	be 00 00 00 00       	mov    esi,0x0
  448993:	83 c0 01             	add    eax,0x1
  448996:	56                   	push   esi
  448997:	13 ce                	adc    ecx,esi
  448999:	6a 7d                	push   0x7d
  44899b:	51                   	push   ecx
  44899c:	50                   	push   eax
  44899d:	89 1d 54 7d 55 00    	mov    DWORD PTR ds:0x557d54,ebx
  4489a3:	a3 70 7d 55 00       	mov    ds:0x557d70,eax
  4489a8:	89 0d 74 7d 55 00    	mov    DWORD PTR ds:0x557d74,ecx
  4489ae:	e8 7d be 06 00       	call   0x4b4830
  4489b3:	0b c2                	or     eax,edx
  4489b5:	5b                   	pop    ebx
  4489b6:	75 76                	jne    0x448a2e
  4489b8:	df 2d 58 7d 55 00    	fild   QWORD PTR ds:0x557d58
  4489be:	89 35 58 7d 55 00    	mov    DWORD PTR ds:0x557d58,esi
  4489c4:	89 35 5c 7d 55 00    	mov    DWORD PTR ds:0x557d5c,esi
  4489ca:	d9 c0                	fld    st(0)
  4489cc:	dc 0d 30 70 4c 00    	fmul   QWORD PTR ds:0x4c7030
  4489d2:	df 2d 50 7d 55 00    	fild   QWORD PTR ds:0x557d50
  4489d8:	89 35 50 7d 55 00    	mov    DWORD PTR ds:0x557d50,esi
  4489de:	89 35 54 7d 55 00    	mov    DWORD PTR ds:0x557d54,esi
  4489e4:	de f9                	fdivp  st(1),st
  4489e6:	d9 1d 48 7d 55 00    	fstp   DWORD PTR ds:0x557d48
  4489ec:	df 2d 80 7d 55 00    	fild   QWORD PTR ds:0x557d80
  4489f2:	89 35 80 7d 55 00    	mov    DWORD PTR ds:0x557d80,esi
  4489f8:	89 35 84 7d 55 00    	mov    DWORD PTR ds:0x557d84,esi
  4489fe:	dc 0d 30 70 4c 00    	fmul   QWORD PTR ds:0x4c7030
  448a04:	d8 f1                	fdiv   st,st(1)
  448a06:	d9 1d 88 7d 55 00    	fstp   DWORD PTR ds:0x557d88
  448a0c:	df                   	.byte 0xdf
  448a0d:	2d                   	.byte 0x2d
  448a0e:	78 7d                	js     0x448a8d
