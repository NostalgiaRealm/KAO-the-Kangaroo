0044a7f0 sub esp, 8
0044a7f3 push ebp
0044a7f4 mov ebp, dword ptr [0x64a808]
0044a7fa push esi
0044a7fb push edi
0044a7fc call ebp
0044a7fe xor esi, esi
0044a800 mov dword ptr [esp + 0xc], eax
0044a804 mov dword ptr [esp + 0x10], esi
0044a808 sub esp, 8
0044a80b fild qword ptr [esp + 0x14]
0044a80f fmul dword ptr [0x4c770c]
0044a815 fstp qword ptr [esp]
0044a818 push 0x4d314c
0044a81d call 0x40191a ; thunk => 0x42ebd0
0044a822 mov dword ptr [0x4d2d54], 1
0044a82c call 0x402473 ; thunk => 0x45d2e0
0044a831 call 0x4017b7 ; thunk => 0x451940
0044a836 push esi
0044a837 push -1
0044a839 push 1
0044a83b push esi
0044a83c push esi
0044a83d call 0x40168b ; thunk => 0x45a1c0
0044a842 mov dword ptr [0x557d40], esi
0044a848 mov dword ptr [0x4d2d54], 1
0044a852 call 0x402365 ; thunk => 0x49e3e0
0044a857 push 1
0044a859 mov dword ptr [0x557d60], esi
0044a85f mov dword ptr [0x557d64], esi
0044a865 mov dword ptr [0x557d68], esi
0044a86b mov dword ptr [0x557d6c], esi
0044a871 mov dword ptr [0x557d50], esi
0044a877 mov dword ptr [0x557d54], esi
0044a87d mov dword ptr [0x557d58], esi
0044a883 mov dword ptr [0x557d5c], esi
0044a889 mov dword ptr [0x557d70], esi
0044a88f mov dword ptr [0x557d74], esi
0044a895 call 0x40156e ; thunk => 0x49fdb0
0044a89a mov edi, dword ptr [esp + 0x3c]
0044a89e add esp, 0x24
0044a8a1 cmp edi, esi
0044a8a3 je 0x44a8c4
0044a8a5 push 5
0044a8a7 push 0x4d3144
0044a8ac push edi
0044a8ad call 0x4c0fb0
0044a8b2 add esp, 0xc
0044a8b5 test eax, eax
0044a8b7 jne 0x44a8c4
0044a8b9 push edi
0044a8ba call 0x401f55 ; thunk => 0x45c740
0044a8bf add esp, 4
0044a8c2 jmp 0x44a8d7
0044a8c4 mov eax, dword ptr [esp + 0x20]
0044a8c8 mov ecx, dword ptr [esp + 0x1c]
0044a8cc push eax
0044a8cd push ecx
0044a8ce push edi
0044a8cf call 0x401e3d ; thunk => 0x451a30
0044a8d4 add esp, 0xc
0044a8d7 call 0x402842 ; thunk => 0x49e3b0
0044a8dc mov eax, dword ptr [0x55ace8]
0044a8e1 mov dword ptr [0x557d30], 0
0044a8eb cmp eax, esi
0044a8ed mov dword ptr [0x557d34], 0
0044a8f7 je 0x44a964
0044a8f9 mov eax, dword ptr [0x557c88]
0044a8fe cmp eax, esi
0044a900 je 0x44a92d
0044a902 mov edx, dword ptr [0x557cd0]
0044a908 push 1
0044a90a push edx
0044a90b push 1
0044a90d push 0x402423
0044a912 push eax
0044a913 call 0x40168b ; thunk => 0x45a1c0
0044a918 mov eax, dword ptr [0x557d2c]
0044a91d add esp, 0x14
0044a920 mov dword ptr [0x557c88], esi
0044a926 mov dword ptr [0x6473cc], eax
0044a92b jmp 0x44a95a
0044a92d mov eax, dword ptr [0x5582f8]
0044a932 cmp eax, esi
0044a934 mov eax, 0x4d8f00
0044a939 jne 0x44a940
0044a93b mov eax, 0x4d5ff8
0044a940 push 1
0044a942 push -1
0044a944 push 1
0044a946 push 0x402423
0044a94b push eax
0044a94c call 0x40168b ; thunk => 0x45a1c0
0044a951 add esp, 0x14
0044a954 mov dword ptr [0x5582f8], esi
0044a95a mov dword ptr [0x557d40], 1
0044a964 call 0x402e8c ; thunk => 0x49bcb0
0044a969 mov dword ptr [0x5581b8], esi
0044a96f call 0x402b53 ; thunk => 0x45d2a0
0044a974 call 0x402edc ; thunk => 0x4a4c90
0044a979 mov dword ptr [0x557cf8], eax
0044a97e call 0x402aae ; thunk => 0x4a4e00
0044a983 mov dword ptr [0x557d3c], esi
0044a989 call ebp
0044a98b mov dword ptr [esp + 0xc], eax
0044a98f mov dword ptr [esp + 0x10], esi
0044a993 fild qword ptr [esp + 0xc]
0044a997 sub esp, 8
0044a99a fmul dword ptr [0x4c770c]
0044a9a0 fstp qword ptr [esp]
0044a9a3 push 0x4d314c
0044a9a8 call 0x40191a ; thunk => 0x42ebd0
0044a9ad add esp, 0xc
0044a9b0 pop edi
0044a9b1 pop esi
0044a9b2 pop ebp
0044a9b3 add esp, 8
0044a9b6 ret 
