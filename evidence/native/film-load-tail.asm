0044b345 test byte ptr [0x557d3c], 3
0044b34c jne 0x44b3c1
0044b34e cmp ecx, 3
0044b351 jne 0x44b381
0044b353 push 1
0044b355 mov dword ptr [0x557d38], ebx
0044b35b call 0x402978 ; thunk => 0x41bc60
0044b360 push ebx
0044b361 call 0x402d15 ; thunk => 0x453f40
0044b366 mov eax, dword ptr [0x55a0c8]
0044b36b add esp, 8
0044b36e cmp eax, ebx
0044b370 je 0x44b37d
0044b372 push ebx
0044b373 push 0x7d
0044b375 call 0x402d42 ; thunk => 0x457ad0
0044b37a add esp, 8
0044b37d xor esi, esi
0044b37f jmp 0x44b396
0044b381 cmp ecx, 4
0044b384 jne 0x44b396
0044b386 push 1
0044b388 mov dword ptr [0x557d38], ebx
0044b38e call 0x402b21 ; thunk => 0x41b9a0
0044b393 add esp, 4
0044b396 call 0x4023f6 ; thunk => 0x45c520
0044b39b test eax, eax
0044b39d je 0x44b3c1
0044b39f call 0x401e7e ; thunk => 0x429e40
0044b3a4 cmp eax, ebx
0044b3a6 je 0x44b402
0044b3a8 cmp eax, 0x7c
0044b3ab jne 0x44b3c1
0044b3ad call 0x401a50 ; thunk => 0x45d190
0044b3b2 test eax, eax
0044b3b4 je 0x44b3c1
0044b3b6 push ebx
0044b3b7 push 0x7c
0044b3b9 call 0x403099 ; thunk => 0x457b10
0044b3be add esp, 8
0044b3c1 cmp dword ptr [0x5581a8], ebx
0044b3c7 je 0x44b3d0
0044b3c9 call 0x401843 ; thunk => 0x448b80
0044b3ce jmp 0x44b3d5
0044b3d0 call 0x402f59 ; thunk => 0x4485b0
0044b3d5 inc edi
0044b3d6 cmp esi, ebx
0044b3d8 je 0x44b3e0
0044b3da inc dword ptr [0x557d3c]
0044b3e0 test byte ptr [0x557d3c], 3
0044b3e7 jne 0x44b3f6
0044b3e9 call 0x401816 ; thunk => 0x406540
0044b3ee cmp dword ptr [0x632cb4], ebx
0044b3f4 jne 0x44b40f
0044b3f6 mov edx, esi
0044b3f8 dec esi
0044b3f9 test edx, edx
0044b3fb jle 0x44b40f
0044b3fd jmp 0x44b2cb
0044b402 mov ecx, 0xf
0044b407 mov dword ptr [0x557d38], ecx
0044b40d jmp 0x44b415
0044b40f mov ecx, dword ptr [0x557d38]
0044b415 fild dword ptr [esp + 0x14]
0044b419 fcomp qword ptr [0x557d00]
0044b41f fnstsw ax
0044b421 test ah, 1
0044b424 je 0x44b4a2
0044b426 cmp ecx, ebx
0044b428 je 0x44b2b1
0044b42e cmp ecx, 3
0044b431 je 0x44b2b1
0044b437 cmp ecx, 4
0044b43a je 0x44b2b1
0044b440 cmp ecx, 0xf
0044b443 je 0x44b2b1
