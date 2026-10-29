0045c630 mov eax, dword ptr [0x563d24]
0045c635 push ebx
0045c636 xor edx, edx
0045c638 push esi
0045c639 lea ebx, [eax + 1]
0045c63c push edi
0045c63d mov eax, ebx
0045c63f div dword ptr [0x55b2d0]
0045c645 mov dword ptr [0x563d24], edx
0045c64b lea eax, [edx + edx*2]
0045c64e shl eax, 3
0045c651 sub eax, edx
0045c653 lea ecx, [eax + eax*2]
0045c656 lea edx, [edx + ecx*8]
0045c659 lea eax, [edx*4 + 0x55b2d8]
0045c660 mov dword ptr [0x563d20], eax
0045c665 fld dword ptr [eax + 0x8a0]
0045c66b fmul qword ptr [0x4c7690]
0045c671 call 0x4b3040
0045c676 push eax
0045c677 call dword ptr [0x5ccd64]
0045c67d push eax
0045c67e call dword ptr [0x5ccd5c]
0045c684 push eax
0045c685 call dword ptr [0x5ccd58]
0045c68b push eax
0045c68c call 0x40307b ; thunk => 0x495230
0045c691 mov eax, dword ptr [0x563d20]
0045c696 mov edi, 0x57fe00
0045c69b mov ecx, dword ptr [eax + 0x808]
0045c6a1 mov dword ptr [0x5a95a8], ecx
0045c6a7 mov ecx, dword ptr [eax + 0x808]
0045c6ad imul ecx, ecx, 0x8c
0045c6b3 mov esi, dword ptr [eax + 0x804]
0045c6b9 mov edx, ecx
0045c6bb shr ecx, 2
0045c6be rep movsd dword ptr es:[edi], dword ptr [esi]
0045c6c0 mov ecx, edx
0045c6c2 and ecx, 3
0045c6c5 rep movsb byte ptr es:[edi], byte ptr [esi]
0045c6c7 lea esi, [eax + 0x80c]
0045c6cd mov ecx, 0x21
0045c6d2 mov edi, 0x635728
0045c6d7 add eax, 0x890
0045c6dc rep movsd dword ptr es:[edi], dword ptr [esi]
0045c6de push eax
0045c6df call 0x4025d6 ; thunk => 0x429eb0
0045c6e4 mov edx, dword ptr [0x55b2d0]
0045c6ea add esp, 0x14
0045c6ed cmp ebx, edx
0045c6ef sbb eax, eax
0045c6f1 pop edi
0045c6f2 pop esi
0045c6f3 inc eax
0045c6f4 pop ebx
0045c6f5 ret 
