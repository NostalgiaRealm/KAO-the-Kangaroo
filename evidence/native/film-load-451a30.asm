00451a30 sub esp, 0x24
00451a33 push ebx
00451a34 push esi
00451a35 push edi
00451a36 call 0x4017b7 ; thunk => 0x451940
00451a3b mov edi, dword ptr [esp + 0x3c]
00451a3f test edi, edi
00451a41 mov edx, edi
00451a43 jne 0x451a4a
00451a45 mov edx, 0x4d4e38
00451a4a mov esi, dword ptr [esp + 0x34]
00451a4e test esi, esi
00451a50 mov ecx, esi
00451a52 jne 0x451a59
00451a54 mov ecx, 0x4d4e38
00451a59 mov ebx, dword ptr [esp + 0x38]
00451a5d test ebx, ebx
00451a5f mov eax, ebx
00451a61 jne 0x451a68
00451a63 mov eax, 0x4d4e38
00451a68 push edx
00451a69 push ecx
00451a6a push eax
00451a6b push 0x4d4e14
00451a70 call 0x40191a ; thunk => 0x42ebd0
00451a75 push esi
00451a76 call 0x4028e7 ; thunk => 0x451ed0
00451a7b add esp, 0x14
00451a7e test edi, edi
00451a80 je 0x451a8b
00451a82 push edi
00451a83 call 0x403143 ; thunk => 0x4a4310
00451a88 add esp, 4
00451a8b test ebx, ebx
00451a8d je 0x451aa1
00451a8f lea eax, [esp + 0xc]
00451a93 push ebx
00451a94 push eax
00451a95 call 0x401b31 ; thunk => 0x434880
00451a9a add esp, 8
00451a9d lea esi, [esp + 0xc]
00451aa1 mov ecx, 8
00451aa6 xor eax, eax
00451aa8 mov edi, 0x55a888
00451aad push 0x20
00451aaf rep stosd dword ptr es:[edi], eax
00451ab1 push esi
00451ab2 push 0x55a888
00451ab7 stosb byte ptr es:[edi], al
00451ab8 call 0x4b3b50
00451abd push 0
00451abf call dword ptr [0x5ccd9c]
00451ac5 call 0x401d34 ; thunk => 0x4a4700
00451aca call 0x402801 ; thunk => 0x448490
00451acf call 0x4027d9 ; thunk => 0x453d60
00451ad4 call 0x40263f ; thunk => 0x493ef0
00451ad9 push esi
00451ada call 0x4018cf ; thunk => 0x45b0b0
00451adf add esp, 0x14
00451ae2 call 0x401d7a ; thunk => 0x461220
00451ae7 call 0x401e83 ; thunk => 0x419260
00451aec mov edi, esi
00451aee or ecx, 0xffffffff
00451af1 xor eax, eax
00451af3 repne scasb al, byte ptr es:[edi]
00451af5 not ecx
00451af7 dec ecx
00451af8 cmp ecx, 0x20
00451afb jbe 0x451b0b
00451afd push esi
00451afe push 0x4d4df4
00451b03 call 0x4021e4 ; thunk => 0x42ec60
00451b08 add esp, 8
00451b0b push esi
00451b0c call 0x4031ca ; thunk => 0x4549c0
00451b11 call 0x40254f ; thunk => 0x4a2ac0
00451b16 push esi
00451b17 call 0x402c1b ; thunk => 0x40e460
00451b1c call 0x401aeb ; thunk => 0x475a20
00451b21 push esi
00451b22 call 0x4013a2 ; thunk => 0x475260
00451b27 call 0x4022d4 ; thunk => 0x4a4680
00451b2c push esi
00451b2d call 0x402a36 ; thunk => 0x4936d0
00451b32 mov ecx, dword ptr [0x635110]
00451b38 push ecx
00451b39 push esi
00451b3a call 0x401316 ; thunk => 0x442ea0
00451b3f mov eax, dword ptr [0x55a0c8]
00451b44 add esp, 0x18
00451b47 test eax, eax
00451b49 je 0x451b50
00451b4b call 0x401f87 ; thunk => 0x457860
00451b50 call 0x4027de ; thunk => 0x4441a0
00451b55 call 0x401910 ; thunk => 0x410560
00451b5a call 0x402ed7 ; thunk => 0x49ffc0
00451b5f call 0x402f9f ; thunk => 0x428ac0
00451b64 push 1
00451b66 push 0x4d4de4
00451b6b call 0x4029e6 ; thunk => 0x49e5c0
00451b70 push 1
00451b72 push 0x4d4dd4
00451b77 mov dword ptr [0x55a8ac], eax
00451b7c call 0x4029e6 ; thunk => 0x49e5c0
00451b81 mov dword ptr [0x55a8b0], eax
00451b86 call 0x402cc5 ; thunk => 0x447f50
00451b8b push 0
00451b8d mov dword ptr [0x55a8b4], 1
00451b97 call 0x402d15 ; thunk => 0x453f40
00451b9c mov eax, dword ptr [0x55a0c8]
00451ba1 add esp, 0x14
00451ba4 test eax, eax
00451ba6 je 0x451bc8
00451ba8 push 5
00451baa push 0x4d3144
00451baf push esi
00451bb0 call 0x4c0fb0
00451bb5 add esp, 0xc
00451bb8 test eax, eax
00451bba je 0x451bc8
00451bbc push 0
00451bbe push 0x7d
00451bc0 call 0x402d42 ; thunk => 0x457ad0
00451bc5 add esp, 8
00451bc8 call 0x402f4a ; thunk => 0x460600
00451bcd call 0x402801 ; thunk => 0x448490
00451bd2 call 0x401780 ; thunk => 0x41bd90
00451bd7 mov edx, dword ptr [0x645224]
00451bdd mov ecx, 8
00451be2 xor eax, eax
00451be4 mov edi, 0x55a888
00451be9 rep stosd dword ptr es:[edi], eax
00451beb push 0x20
00451bed push esi
00451bee push 0x55a888
00451bf3 mov dword ptr [0x566b74], edx
00451bf9 mov dword ptr [0x4daad8], 1
00451c03 stosb byte ptr es:[edi], al
00451c04 call 0x4b3b50
00451c09 add esp, 0xc
00451c0c call 0x4014ba ; thunk => 0x443340
00451c11 pop edi
00451c12 pop esi
00451c13 test ebx, ebx
00451c15 pop ebx
00451c16 je 0x451c2b
00451c18 call 0x402dc9 ; thunk => 0x4349f0
00451c1d mov dword ptr [0x5581a8], 1
00451c27 add esp, 0x24
00451c2a ret 
00451c2b mov dword ptr [0x5581a8], 0
