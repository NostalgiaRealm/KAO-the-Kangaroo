0044b1e9 cmp byte ptr [esp + 0x13], bl
0044b1ed je 0x44b1f4
0044b1ef call 0x402f40 ; thunk => 0x44e140
0044b1f4 cmp dword ptr [0x632cb4], ebx
0044b1fa jne 0x44b513
0044b200 cmp dword ptr [0x63552c], ebx
0044b206 je 0x44b247
0044b208 cmp dword ptr [0x5581a8], ebx
0044b20e je 0x44b247
0044b210 call 0x401843 ; thunk => 0x448b80
0044b215 mov eax, dword ptr [0x557d3c]
0044b21a xor edx, edx
0044b21c inc eax
0044b21d div dword ptr [0x4dfb60]
0044b223 test edx, edx
0044b225 jne 0x44b562
0044b22b call 0x402937 ; thunk => 0x448d60
0044b230 push ebp
0044b231 push ebp
0044b232 call 0x40187a ; thunk => 0x449690
0044b237 add esp, 8
0044b23a xor eax, eax
0044b23c pop edi
0044b23d pop esi
0044b23e pop ebp
0044b23f pop ebx
0044b240 add esp, 0x40c
0044b246 ret 
0044b247 call 0x4025b8 ; thunk => 0x494d70
0044b24c cmp dword ptr [0x557d3c], ebx
0044b252 jne 0x44b268
0044b254 cmp dword ptr [0x5581a8], ebx
0044b25a je 0x44b263
0044b25c call 0x401843 ; thunk => 0x448b80
0044b261 jmp 0x44b268
0044b263 call 0x402f59 ; thunk => 0x4485b0
0044b268 call 0x402937 ; thunk => 0x448d60
0044b26d mov ecx, dword ptr [0x4d2d50]
0044b273 mov dword ptr [esp + 0x18], ebx
0044b277 mov dword ptr [esp + 0x14], ecx
0044b27b mov eax, dword ptr [0x557d3c]
0044b280 fild qword ptr [esp + 0x14]
0044b284 inc eax
0044b285 mov dword ptr [0x557d3c], eax
0044b28a fdivr qword ptr [0x4c7710]
0044b290 fadd qword ptr [0x557d30]
0044b296 fst qword ptr [0x557d00]
0044b29c fld qword ptr [0x4c7070]
0044b2a2 call 0x4b314a
0044b2a7 fstp qword ptr [0x557d30]
0044b2ad xor ebp, ebp
0044b2af xor edi, edi
0044b2b1 call 0x402e96 ; thunk => 0x4a4cb0
0044b2b6 mov ecx, dword ptr [0x557d3c]
0044b2bc mov esi, eax
0044b2be sub esi, ecx
0044b2c0 cmp esi, ebx
0044b2c2 jle 0x44b2b1
0044b2c4 add ebp, esi
0044b2c6 dec esi
0044b2c7 mov dword ptr [esp + 0x14], ebp
