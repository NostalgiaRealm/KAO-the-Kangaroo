
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/rdx6f.dll:     file format pei-i386


Disassembly of section .text:

10005cb0 <.text+0x4cb0>:
10005cb0:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]
10005cb4:	d8 64 24 04          	fsub   DWORD PTR [esp+0x4]
10005cb8:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
10005cbc:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
10005cc0:	a3 94 e9 0d 10       	mov    ds:0x100de994,eax
10005cc5:	89 0d 68 e4 01 10    	mov    DWORD PTR ds:0x1001e468,ecx
10005ccb:	d8 3d 8c 80 01 10    	fdivr  DWORD PTR ds:0x1001808c
10005cd1:	d9 1d 90 e9 0d 10    	fstp   DWORD PTR ds:0x100de990
10005cd7:	c3                   	ret
10005cd8:	90                   	nop
10005cd9:	90                   	nop
10005cda:	90                   	nop
10005cdb:	90                   	nop
10005cdc:	90                   	nop
10005cdd:	90                   	nop
10005cde:	90                   	nop
10005cdf:	90                   	nop
10005ce0:	cc                   	int3
10005ce1:	cc                   	int3
10005ce2:	cc                   	int3
10005ce3:	cc                   	int3
10005ce4:	cc                   	int3
10005ce5:	cc                   	int3
10005ce6:	cc                   	int3
10005ce7:	cc                   	int3
10005ce8:	cc                   	int3
10005ce9:	cc                   	int3
10005cea:	cc                   	int3
10005ceb:	cc                   	int3
10005cec:	cc                   	int3
10005ced:	cc                   	int3
10005cee:	cc                   	int3
10005cef:	cc                   	int3
10005cf0:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]
10005cf4:	8b 0d 6c e4 01 10    	mov    ecx,DWORD PTR ds:0x1001e46c
10005cfa:	3b c8                	cmp    ecx,eax
10005cfc:	74 14                	je     0x10005d12
10005cfe:	8b 0d 48 ed 0b 10    	mov    ecx,DWORD PTR ds:0x100bed48
10005d04:	a3 6c e4 01 10       	mov    ds:0x1001e46c,eax
10005d09:	50                   	push   eax
10005d0a:	6a 22                	push   0x22
10005d0c:	8b 11                	mov    edx,DWORD PTR [ecx]
10005d0e:	51                   	push   ecx
10005d0f:	ff 52 58             	call   DWORD PTR [edx+0x58]
10005d12:	c3                   	ret
