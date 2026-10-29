
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

100069b0 <.text+0x59b0>:
100069b0:	83 ec 18             	sub    esp,0x18
100069b3:	8b 44 24 28          	mov    eax,DWORD PTR [esp+0x28]
100069b7:	56                   	push   esi
100069b8:	33 f6                	xor    esi,esi
100069ba:	8b 48 10             	mov    ecx,DWORD PTR [eax+0x10]
100069bd:	8b 50 20             	mov    edx,DWORD PTR [eax+0x20]
100069c0:	89 4c 24 04          	mov    DWORD PTR [esp+0x4],ecx
100069c4:	8b 48 1c             	mov    ecx,DWORD PTR [eax+0x1c]
100069c7:	3b ce                	cmp    ecx,esi
100069c9:	89 54 24 08          	mov    DWORD PTR [esp+0x8],edx
100069cd:	89 74 24 14          	mov    DWORD PTR [esp+0x14],esi
100069d1:	0f 86 8a 01 00 00    	jbe    0x10006b61
100069d7:	53                   	push   ebx
100069d8:	8b 5c 24 24          	mov    ebx,DWORD PTR [esp+0x24]
100069dc:	55                   	push   ebp
100069dd:	57                   	push   edi
100069de:	8b 7c 24 30          	mov    edi,DWORD PTR [esp+0x30]
100069e2:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
100069e6:	8b 48 18             	mov    ecx,DWORD PTR [eax+0x18]
100069e9:	89 5c 24 30          	mov    DWORD PTR [esp+0x30],ebx
100069ed:	85 c9                	test   ecx,ecx
100069ef:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
100069f3:	c7 44 24 1c 00 00 00 	mov    DWORD PTR [esp+0x1c],0x0
100069fa:	00 
100069fb:	0f 86 3f 01 00 00    	jbe    0x10006b40
10006a01:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
10006a05:	c1 e1 05             	shl    ecx,0x5
10006a08:	8d 89 40 5d 02 10    	lea    ecx,[ecx+0x10025d40]
10006a0e:	89 4c 24 2c          	mov    DWORD PTR [esp+0x2c],ecx
10006a12:	8b 11                	mov    edx,DWORD PTR [ecx]
10006a14:	8b 6c 24 34          	mov    ebp,DWORD PTR [esp+0x34]
10006a18:	83 fa 08             	cmp    edx,0x8
10006a1b:	75 17                	jne    0x10006a34
10006a1d:	85 ed                	test   ebp,ebp
10006a1f:	74 13                	je     0x10006a34
10006a21:	8b 4c 24 30          	mov    ecx,DWORD PTR [esp+0x30]
10006a25:	8a 14 3e             	mov    dl,BYTE PTR [esi+edi*1]
10006a28:	88 11                	mov    BYTE PTR [ecx],dl
10006a2a:	41                   	inc    ecx
10006a2b:	89 4c 24 30          	mov    DWORD PTR [esp+0x30],ecx
10006a2f:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
10006a33:	46                   	inc    esi
10006a34:	83 39 10             	cmp    DWORD PTR [ecx],0x10
10006a37:	0f 85 af 00 00 00    	jne    0x10006aec
10006a3d:	85 ed                	test   ebp,ebp
10006a3f:	74 45                	je     0x10006a86
10006a41:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
10006a45:	85 d2                	test   edx,edx
10006a47:	75 3d                	jne    0x10006a86
10006a49:	33 c0                	xor    eax,eax
10006a4b:	8b 4c 24 10          	mov    ecx,DWORD PTR [esp+0x10]
10006a4f:	8a 04 3e             	mov    al,BYTE PTR [esi+edi*1]
10006a52:	6a 01                	push   0x1
10006a54:	51                   	push   ecx
10006a55:	6a 00                	push   0x0
10006a57:	66 0f b6 54 85 00    	movzx  dx,BYTE PTR [ebp+eax*4+0x0]
10006a5d:	66 0f b6 4c 85 01    	movzx  cx,BYTE PTR [ebp+eax*4+0x1]
10006a63:	8d 44 85 00          	lea    eax,[ebp+eax*4+0x0]
10006a67:	52                   	push   edx
10006a68:	51                   	push   ecx
10006a69:	66 0f b6 50 02       	movzx  dx,BYTE PTR [eax+0x2]
10006a6e:	52                   	push   edx
10006a6f:	e8 26 a7 ff ff       	call   0x1000119a
10006a74:	8b 4c 24 44          	mov    ecx,DWORD PTR [esp+0x44]
10006a78:	66 89 03             	mov    WORD PTR [ebx],ax
10006a7b:	8b 44 24 50          	mov    eax,DWORD PTR [esp+0x50]
10006a7f:	83 c4 18             	add    esp,0x18
10006a82:	83 c3 02             	add    ebx,0x2
10006a85:	46                   	inc    esi
10006a86:	83 39 10             	cmp    DWORD PTR [ecx],0x10
10006a89:	75 61                	jne    0x10006aec
10006a8b:	85 ed                	test   ebp,ebp
10006a8d:	74 1a                	je     0x10006aa9
10006a8f:	8b 54 24 14          	mov    edx,DWORD PTR [esp+0x14]
10006a93:	85 d2                	test   edx,edx
10006a95:	74 12                	je     0x10006aa9
10006a97:	33 d2                	xor    edx,edx
10006a99:	83 c3 02             	add    ebx,0x2
10006a9c:	8a 14 3e             	mov    dl,BYTE PTR [esi+edi*1]
10006a9f:	46                   	inc    esi
10006aa0:	66 8b 54 50 28       	mov    dx,WORD PTR [eax+edx*2+0x28]
10006aa5:	66 89 53 fe          	mov    WORD PTR [ebx-0x2],dx
10006aa9:	83 39 10             	cmp    DWORD PTR [ecx],0x10
10006aac:	75 3e                	jne    0x10006aec
10006aae:	85 ed                	test   ebp,ebp
10006ab0:	75 3a                	jne    0x10006aec
10006ab2:	66 0f b6 4c 3e 03    	movzx  cx,BYTE PTR [esi+edi*1+0x3]
10006ab8:	8b 44 24 10          	mov    eax,DWORD PTR [esp+0x10]
10006abc:	55                   	push   ebp
10006abd:	66 0f b6 14 3e       	movzx  dx,BYTE PTR [esi+edi*1]
10006ac2:	50                   	push   eax
10006ac3:	51                   	push   ecx
10006ac4:	66 0f b6 44 3e 01    	movzx  ax,BYTE PTR [esi+edi*1+0x1]
10006aca:	66 0f b6 4c 3e 02    	movzx  cx,BYTE PTR [esi+edi*1+0x2]
10006ad0:	52                   	push   edx
10006ad1:	50                   	push   eax
10006ad2:	51                   	push   ecx
10006ad3:	e8 c2 a6 ff ff       	call   0x1000119a
10006ad8:	8b 4c 24 44          	mov    ecx,DWORD PTR [esp+0x44]
10006adc:	66 89 03             	mov    WORD PTR [ebx],ax
10006adf:	8b 44 24 50          	mov    eax,DWORD PTR [esp+0x50]
10006ae3:	83 c4 18             	add    esp,0x18
10006ae6:	83 c3 02             	add    ebx,0x2
10006ae9:	83 c6 04             	add    esi,0x4
10006aec:	83 39 20             	cmp    DWORD PTR [ecx],0x20
10006aef:	75 37                	jne    0x10006b28
10006af1:	85 ed                	test   ebp,ebp
10006af3:	74 33                	je     0x10006b28
10006af5:	33 d2                	xor    edx,edx
10006af7:	8b 44 24 18          	mov    eax,DWORD PTR [esp+0x18]
10006afb:	8a 14 3e             	mov    dl,BYTE PTR [esi+edi*1]
10006afe:	33 c9                	xor    ecx,ecx
10006b00:	83 c0 04             	add    eax,0x4
10006b03:	8a 6c 95 02          	mov    ch,BYTE PTR [ebp+edx*4+0x2]
10006b07:	8d 6c 95 00          	lea    ebp,[ebp+edx*4+0x0]
10006b0b:	33 d2                	xor    edx,edx
10006b0d:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
10006b11:	8a 4d 01             	mov    cl,BYTE PTR [ebp+0x1]
10006b14:	8a 55 00             	mov    dl,BYTE PTR [ebp+0x0]
10006b17:	c1 e1 08             	shl    ecx,0x8
10006b1a:	0b ca                	or     ecx,edx
10006b1c:	46                   	inc    esi
10006b1d:	89 48 fc             	mov    DWORD PTR [eax-0x4],ecx
10006b20:	8b 4c 24 2c          	mov    ecx,DWORD PTR [esp+0x2c]
10006b24:	8b 44 24 38          	mov    eax,DWORD PTR [esp+0x38]
10006b28:	8b 54 24 1c          	mov    edx,DWORD PTR [esp+0x1c]
10006b2c:	8b 68 18             	mov    ebp,DWORD PTR [eax+0x18]
10006b2f:	42                   	inc    edx
10006b30:	3b d5                	cmp    edx,ebp
10006b32:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
10006b36:	0f 82 d6 fe ff ff    	jb     0x10006a12
10006b3c:	8b 5c 24 24          	mov    ebx,DWORD PTR [esp+0x24]
10006b40:	8b 4c 24 20          	mov    ecx,DWORD PTR [esp+0x20]
10006b44:	8b 6c 24 3c          	mov    ebp,DWORD PTR [esp+0x3c]
10006b48:	8b 50 1c             	mov    edx,DWORD PTR [eax+0x1c]
10006b4b:	41                   	inc    ecx
10006b4c:	03 dd                	add    ebx,ebp
10006b4e:	3b ca                	cmp    ecx,edx
10006b50:	89 4c 24 20          	mov    DWORD PTR [esp+0x20],ecx
10006b54:	89 5c 24 24          	mov    DWORD PTR [esp+0x24],ebx
10006b58:	0f 82 88 fe ff ff    	jb     0x100069e6
10006b5e:	5f                   	pop    edi
10006b5f:	5d                   	pop    ebp
10006b60:	5b                   	pop    ebx
10006b61:	5e                   	pop    esi
10006b62:	83 c4 18             	add    esp,0x18
10006b65:	c3                   	ret
10006b66:	90                   	nop
10006b67:	90                   	nop
10006b68:	90                   	nop
10006b69:	90                   	nop
10006b6a:	90                   	nop
10006b6b:	90                   	nop
10006b6c:	90                   	nop
10006b6d:	90                   	nop
10006b6e:	90                   	nop
10006b6f:	90                   	nop
10006b70:	cc                   	int3
10006b71:	cc                   	int3
10006b72:	cc                   	int3
10006b73:	cc                   	int3
10006b74:	cc                   	int3
10006b75:	cc                   	int3
10006b76:	cc                   	int3
10006b77:	cc                   	int3
10006b78:	cc                   	int3
10006b79:	cc                   	int3
10006b7a:	cc                   	int3
10006b7b:	cc                   	int3
10006b7c:	cc                   	int3
10006b7d:	cc                   	int3
10006b7e:	cc                   	int3
10006b7f:	cc                   	int3
10006b80:	cc                   	int3
10006b81:	cc                   	int3
10006b82:	cc                   	int3
10006b83:	cc                   	int3
10006b84:	cc                   	int3
10006b85:	cc                   	int3
10006b86:	cc                   	int3
10006b87:	cc                   	int3
10006b88:	cc                   	int3
10006b89:	cc                   	int3
10006b8a:	cc                   	int3
10006b8b:	cc                   	int3
10006b8c:	cc                   	int3
10006b8d:	cc                   	int3
10006b8e:	cc                   	int3
10006b8f:	cc                   	int3
10006b90:	cc                   	int3
10006b91:	cc                   	int3
10006b92:	cc                   	int3
10006b93:	cc                   	int3
10006b94:	cc                   	int3
10006b95:	cc                   	int3
10006b96:	cc                   	int3
10006b97:	cc                   	int3
10006b98:	cc                   	int3
10006b99:	cc                   	int3
10006b9a:	cc                   	int3
10006b9b:	cc                   	int3
10006b9c:	cc                   	int3
10006b9d:	cc                   	int3
10006b9e:	cc                   	int3
10006b9f:	cc                   	int3
10006ba0:	cc                   	int3
10006ba1:	cc                   	int3
10006ba2:	cc                   	int3
10006ba3:	cc                   	int3
10006ba4:	cc                   	int3
10006ba5:	cc                   	int3
10006ba6:	cc                   	int3
10006ba7:	cc                   	int3
10006ba8:	cc                   	int3
10006ba9:	cc                   	int3
10006baa:	cc                   	int3
10006bab:	cc                   	int3
10006bac:	cc                   	int3
10006bad:	cc                   	int3
10006bae:	cc                   	int3
10006baf:	cc                   	int3
10006bb0:	cc                   	int3
10006bb1:	cc                   	int3
10006bb2:	cc                   	int3
10006bb3:	cc                   	int3
10006bb4:	cc                   	int3
10006bb5:	cc                   	int3
10006bb6:	cc                   	int3
10006bb7:	cc                   	int3
10006bb8:	cc                   	int3
10006bb9:	cc                   	int3
10006bba:	cc                   	int3
10006bbb:	cc                   	int3
10006bbc:	cc                   	int3
10006bbd:	cc                   	int3
10006bbe:	cc                   	int3
10006bbf:	cc                   	int3
10006bc0:	cc                   	int3
10006bc1:	cc                   	int3
10006bc2:	cc                   	int3
10006bc3:	cc                   	int3
10006bc4:	cc                   	int3
10006bc5:	cc                   	int3
10006bc6:	cc                   	int3
10006bc7:	cc                   	int3
10006bc8:	cc                   	int3
10006bc9:	cc                   	int3
10006bca:	cc                   	int3
10006bcb:	cc                   	int3
10006bcc:	cc                   	int3
10006bcd:	cc                   	int3
10006bce:	cc                   	int3
10006bcf:	cc                   	int3
10006bd0:	cc                   	int3
10006bd1:	cc                   	int3
10006bd2:	cc                   	int3
10006bd3:	cc                   	int3
10006bd4:	cc                   	int3
10006bd5:	cc                   	int3
10006bd6:	cc                   	int3
10006bd7:	cc                   	int3
10006bd8:	cc                   	int3
10006bd9:	cc                   	int3
10006bda:	cc                   	int3
10006bdb:	cc                   	int3
10006bdc:	cc                   	int3
10006bdd:	cc                   	int3
10006bde:	cc                   	int3
10006bdf:	cc                   	int3
