0045c740 push -1
0045c742 mov eax, dword ptr fs:[0]
0045c748 push 0x4c52e6
0045c74d push eax
0045c74e mov eax, 0x1488
0045c753 mov dword ptr fs:[0], esp
0045c75a call 0x4b3b20
0045c75f push ebx
0045c760 push ebp
0045c761 push esi
0045c762 mov esi, dword ptr [esp + 0x14a4]
0045c769 push edi
0045c76a push esi
0045c76b xor ebx, ebx
0045c76d push 0x4daa74
0045c772 push 0x4d52ec
0045c777 mov dword ptr [0x563d28], ebx
0045c77d mov dword ptr [0x563d1c], esi
0045c783 call 0x4b364e
0045c788 add esp, 0xc
0045c78b lea eax, [esp + 0xc98]
0045c792 mov dword ptr [0x55b2d0], ebx
0045c798 push esi
0045c799 push 0x4daa5c
0045c79e push eax
0045c79f call 0x4b364e
0045c7a4 add esp, 0xc
0045c7a7 lea ecx, [esp + 0xc98]
0045c7ae push 1
0045c7b0 push ebx
0045c7b1 push ecx
0045c7b2 lea ecx, [esp + 0x34]
0045c7b6 call 0x4016bd ; thunk => 0x4a4870
0045c7bb lea edx, [esp + 0x98]
0045c7c2 xor ebp, ebp
0045c7c4 push 0x400
0045c7c9 push edx
0045c7ca lea ecx, [esp + 0x30]
0045c7ce mov dword ptr [esp + 0x14a8], ebx
0045c7d5 mov dword ptr [esp + 0x18], ebp
0045c7d9 call 0x402da6 ; thunk => 0x4a4b30
0045c7de test al, al
0045c7e0 je 0x45cbf8
0045c7e6 jmp 0x45c7ea
0045c7e8 xor ebx, ebx
0045c7ea cmp dword ptr [0x55b2d0], 0x10
0045c7f1 jb 0x45c805
0045c7f3 lea eax, [esp + 0x28]
0045c7f7 push 0x4daa40
0045c7fc push eax
0045c7fd call 0x402667 ; thunk => 0x4a4a50
0045c802 add esp, 8
0045c805 lea ecx, [esp + 0x98]
0045c80c push 0x20
0045c80e push ecx
0045c80f call 0x4b4010
0045c814 mov esi, eax
0045c816 add esp, 8
0045c819 cmp esi, ebx
0045c81b jne 0x45c82f
0045c81d lea edx, [esp + 0x28]
0045c821 push 0x4daa2c
0045c826 push edx
0045c827 call 0x402667 ; thunk => 0x4a4a50
0045c82c add esp, 8
0045c82f mov byte ptr [esi], 0
0045c832 inc esi
0045c833 xor eax, eax
0045c835 mov al, byte ptr [esi]
0045c837 push eax
0045c838 call 0x4b3395
0045c83d add esp, 4
0045c840 test eax, eax
0045c842 je 0x45c856
0045c844 inc esi
0045c845 xor ecx, ecx
0045c847 mov cl, byte ptr [esi]
0045c849 push ecx
0045c84a call 0x4b3395
0045c84f add esp, 4
0045c852 test eax, eax
0045c854 jne 0x45c844
0045c856 push esi
0045c857 call 0x4b4710
0045c85c fcom qword ptr [0x4c7460]
0045c862 add esp, 4
0045c865 fnstsw ax
0045c867 test ah, 1
0045c86a je 0x45c880
0045c86c fstp st(0)
0045c86e mov dword ptr [esp + 0x1c], 0
0045c876 mov dword ptr [esp + 0x20], 0x40240000
0045c87e jmp 0x45c8a5
0045c880 fcom qword ptr [0x4c77a0]
0045c886 fnstsw ax
0045c888 test ah, 0x41
0045c88b jne 0x45c8a1
0045c88d fstp st(0)
0045c88f mov dword ptr [esp + 0x1c], 0
0045c897 mov dword ptr [esp + 0x20], 0x4065e000
0045c89f jmp 0x45c8a5
0045c8a1 fstp qword ptr [esp + 0x1c]
0045c8a5 mov ecx, dword ptr [0x55b2d0]
0045c8ab mov edx, dword ptr [0x563d1c]
0045c8b1 mov esi, edx
0045c8b3 lea eax, [ecx + ecx*2]
0045c8b6 mov dword ptr [esp + 0x24], esi
0045c8ba shl eax, 3
0045c8bd sub eax, ecx
0045c8bf lea eax, [eax + eax*2]
0045c8c2 lea ecx, [ecx + eax*8]
0045c8c5 lea eax, [esp + 0x98]
0045c8cc push eax
0045c8cd push edx
0045c8ce lea ebx, [ecx*4 + 0x55b2d8]
0045c8d5 lea ecx, [esp + 0x60]
0045c8d9 push 0x4d30fc
0045c8de push ecx
0045c8df call 0x4b364e
0045c8e4 add esp, 0x10
0045c8e7 cmp ebx, 0x55b2d8
0045c8ed jne 0x45c902
0045c8ef push 0
0045c8f1 lea edx, [esp + 0x5c]
0045c8f5 push 0
0045c8f7 push edx
0045c8f8 call 0x401e3d ; thunk => 0x451a30
0045c8fd add esp, 0xc
0045c900 jmp 0x45c92d
0045c902 lea eax, [esp + 0x58]
0045c906 push eax
0045c907 push 0x55a888
0045c90c call 0x4b364e
0045c911 lea ecx, [esp + 0x60]
0045c915 push ecx
0045c916 call 0x4031ca ; thunk => 0x4549c0
0045c91b call 0x402f9f ; thunk => 0x428ac0
0045c920 lea edx, [esp + 0x64]
0045c924 push edx
0045c925 call 0x4013a2 ; thunk => 0x475260
0045c92a add esp, 0x10
0045c92d fld qword ptr [esp + 0x1c]
0045c931 lea eax, [esp + 0x98]
0045c938 lea ecx, [esp + 0x1098]
0045c93f fstp dword ptr [ebx + 0x8a0]
0045c945 push eax
0045c946 push esi
0045c947 push 0x4daa10
0045c94c push ecx
0045c94d mov dword ptr [ebx + 0x800], 0
0045c957 call 0x4b364e
0045c95c add esp, 0x10
0045c95f lea edx, [esp + 0x1098]
0045c966 lea ecx, [esp + 0x40]
0045c96a push 1
0045c96c push 0
0045c96e push edx
0045c96f call 0x4016bd ; thunk => 0x4a4870
0045c974 lea eax, [esp + 0x898]
0045c97b push 0x400
0045c980 push eax
0045c981 lea ecx, [esp + 0x48]
0045c985 mov byte ptr [esp + 0x14a8], 1
0045c98d call 0x402da6 ; thunk => 0x4a4b30
0045c992 test al, al
0045c994 je 0x45cb06
0045c99a cmp dword ptr [ebx + 0x800], 0x200
0045c9a4 jb 0x45c9b8
0045c9a6 lea ecx, [esp + 0x40]
0045c9aa push 0x4da9f8
0045c9af push ecx
0045c9b0 call 0x402667 ; thunk => 0x4a4a50
0045c9b5 add esp, 8
0045c9b8 mov edx, dword ptr [ebx + 0x800]
0045c9be push 0x4da9c8
0045c9c3 push 0x47
0045c9c5 push 0xe8
0045c9ca lea ebp, [ebx + edx*4]
0045c9cd call 0x403157 ; thunk => 0x49a380
0045c9d2 mov dword ptr [ebp], eax
0045c9d5 lea eax, [esp + 0x8a4]
0045c9dc push 0x3a
0045c9de push eax
0045c9df call 0x4b4010
0045c9e4 mov esi, eax
0045c9e6 add esp, 0x14
0045c9e9 test esi, esi
0045c9eb jne 0x45c9ff
0045c9ed lea ecx, [esp + 0x40]
0045c9f1 push 0x4da9b8
0045c9f6 push ecx
0045c9f7 call 0x402667 ; thunk => 0x4a4a50
0045c9fc add esp, 8
0045c9ff mov byte ptr [esi], 0
0045ca02 inc esi
0045ca03 push esi
0045ca04 call 0x402838 ; thunk => 0x42ef00
0045ca09 mov edi, eax
0045ca0b or ecx, 0xffffffff
0045ca0e xor eax, eax
0045ca10 repne scasb al, byte ptr es:[edi]
0045ca12 not ecx
0045ca14 sub edi, ecx
0045ca16 lea eax, [esp + 0x89c]
0045ca1d mov edx, ecx
0045ca1f mov esi, edi
0045ca21 mov edi, dword ptr [ebp]
0045ca24 push eax
0045ca25 shr ecx, 2
0045ca28 rep movsd dword ptr es:[edi], dword ptr [esi]
0045ca2a mov ecx, edx
0045ca2c and ecx, 3
0045ca2f rep movsb byte ptr es:[edi], byte ptr [esi]
0045ca31 call 0x402838 ; thunk => 0x42ef00
0045ca36 mov esi, dword ptr [esp + 0x2c]
0045ca3a add esp, 8
0045ca3d lea ecx, [esp + 0x98]
0045ca44 lea edx, [esp + 0x498]
0045ca4b push eax
0045ca4c push ecx
0045ca4d push esi
0045ca4e push 0x4da9a0
0045ca53 push edx
0045ca54 call 0x4b364e
0045ca59 mov ecx, dword ptr [ebp]
0045ca5c push 0
0045ca5e lea eax, [esp + 0x4b0]
0045ca65 push 0
0045ca67 add ecx, 0x20
0045ca6a push eax
0045ca6b push ecx
0045ca6c call 0x4028b5 ; thunk => 0x40fb60
0045ca71 mov edx, dword ptr [ebp]
0045ca74 add esp, 0x24
0045ca77 lea eax, [esp + 0x498]
0045ca7e push edx
0045ca7f push esi
0045ca80 push 0x4da988
0045ca85 push eax
0045ca86 call 0x4b364e
0045ca8b mov ecx, dword ptr [ebp]
0045ca8e movsx edx, byte ptr [ecx]
0045ca91 push edx
0045ca92 call 0x4b4765
0045ca97 xor ecx, ecx
0045ca99 cmp eax, 0x6b
0045ca9c sete cl
0045ca9f mov eax, ecx
0045caa1 mov ecx, dword ptr [ebp]
0045caa4 xor edx, edx
0045caa6 push 1
0045caa8 test eax, eax
0045caaa setne dl
0045caad push 0
0045caaf lea eax, [esp + 0x4b4]
0045cab6 push edx
0045cab7 push eax
0045cab8 push ecx
0045cab9 call 0x4018b6 ; thunk => 0x453440
0045cabe mov edx, dword ptr [ebp]
0045cac1 push eax
0045cac2 mov dword ptr [edx + 0xe0], eax
0045cac8 mov eax, dword ptr [ebp]
0045cacb add eax, 0x20
0045cace push eax
0045cacf call 0x402ffe ; thunk => 0x415af0
0045cad4 mov edi, dword ptr [ebx + 0x800]
0045cada add esp, 0x30
0045cadd lea ecx, [esp + 0x898]
0045cae4 inc edi
0045cae5 push 0x400
0045caea push ecx
0045caeb mov dword ptr [ebx + 0x800], edi
0045caf1 lea ecx, [esp + 0x48]
0045caf5 call 0x402da6 ; thunk => 0x4a4b30
0045cafa test al, al
0045cafc jne 0x45c99a
0045cb02 mov ebp, dword ptr [esp + 0x10]
0045cb06 mov edx, dword ptr [0x5a95a8]
0045cb0c push 0x4da9c8
0045cb11 mov dword ptr [ebx + 0x808], edx
0045cb17 mov eax, dword ptr [0x5a95a8]
0045cb1c imul eax, eax, 0x8c
0045cb22 push 0x5c
0045cb24 push eax
0045cb25 push 0x57fe00
0045cb2a call 0x40119f ; thunk => 0x49a450
0045cb2f lea edi, [ebx + 0x80c]
0045cb35 mov ecx, 0x21
0045cb3a mov esi, 0x635728
0045cb3f mov dword ptr [ebx + 0x804], eax
0045cb45 rep movsd dword ptr es:[edi], dword ptr [esi]
0045cb47 mov ecx, 0x21
0045cb4c xor eax, eax
0045cb4e mov edi, 0x635728
0045cb53 rep stosd dword ptr es:[edi], eax
0045cb55 lea ecx, [ebx + 0x890]
0045cb5b push ecx
0045cb5c call 0x402707 ; thunk => 0x429f00
0045cb61 xor esi, esi
0045cb63 add esp, 0x14
0045cb66 mov dword ptr [0x5a95a8], esi
0045cb6c mov ebx, dword ptr [ebx + 0x894]
0045cb72 lea ecx, [esp + 0x40]
0045cb76 mov byte ptr [esp + 0x14a0], 0
0045cb7e call 0x4021ee ; thunk => 0x4a4a00
0045cb83 lea edx, [ebp*8]
0045cb8a mov dword ptr [esp + 0x18], esi
0045cb8e mov dword ptr [esp + 0x14], edx
0045cb92 mov eax, dword ptr [0x55b2d0]
0045cb97 fild qword ptr [esp + 0x14]
0045cb9b mov ecx, dword ptr [esp + 0x14a8]
0045cba2 sub esp, 8
0045cba5 fmul dword ptr [0x4c779c]
0045cbab fstp qword ptr [esp]
0045cbae push ebx
0045cbaf push eax
0045cbb0 push ecx
0045cbb1 push 0x4da948
0045cbb6 call 0x40191a ; thunk => 0x42ebd0
0045cbbb add esp, 0x18
0045cbbe add ebp, ebx
0045cbc0 mov ebx, dword ptr [0x55b2d0]
0045cbc6 lea edx, [esp + 0x98]
0045cbcd inc ebx
0045cbce push 0x400
0045cbd3 push edx
0045cbd4 lea ecx, [esp + 0x30]
0045cbd8 mov dword ptr [esp + 0x18], ebp
0045cbdc mov dword ptr [0x55b2d0], ebx
0045cbe2 call 0x402da6 ; thunk => 0x4a4b30
0045cbe7 test al, al
0045cbe9 jne 0x45c7e8
0045cbef mov esi, dword ptr [esp + 0x14a8]
0045cbf6 xor ebx, ebx
0045cbf8 lea eax, [ebp*8]
0045cbff mov dword ptr [esp + 0x18], ebx
0045cc03 mov dword ptr [esp + 0x14], eax
0045cc07 sub esp, 8
0045cc0a fild qword ptr [esp + 0x1c]
0045cc0e fmul dword ptr [0x4c779c]
0045cc14 fstp qword ptr [esp]
0045cc17 push ebp
0045cc18 push esi
0045cc19 push 0x4da910
0045cc1e call 0x40191a ; thunk => 0x42ebd0
0045cc23 mov edi, 0x4da8f4
0045cc28 or ecx, 0xffffffff
0045cc2b xor eax, eax
0045cc2d add esp, 0x14
0045cc30 repne scasb al, byte ptr es:[edi]
0045cc32 not ecx
0045cc34 sub edi, ecx
0045cc36 mov eax, dword ptr [0x55b2d0]
0045cc3b mov edx, ecx
0045cc3d mov esi, edi
0045cc3f mov edi, 0x4d52ec
0045cc44 shr ecx, 2
0045cc47 rep movsd dword ptr es:[edi], dword ptr [esi]
0045cc49 mov ecx, edx
0045cc4b and ecx, 3
0045cc4e cmp eax, ebx
0045cc50 rep movsb byte ptr es:[edi], byte ptr [esi]
0045cc52 jne 0x45cc69
0045cc54 lea eax, [esp + 0xc98]
0045cc5b push eax
0045cc5c push 0x4da8d4
0045cc61 call 0x4021e4 ; thunk => 0x42ec60
0045cc66 add esp, 8
0045cc69 fld dword ptr [0x55bb78]
0045cc6f fmul qword ptr [0x4c7690]
0045cc75 mov dword ptr [0x563d18], 1
0045cc7f mov dword ptr [0x563d1c], ebx
0045cc85 mov dword ptr [0x563d24], ebx
0045cc8b mov dword ptr [0x563d20], 0x55b2d8
0045cc95 call 0x4b3040
0045cc9a push eax
0045cc9b call dword ptr [0x5ccd64]
0045cca1 push eax
0045cca2 call dword ptr [0x5ccd5c]
0045cca8 push eax
0045cca9 call dword ptr [0x5ccd58]
0045ccaf push eax
0045ccb0 call 0x40307b ; thunk => 0x495230
0045ccb5 mov eax, dword ptr [0x563d20]
0045ccba mov edi, 0x57fe00
0045ccbf mov ecx, dword ptr [eax + 0x808]
0045ccc5 mov dword ptr [0x5a95a8], ecx
0045cccb mov ecx, dword ptr [eax + 0x808]
0045ccd1 imul ecx, ecx, 0x8c
0045ccd7 mov esi, dword ptr [eax + 0x804]
0045ccdd mov edx, ecx
0045ccdf shr ecx, 2
0045cce2 rep movsd dword ptr es:[edi], dword ptr [esi]
0045cce4 mov ecx, edx
0045cce6 and ecx, 3
0045cce9 rep movsb byte ptr es:[edi], byte ptr [esi]
0045cceb lea esi, [eax + 0x80c]
0045ccf1 mov ecx, 0x21
0045ccf6 mov edi, 0x635728
0045ccfb add eax, 0x890
0045cd00 rep movsd dword ptr es:[edi], dword ptr [esi]
0045cd02 push eax
0045cd03 call 0x4025d6 ; thunk => 0x429eb0
0045cd08 add esp, 0x14
0045cd0b lea ecx, [esp + 0x28]
0045cd0f mov dword ptr [esp + 0x14a0], 0xffffffff
0045cd1a call 0x4021ee ; thunk => 0x4a4a00
0045cd1f mov ecx, dword ptr [esp + 0x1498]
0045cd26 pop edi
0045cd27 pop esi
0045cd28 pop ebp
0045cd29 pop ebx
0045cd2a mov dword ptr fs:[0], ecx
0045cd31 add esp, 0x1494
0045cd37 ret 
