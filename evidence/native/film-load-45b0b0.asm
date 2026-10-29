0045b0b0 push -1
0045b0b2 push 0x4c52b6
0045b0b7 mov eax, dword ptr fs:[0]
0045b0bd push eax
0045b0be mov dword ptr fs:[0], esp
0045b0c5 sub esp, 0x41c
0045b0cb mov eax, dword ptr [esp + 0x42c]
0045b0d2 push ebx
0045b0d3 push esi
0045b0d4 push edi
0045b0d5 push eax
0045b0d6 lea ecx, [esp + 0x2c]
0045b0da push 0x4da480
0045b0df push ecx
0045b0e0 call 0x4b364e
0045b0e5 xor ebx, ebx
0045b0e7 add esp, 0xc
0045b0ea mov dword ptr [esp + 0xc], ebx
0045b0ee mov dword ptr [esp + 0x10], ebx
0045b0f2 mov dword ptr [esp + 0x14], ebx
0045b0f6 mov dword ptr [esp + 0x18], ebx
0045b0fa mov dword ptr [esp + 0x1c], ebx
0045b0fe mov dword ptr [esp + 0x20], ebx
0045b102 mov dword ptr [esp + 0x24], ebx
0045b106 push 1
0045b108 push 1
0045b10a push 1
0045b10c lea edx, [esp + 0x34]
0045b110 push 1
0045b112 push edx
0045b113 lea ecx, [esp + 0x20]
0045b117 mov dword ptr [esp + 0x444], 1
0045b122 call 0x402e46 ; thunk => 0x4737d0
0045b127 lea eax, [esp + 0xc]
0045b12b push eax
0045b12c call 0x45b770
0045b131 add esp, 4
0045b134 lea ecx, [esp + 0xc]
0045b138 call 0x401717 ; thunk => 0x473bd0
0045b13d mov ecx, dword ptr [0x55ad2c]
0045b143 push 0x55b1bc
0045b148 push ecx
0045b149 push 0x55ad4c
0045b14e call 0x45b2d0
0045b153 mov edx, dword ptr [0x55acec]
0045b159 push 0x55ad04
0045b15e push edx
0045b15f push 0x55b08c
0045b164 mov dword ptr [0x55b084], eax
0045b169 call 0x45b2d0
0045b16e mov ecx, dword ptr [0x55ad10]
0045b174 mov dword ptr [0x55b080], eax
0045b179 xor eax, eax
0045b17b cmp ecx, ebx
0045b17d push ebx
0045b17e push ebx
0045b17f setne al
0045b182 push eax
0045b183 push 0x4da478
0045b188 push 0x55ae68
0045b18d call 0x4018b6 ; thunk => 0x453440
0045b192 add esp, 0x2c
0045b195 mov dword ptr [0x55ae54], eax
0045b19a mov esi, 0x5f200c
0045b19f mov edi, esi
0045b1a1 or ecx, 0xffffffff
0045b1a4 xor eax, eax
0045b1a6 repne scasb al, byte ptr es:[edi]
0045b1a8 not ecx
0045b1aa dec ecx
0045b1ab je 0x45b1d5
0045b1ad push 0x4cd6e0
0045b1b2 push esi
0045b1b3 call 0x4c0f20
0045b1b8 add esp, 8
0045b1bb test eax, eax
0045b1bd je 0x45b1d5
0045b1bf push ebx
0045b1c0 push ebx
0045b1c1 push ebx
0045b1c2 push 0x4da46c
0045b1c7 push esi
0045b1c8 call 0x4018b6 ; thunk => 0x453440
0045b1cd add esp, 0x14
0045b1d0 mov dword ptr [esi - 4], eax
0045b1d3 jmp 0x45b1d8
0045b1d5 mov dword ptr [esi - 4], ebx
0045b1d8 add esi, 0x1d4
0045b1de cmp esi, 0x5f2eac
0045b1e4 jl 0x45b19f
0045b1e6 mov ecx, dword ptr [0x4da468]
0045b1ec push ecx
0045b1ed call 0x40141a ; thunk => 0x45d210
0045b1f2 add esp, 4
0045b1f5 lea ecx, [esp + 0xc]
