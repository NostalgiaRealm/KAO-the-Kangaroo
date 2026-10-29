00443340 mov eax, dword ptr [0x4d2d48]
00443345 push esi
00443346 push edi
00443347 xor edi, edi
00443349 test al, 1
0044334b mov dword ptr [0x5581f0], edi
00443351 je 0x443357
00443353 xor esi, esi
00443355 jmp 0x443379
00443357 test al, 2
00443359 je 0x443362
0044335b mov esi, 1
00443360 jmp 0x443379
00443362 test al, 4
00443364 je 0x44336d
00443366 mov esi, 2
0044336b jmp 0x443379
0044336d and al, 8
0044336f neg al
00443371 sbb eax, eax
00443373 and eax, 4
00443376 dec eax
00443377 mov esi, eax
00443379 mov eax, dword ptr [0x54c070]
0044337e cmp eax, edi
00443380 je 0x4433a4
00443382 push 0x4d2998
00443387 push eax
00443388 call 0x4b4122
0044338d mov eax, dword ptr [0x54c070]
00443392 add esp, 8
00443395 push esi
00443396 push 0x4d297c
0044339b push eax
0044339c call 0x4b4122
004433a1 add esp, 0xc
004433a4 push 0x4d2944
004433a9 call 0x40191a ; thunk => 0x42ebd0
004433ae add esp, 4
004433b1 call 0x401b18 ; thunk => 0x499190
004433b6 mov ecx, dword ptr [0x54c060]
004433bc cmp ecx, edi
004433be jle 0x4433cd
004433c0 mov eax, 0x5435b4
004433c5 mov dword ptr [eax], edi
004433c7 add eax, 8
004433ca dec ecx
004433cb jne 0x4433c5
004433cd mov dword ptr [0x5495c8], edi
004433d3 mov dword ptr [0x5431a8], edi
004433d9 mov dword ptr [0x5455b0], 1
004433e3 mov dword ptr [0x54c064], edi
004433e9 mov dword ptr [0x5495c4], edi
004433ef call 0x402801 ; thunk => 0x448490
004433f4 mov ecx, dword ptr [0x55ad08]
004433fa mov edx, dword ptr [0x55ae60]
00443400 mov eax, dword ptr [0x55ad30]
00443405 mov dword ptr [0x55acf8], ecx
0044340b mov ecx, dword ptr [0x55ad48]
00443411 mov dword ptr [0x55ace4], edx
00443417 mov edx, dword ptr [0x55b06c]
0044341d mov dword ptr [0x55b1cc], eax
00443422 mov eax, dword ptr [0x55b070]
00443427 mov dword ptr [0x55b1c8], ecx
0044342d mov dword ptr [0x55ad18], edx
00443433 mov dword ptr [0x55ad1c], eax
00443438 mov dword ptr [0x4d0c7c], 1
00443442 call 0x4028f6 ; thunk => 0x475b10
00443447 call 0x40114a ; thunk => 0x49e9d0
0044344c call 0x403210 ; thunk => 0x4a85b0
00443451 call 0x403080 ; thunk => 0x475bd0
00443456 call 0x401a0a ; thunk => 0x41be00
0044345b call 0x40155a ; thunk => 0x43d1a0
00443460 push 1
00443462 call 0x4013bb ; thunk => 0x49ffa0
00443467 call 0x402a4f ; thunk => 0x4a85d0
0044346c call 0x40277a ; thunk => 0x4a8710
00443471 call 0x402d0b ; thunk => 0x4a8780
00443476 call 0x4026d0 ; thunk => 0x4a87c0
0044347b call 0x4031f2 ; thunk => 0x4a8810
00443480 call 0x4014c4 ; thunk => 0x41b220
00443485 call 0x402478 ; thunk => 0x40e5f0
0044348a mov dword ptr [0x4daad0], 0x64
00443494 call 0x402f4a ; thunk => 0x460600
00443499 call 0x401f91 ; thunk => 0x428c20
0044349e mov ecx, dword ptr [0x5495d4]
004434a4 push 0x4d2940
004434a9 push ecx
004434aa push 0x5455b4
004434af call 0x402e1e ; thunk => 0x4429a0
004434b4 push edi
