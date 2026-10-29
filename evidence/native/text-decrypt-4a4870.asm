
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004a4870 <.text+0xa3870>:
  4a4870:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
  4a4874:	53                   	push   ebx
  4a4875:	55                   	push   ebp
  4a4876:	56                   	push   esi
  4a4877:	57                   	push   edi
  4a4878:	68 ec f8 4d 00       	push   0x4df8ec
  4a487d:	6a 04                	push   0x4
  4a487f:	8b f1                	mov    esi,ecx
  4a4881:	50                   	push   eax
  4a4882:	e8 12 d4 f5 ff       	call   0x401c99
  4a4887:	8a 4c 24 24          	mov    cl,BYTE PTR [esp+0x24]
  4a488b:	83 c4 0c             	add    esp,0xc
  4a488e:	88 4e 14             	mov    BYTE PTR [esi+0x14],cl
  4a4891:	8a 4c 24 1c          	mov    cl,BYTE PTR [esp+0x1c]
  4a4895:	33 ed                	xor    ebp,ebp
  4a4897:	89 06                	mov    DWORD PTR [esi],eax
  4a4899:	84 c9                	test   cl,cl
  4a489b:	89 6e 04             	mov    DWORD PTR [esi+0x4],ebp
  4a489e:	89 6e 10             	mov    DWORD PTR [esi+0x10],ebp
  4a48a1:	0f 84 a6 00 00 00    	je     0x4a494d
  4a48a7:	68 ec f8 4d 00       	push   0x4df8ec
  4a48ac:	6a 0a                	push   0xa
  4a48ae:	6a 01                	push   0x1
  4a48b0:	50                   	push   eax
  4a48b1:	e8 a4 d1 f5 ff       	call   0x401a5a
  4a48b6:	8b f8                	mov    edi,eax
  4a48b8:	68 ec f8 4d 00       	push   0x4df8ec
  4a48bd:	6a 0b                	push   0xb
  4a48bf:	57                   	push   edi
  4a48c0:	e8 3c e9 f5 ff       	call   0x403201
  4a48c5:	68 ec f8 4d 00       	push   0x4df8ec
  4a48ca:	6a 0c                	push   0xc
  4a48cc:	57                   	push   edi
  4a48cd:	50                   	push   eax
  4a48ce:	89 46 0c             	mov    DWORD PTR [esi+0xc],eax
  4a48d1:	e8 dc e7 f5 ff       	call   0x4030b2
  4a48d6:	68 ec f8 4d 00       	push   0x4df8ec
  4a48db:	6a 0d                	push   0xd
  4a48dd:	57                   	push   edi
  4a48de:	89 46 08             	mov    DWORD PTR [esi+0x8],eax
  4a48e1:	e8 0f cd f5 ff       	call   0x4015f5
  4a48e6:	a1 4c ce 5c 00       	mov    eax,ds:0x5cce4c
  4a48eb:	83 c4 38             	add    esp,0x38
  4a48ee:	3b c5                	cmp    eax,ebp
  4a48f0:	0f 84 ac 00 00 00    	je     0x4a49a2
  4a48f6:	b0 74                	mov    al,0x74
  4a48f8:	33 c9                	xor    ecx,ecx
  4a48fa:	88 44 24 18          	mov    BYTE PTR [esp+0x18],al
  4a48fe:	88 44 24 1a          	mov    BYTE PTR [esp+0x1a],al
  4a4902:	8b 46 0c             	mov    eax,DWORD PTR [esi+0xc]
  4a4905:	c6 44 24 19 61       	mov    BYTE PTR [esp+0x19],0x61
  4a490a:	3b c5                	cmp    eax,ebp
  4a490c:	c6 44 24 1b 65       	mov    BYTE PTR [esp+0x1b],0x65
  4a4911:	b3 12                	mov    bl,0x12
  4a4913:	0f 86 89 00 00 00    	jbe    0x4a49a2
  4a4919:	8b 56 08             	mov    edx,DWORD PTR [esi+0x8]
  4a491c:	8b c1                	mov    eax,ecx
  4a491e:	25 03 00 00 80       	and    eax,0x80000003
  4a4923:	8d 3c 11             	lea    edi,[ecx+edx*1]
  4a4926:	8a 14 11             	mov    dl,BYTE PTR [ecx+edx*1]
  4a4929:	79 05                	jns    0x4a4930
  4a492b:	48                   	dec    eax
  4a492c:	83 c8 fc             	or     eax,0xfffffffc
  4a492f:	40                   	inc    eax
  4a4930:	8a 44 04 18          	mov    al,BYTE PTR [esp+eax*1+0x18]
  4a4934:	32 c2                	xor    al,dl
  4a4936:	2a c3                	sub    al,bl
  4a4938:	41                   	inc    ecx
  4a4939:	88 07                	mov    BYTE PTR [edi],al
  4a493b:	8b 46 0c             	mov    eax,DWORD PTR [esi+0xc]
  4a493e:	3b c8                	cmp    ecx,eax
  4a4940:	8a da                	mov    bl,dl
  4a4942:	72 d5                	jb     0x4a4919
  4a4944:	8b c6                	mov    eax,esi
  4a4946:	5f                   	pop    edi
  4a4947:	5e                   	pop    esi
  4a4948:	5d                   	pop    ebp
  4a4949:	5b                   	pop    ebx
  4a494a:	c2 0c 00             	ret    0xc
  4a494d:	68 f8 30 4d 00       	push   0x4d30f8
  4a4952:	50                   	push   eax
  4a4953:	e8 41 f8 00 00       	call   0x4b4199
  4a4958:	8b f8                	mov    edi,eax
  4a495a:	83 c4 08             	add    esp,0x8
  4a495d:	3b fd                	cmp    edi,ebp
  4a495f:	74 3b                	je     0x4a499c
  4a4961:	57                   	push   edi
  4a4962:	e8 b4 d3 f5 ff       	call   0x401d1b
  4a4967:	68 ec f8 4d 00       	push   0x4df8ec
  4a496c:	6a 20                	push   0x20
  4a496e:	50                   	push   eax
  4a496f:	89 46 0c             	mov    DWORD PTR [esi+0xc],eax
  4a4972:	e8 e0 e7 f5 ff       	call   0x403157
  4a4977:	8b 4e 0c             	mov    ecx,DWORD PTR [esi+0xc]
  4a497a:	57                   	push   edi
  4a497b:	51                   	push   ecx
  4a497c:	6a 01                	push   0x1
  4a497e:	50                   	push   eax
  4a497f:	89 46 08             	mov    DWORD PTR [esi+0x8],eax
  4a4982:	e8 35 0a 01 00       	call   0x4b53bc
  4a4987:	57                   	push   edi
  4a4988:	89 46 0c             	mov    DWORD PTR [esi+0xc],eax
  4a498b:	e8 3c f7 00 00       	call   0x4b40cc
  4a4990:	83 c4 24             	add    esp,0x24
  4a4993:	8b c6                	mov    eax,esi
  4a4995:	5f                   	pop    edi
  4a4996:	5e                   	pop    esi
  4a4997:	5d                   	pop    ebp
  4a4998:	5b                   	pop    ebx
  4a4999:	c2 0c 00             	ret    0xc
  4a499c:	89 6e 08             	mov    DWORD PTR [esi+0x8],ebp
  4a499f:	89 6e 0c             	mov    DWORD PTR [esi+0xc],ebp
  4a49a2:	8b c6                	mov    eax,esi
  4a49a4:	5f                   	pop    edi
  4a49a5:	5e                   	pop    esi
  4a49a6:	5d                   	pop    ebp
  4a49a7:	5b                   	pop    ebx
  4a49a8:	c2                   	.byte 0xc2
