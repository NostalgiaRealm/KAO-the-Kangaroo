00428ac0 mov eax, dword ptr [0x55b1b4]
00428ac5 sub esp, 0x400
00428acb test eax, eax
00428acd je 0x428b35
00428acf mov eax, dword ptr [0x55ace8]
00428ad4 test eax, eax
00428ad6 je 0x428b05
00428ad8 mov eax, dword ptr [0x559c9c]
00428add test eax, eax
00428adf mov eax, 0x4cfb58
00428ae4 jne 0x428aeb
00428ae6 mov eax, 0x4cfb54
00428aeb push eax
00428aec push 0x55a888
00428af1 lea eax, [esp + 8]
00428af5 push 0x4cfb38
00428afa push eax
00428afb call 0x4b364e
00428b00 add esp, 0x10
00428b03 jmp 0x428b1c
00428b05 push 0x55a888
00428b0a lea ecx, [esp + 4]
00428b0e push 0x4cfb20
00428b13 push ecx
00428b14 call 0x4b364e
00428b19 add esp, 0xc
00428b1c lea edx, [esp]
00428b20 push edx
