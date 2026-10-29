00475260 push -1
00475262 push 0x4c541b
00475267 mov eax, dword ptr fs:[0]
0047526d push eax
0047526e mov dword ptr fs:[0], esp
00475275 sub esp, 0x504
0047527b mov eax, dword ptr [esp + 0x514]
00475282 push ebp
00475283 push eax
00475284 lea ecx, [esp + 0x24]
00475288 xor ebp, ebp
0047528a push 0x4ddf08
0047528f push ecx
00475290 mov dword ptr [0x5a95a8], ebp
00475296 call 0x4b364e
0047529b add esp, 0xc
0047529e lea edx, [esp + 0x20]
004752a2 lea ecx, [esp + 8]
004752a6 push 1
004752a8 push ebp
004752a9 push edx
004752aa call 0x4016bd ; thunk => 0x4a4870
004752af lea eax, [esp + 0x108]
004752b6 push 0x400
004752bb push eax
004752bc lea ecx, [esp + 0x10]
