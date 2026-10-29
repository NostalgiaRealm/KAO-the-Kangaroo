004a4c90 call dword ptr [0x64b088]
004a4c96 shr eax, 3
004a4c99 ret 
004a4c9a nop 
004a4c9b nop 
004a4c9c nop 
004a4c9d nop 
004a4c9e nop 
004a4c9f nop 
004a4ca0 int3 
004a4ca1 int3 
004a4ca2 int3 
004a4ca3 int3 
004a4ca4 int3 
004a4ca5 int3 
004a4ca6 int3 
004a4ca7 int3 
004a4ca8 int3 
004a4ca9 int3 
004a4caa int3 
004a4cab int3 
004a4cac int3 
004a4cad int3 
004a4cae int3 
004a4caf int3 
004a4cb0 mov eax, dword ptr [0x628bd4]
004a4cb5 test eax, eax
004a4cb7 je 0x4a4cbf
004a4cb9 mov eax, dword ptr [0x628bc4]
004a4cbe ret 
004a4cbf mov eax, dword ptr [0x628bd0]
004a4cc4 test eax, eax
004a4cc6 je 0x4a4cce
004a4cc8 mov eax, dword ptr [0x628bc8]
004a4ccd ret 
004a4cce call dword ptr [0x64b088]
004a4cd4 mov ecx, dword ptr [0x628bcc]
004a4cda shr eax, 3
004a4cdd sub eax, ecx
004a4cdf ret 
004a4ce0 int3 
004a4ce1 int3 
004a4ce2 int3 
004a4ce3 int3 
004a4ce4 int3 
004a4ce5 int3 
004a4ce6 int3 
004a4ce7 int3 
004a4ce8 int3 
004a4ce9 int3 
004a4cea int3 
004a4ceb int3 
004a4cec int3 
004a4ced int3 
004a4cee int3 
004a4cef int3 
004a4cf0 mov eax, dword ptr [0x628bd0]
004a4cf5 test eax, eax
004a4cf7 je 0x4a4d03
004a4cf9 mov eax, dword ptr [esp + 4]
004a4cfd mov dword ptr [0x628bc8], eax
004a4d02 ret 
004a4d03 call dword ptr [0x64b088]
004a4d09 mov ecx, dword ptr [esp + 4]
004a4d0d shr eax, 3
004a4d10 sub eax, ecx
004a4d12 mov dword ptr [0x628bcc], eax
004a4d17 ret 
