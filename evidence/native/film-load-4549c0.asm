004549c0 mov eax, dword ptr [0x559c9c]
004549c5 sub esp, 0x834
004549cb push ebx
004549cc push ebp
004549cd xor ebp, ebp
004549cf push esi
004549d0 cmp eax, ebp
004549d2 push edi
004549d3 mov eax, 0x4cfb58
004549d8 jne 0x4549df
004549da mov eax, 0x4cfb54
004549df push eax
004549e0 mov eax, dword ptr [esp + 0x84c]
004549e7 push eax
004549e8 lea ecx, [esp + 0x4c]
004549ec push 0x4d59ec
004549f1 push ecx
004549f2 call 0x4b364e
004549f7 push 0x4d5814
004549fc push 0x429
00454a01 lea edx, [esp + 0x5c]
00454a05 push 1
00454a07 push edx
00454a08 call 0x401a5a ; thunk => 0x49ac00
00454a0d mov ebx, eax
00454a0f mov ecx, 0x21
00454a14 xor eax, eax
00454a16 mov edi, 0x635728
00454a1b push 0x4d5814
00454a20 push 0x430
00454a25 rep stosd dword ptr es:[edi], eax
00454a27 push ebx
00454a28 lea eax, [esp + 0x68]
00454a2c push 8
00454a2e push eax
00454a2f mov dword ptr [esp + 0x44], ebx
00454a33 call 0x402a54 ; thunk => 0x49a830
00454a38 lea edx, [esp + 0x70]
00454a3c mov ecx, 0x4d59e4
00454a41 add esp, 0x34
00454a44 mov eax, dword ptr [edx]
00454a46 mov edx, dword ptr [ecx]
00454a48 cmp eax, edx
00454a4a je 0x454a5e
00454a4c lea ecx, [esp + 0x44]
00454a50 push ecx
00454a51 push 0x4d59c0
00454a56 call 0x4021e4 ; thunk => 0x42ec60
00454a5b add esp, 8
00454a5e mov eax, dword ptr [esp + 0x40]
00454a62 cmp eax, 0x46
00454a65 je 0x454a7a
00454a67 lea edx, [esp + 0x44]
00454a6b push eax
00454a6c push edx
00454a6d push 0x4d59a0
00454a72 call 0x4021e4 ; thunk => 0x42ec60
00454a77 add esp, 0xc
00454a7a push 0x4d5814
00454a7f push 0x3d3
00454a84 push ebx
00454a85 lea eax, [esp + 0x20]
00454a89 push 8
00454a8b push eax
00454a8c call 0x402a54 ; thunk => 0x49a830
00454a91 push 4
00454a93 lea ecx, [esp + 0x2c]
00454a97 push 0x4d5998
00454a9c push ecx
00454a9d call 0x4b4650
00454aa2 add esp, 0x20
00454aa5 test eax, eax
00454aa7 je 0x454abb
00454aa9 lea edx, [esp + 0x44]
00454aad push edx
00454aae push 0x4d5974
00454ab3 call 0x4021e4 ; thunk => 0x42ec60
00454ab8 add esp, 8
00454abb mov eax, dword ptr [esp + 0x18]
00454abf push 0x4d5814
00454ac4 mov dword ptr [0x63572c], eax
00454ac9 push 0x3d8
00454ace lea eax, [eax + eax*8]
00454ad1 shl eax, 2
00454ad4 push eax
00454ad5 call 0x4016db ; thunk => 0x49a540
00454ada mov dword ptr [0x635728], eax
00454adf mov eax, dword ptr [0x63572c]
00454ae4 add esp, 0xc
00454ae7 cmp eax, ebp
00454ae9 mov dword ptr [esp + 0x30], ebp
00454aed jbe 0x454c9c
00454af3 mov ecx, dword ptr [0x635728]
00454af9 push 0x4d5814
00454afe push 0x3dd
00454b03 push ebx
00454b04 lea edx, [esp + 0x2c]
00454b08 push 0x10
00454b0a push edx
00454b0b lea edi, [ecx + ebp]
00454b0e call 0x402a54 ; thunk => 0x49a830
00454b13 mov al, byte ptr [esp + 0x41]
00454b17 add esp, 0x14
00454b1a cmp al, 3
00454b1c jb 0x454b30
00454b1e lea eax, [esp + 0x44]
00454b22 push eax
00454b23 push 0x4d5958
00454b28 call 0x4021e4 ; thunk => 0x42ec60
00454b2d add esp, 8
00454b30 mov cx, word ptr [esp + 0x28]
00454b35 mov esi, 0x4d5950
00454b3a mov word ptr [edi + 8], cx
00454b3e mov dx, word ptr [esp + 0x2a]
00454b43 mov word ptr [edi + 0xa], dx
00454b47 mov al, byte ptr [esp + 0x2c]
00454b4b mov byte ptr [edi + 0xc], al
00454b4e mov cl, byte ptr [esp + 0x2d]
00454b52 mov byte ptr [edi + 0xd], cl
00454b55 mov bl, byte ptr [esp + 0x2d]
00454b59 mov cl, byte ptr [edi + 0xe]
00454b5c cmp bl, 1
00454b5f sete al
00454b62 xor al, cl
00454b64 and al, 1
00454b66 xor al, cl
00454b68 mov byte ptr [edi + 0xe], al
00454b6b mov dl, byte ptr [esp + 0x2d]
00454b6f cmp dl, 2
00454b72 sete dl
00454b75 and dl, 1
00454b78 and al, 0xfd
00454b7a shl dl, 1
00454b7c or dl, al
00454b7e lea eax, [esp + 0x20]
00454b82 mov byte ptr [edi + 0xe], dl
00454b85 mov bl, byte ptr [eax]
00454b87 mov cl, bl
00454b89 cmp bl, byte ptr [esi]
00454b8b jne 0x454ba9
00454b8d test cl, cl
00454b8f je 0x454ba5
00454b91 mov bl, byte ptr [eax + 1]
00454b94 mov cl, bl
00454b96 cmp bl, byte ptr [esi + 1]
00454b99 jne 0x454ba9
00454b9b add eax, 2
00454b9e add esi, 2
00454ba1 test cl, cl
00454ba3 jne 0x454b85
00454ba5 xor eax, eax
00454ba7 jmp 0x454bae
00454ba9 sbb eax, eax
00454bab sbb eax, -1
00454bae test eax, eax
00454bb0 je 0x454c60
00454bb6 mov esi, 0x4d5948
00454bbb lea eax, [esp + 0x20]
00454bbf mov bl, byte ptr [eax]
00454bc1 mov cl, bl
00454bc3 cmp bl, byte ptr [esi]
00454bc5 jne 0x454be3
00454bc7 test cl, cl
00454bc9 je 0x454bdf
00454bcb mov bl, byte ptr [eax + 1]
00454bce mov cl, bl
00454bd0 cmp bl, byte ptr [esi + 1]
00454bd3 jne 0x454be3
00454bd5 add eax, 2
00454bd8 add esi, 2
00454bdb test cl, cl
00454bdd jne 0x454bbf
00454bdf xor eax, eax
00454be1 jmp 0x454be8
00454be3 sbb eax, eax
00454be5 sbb eax, -1
00454be8 test eax, eax
00454bea je 0x454c60
00454bec mov esi, 0x4d5940
00454bf1 lea eax, [esp + 0x20]
00454bf5 mov bl, byte ptr [eax]
00454bf7 mov cl, bl
00454bf9 cmp bl, byte ptr [esi]
00454bfb jne 0x454c19
00454bfd test cl, cl
00454bff je 0x454c15
00454c01 mov bl, byte ptr [eax + 1]
00454c04 mov cl, bl
00454c06 cmp bl, byte ptr [esi + 1]
00454c09 jne 0x454c19
00454c0b add eax, 2
00454c0e add esi, 2
00454c11 test cl, cl
00454c13 jne 0x454bf5
00454c15 xor eax, eax
00454c17 jmp 0x454c1e
00454c19 sbb eax, eax
00454c1b sbb eax, -1
00454c1e test eax, eax
00454c20 je 0x454c60
00454c22 mov esi, 0x4d5938
00454c27 lea eax, [esp + 0x20]
00454c2b mov bl, byte ptr [eax]
00454c2d mov cl, bl
00454c2f cmp bl, byte ptr [esi]
00454c31 jne 0x454c4f
00454c33 test cl, cl
00454c35 je 0x454c4b
00454c37 mov bl, byte ptr [eax + 1]
00454c3a mov cl, bl
00454c3c cmp bl, byte ptr [esi + 1]
00454c3f jne 0x454c4f
00454c41 add eax, 2
00454c44 add esi, 2
00454c47 test cl, cl
00454c49 jne 0x454c2b
00454c4b xor eax, eax
00454c4d jmp 0x454c54
00454c4f sbb eax, eax
00454c51 sbb eax, -1
00454c54 test eax, eax
00454c56 mov dword ptr [esp + 0x34], 0
00454c5e jne 0x454c68
00454c60 mov dword ptr [esp + 0x34], 1
00454c68 and dl, 0xfb
00454c6b push 8
00454c6d mov byte ptr [edi + 0xe], dl
00454c70 lea edx, [esp + 0x24]
00454c74 push edx
00454c75 push edi
00454c76 call 0x4b3b50
00454c7b mov eax, dword ptr [esp + 0x3c]
00454c7f mov ecx, dword ptr [0x63572c]
00454c85 mov ebx, dword ptr [esp + 0x1c]
00454c89 add esp, 0xc
00454c8c inc eax
00454c8d add ebp, 0x24
00454c90 cmp eax, ecx
00454c92 mov dword ptr [esp + 0x30], eax
00454c96 jb 0x454af3
00454c9c push 0x4d5814
00454ca1 push 0x3f1
00454ca6 push ebx
00454ca7 lea eax, [esp + 0x20]
00454cab push 8
00454cad push eax
00454cae call 0x402a54 ; thunk => 0x49a830
00454cb3 lea edx, [esp + 0x28]
00454cb7 mov ecx, 0x4d5930
00454cbc add esp, 0x14
00454cbf mov eax, dword ptr [edx]
00454cc1 mov edx, dword ptr [ecx]
00454cc3 cmp eax, edx
00454cc5 je 0x454cd9
00454cc7 lea ecx, [esp + 0x44]
00454ccb push ecx
00454ccc push 0x4d58fc
00454cd1 call 0x4021e4 ; thunk => 0x42ec60
00454cd6 add esp, 8
00454cd9 mov eax, dword ptr [esp + 0x18]
00454cdd push 0x4d5814
00454ce2 mov dword ptr [0x6357a8], eax
00454ce7 push 0x3f6
00454cec shl eax, 4
00454cef push eax
00454cf0 call 0x4016db ; thunk => 0x49a540
00454cf5 mov dword ptr [0x6357a4], eax
00454cfa mov eax, dword ptr [0x6357a8]
00454cff add esp, 0xc
00454d02 xor edi, edi
00454d04 test eax, eax
00454d06 jbe 0x454d41
00454d08 xor ebp, ebp
00454d0a mov edx, dword ptr [0x6357a4]
00454d10 push 0x4d5814
00454d15 push 0x3fa
00454d1a push ebx
00454d1b lea esi, [edx + ebp]
00454d1e push 0xc
00454d20 push esi
00454d21 call 0x402a54 ; thunk => 0x49a830
00454d26 push 1
00454d28 push esi
00454d29 call 0x4029e6 ; thunk => 0x49e5c0
00454d2e add esp, 0x1c
00454d31 mov dword ptr [esi + 0xc], eax
00454d34 mov eax, dword ptr [0x6357a8]
00454d39 inc edi
00454d3a add ebp, 0x10
00454d3d cmp edi, eax
00454d3f jb 0x454d0a
00454d41 mov eax, dword ptr [0x63572c]
00454d46 xor ebp, ebp
00454d48 cmp eax, ebp
00454d4a mov dword ptr [esp + 0x10], ebp
00454d4e jbe 0x454e7f
00454d54 mov eax, dword ptr [0x635728]
00454d59 push 8
00454d5b lea ecx, [esp + 0x18]
00454d5f lea esi, [eax + ebp]
00454d62 push esi
00454d63 push ecx
00454d64 lea edi, [esi + 0x18]
00454d67 mov dword ptr [edi], 0
00454d6d call 0x4b3b50
00454d72 mov byte ptr [esp + 0x28], 0
00454d77 mov dl, byte ptr [esi + 0xe]
00454d7a and dl, 0xf7
00454d7d add esp, 0xc
00454d80 mov al, dl
00454d82 mov byte ptr [esi + 0xe], dl
00454d85 test al, 2
00454d87 je 0x454dab
00454d89 lea edx, [esp + 0x14]
00454d8d mov byte ptr [esi + 0xc], 0
00454d91 push edx
00454d92 call 0x401159 ; thunk => 0x494050
00454d97 push eax
00454d98 mov dword ptr [esi + 0x14], eax
00454d9b call 0x401253 ; thunk => 0x494020
00454da0 add esp, 8
00454da3 mov dword ptr [esi + 0x10], eax
