0044b0ab cmp dword ptr [0x557d38], 0xf
0044b0b2 jne 0x44b12f
0044b0b4 mov dword ptr [0x557d38], ebx
0044b0ba call 0x4025c7 ; thunk => 0x45d1e0
0044b0bf add dword ptr [0x557cf8], eax
0044b0c5 call 0x402437 ; thunk => 0x45c630
0044b0ca test eax, eax
0044b0cc je 0x44b116
0044b0ce call 0x401686 ; thunk => 0x45d1c0
0044b0d3 push 0xc
0044b0d5 push 0x4d3178
0044b0da push 0x55a888
0044b0df mov dword ptr [0x5581ac], ebx
0044b0e5 call 0x4b4650
0044b0ea add esp, 0xc
0044b0ed test eax, eax
0044b0ef jne 0x44b109
0044b0f1 push ebx
0044b0f2 call 0x4029dc ; thunk => 0x4b1a70
0044b0f7 add esp, 4
0044b0fa mov dword ptr [0x557d38], 0xe
0044b104 jmp 0x44b1e9
0044b109 pop edi
0044b10a mov eax, ebp
0044b10c pop esi
0044b10d pop ebp
0044b10e pop ebx
0044b10f add esp, 0x40c
0044b115 ret 
0044b116 call 0x4014ba ; thunk => 0x443340
0044b11b call 0x402edc ; thunk => 0x4a4c90
0044b120 sub eax, dword ptr [0x557cf8]
0044b126 push eax
0044b127 call 0x4028dd ; thunk => 0x4a4cf0
0044b12c add esp, 4
