00429eb0 mov eax, dword ptr [0x55b1b4]
00429eb5 test eax, eax
00429eb7 je 0x429ee0
00429eb9 mov eax, dword ptr [esp + 4]
00429ebd mov ecx, dword ptr [eax]
00429ebf mov dword ptr [0x5247f8], ecx
00429ec5 mov edx, dword ptr [eax + 4]
00429ec8 mov dword ptr [0x5247fc], edx
00429ece mov ecx, dword ptr [eax + 8]
00429ed1 mov dword ptr [0x524800], ecx
00429ed7 mov edx, dword ptr [eax + 0xc]
00429eda mov dword ptr [0x524804], edx
00429ee0 ret 
