
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

004a5be0 <.text+0xa4be0>:
  4a5be0:	83 ec 60             	sub    esp,0x60
  4a5be3:	8b 44 24 64          	mov    eax,DWORD PTR [esp+0x64]
  4a5be7:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  4a5bea:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4a5bed:	d9 00                	fld    DWORD PTR [eax]
  4a5bef:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5bf5:	d8 c9                	fmul   st,st(1)
  4a5bf7:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5bfd:	d8 cb                	fmul   st,st(3)
  4a5bff:	de c1                	faddp  st(1),st
  4a5c01:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5c07:	d8 cc                	fmul   st,st(4)
  4a5c09:	de c1                	faddp  st(1),st
  4a5c0b:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5c11:	d9 5c 24 00          	fstp   DWORD PTR [esp+0x0]
  4a5c15:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5c1b:	d8 c9                	fmul   st,st(1)
  4a5c1d:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5c23:	d8 cb                	fmul   st,st(3)
  4a5c25:	de c1                	faddp  st(1),st
  4a5c27:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5c2d:	d8 cc                	fmul   st,st(4)
  4a5c2f:	de c1                	faddp  st(1),st
  4a5c31:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5c37:	d9 5c 24 04          	fstp   DWORD PTR [esp+0x4]
  4a5c3b:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5c41:	d8 c9                	fmul   st,st(1)
  4a5c43:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5c49:	d8 cb                	fmul   st,st(3)
  4a5c4b:	de c1                	faddp  st(1),st
  4a5c4d:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5c53:	d8 cc                	fmul   st,st(4)
  4a5c55:	de c1                	faddp  st(1),st
  4a5c57:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5c5d:	d9 5c 24 08          	fstp   DWORD PTR [esp+0x8]
  4a5c61:	dd d8                	fstp   st(0)
  4a5c63:	dd d8                	fstp   st(0)
  4a5c65:	dd d8                	fstp   st(0)
  4a5c67:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4a5c6a:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4a5c6d:	d9 00                	fld    DWORD PTR [eax]
  4a5c6f:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5c75:	d8 c9                	fmul   st,st(1)
  4a5c77:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5c7d:	d8 cb                	fmul   st,st(3)
  4a5c7f:	de c1                	faddp  st(1),st
  4a5c81:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5c87:	d8 cc                	fmul   st,st(4)
  4a5c89:	de c1                	faddp  st(1),st
  4a5c8b:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5c91:	d9 5c 24 0c          	fstp   DWORD PTR [esp+0xc]
  4a5c95:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5c9b:	d8 c9                	fmul   st,st(1)
  4a5c9d:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5ca3:	d8 cb                	fmul   st,st(3)
  4a5ca5:	de c1                	faddp  st(1),st
  4a5ca7:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5cad:	d8 cc                	fmul   st,st(4)
  4a5caf:	de c1                	faddp  st(1),st
  4a5cb1:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5cb7:	d9 5c 24 10          	fstp   DWORD PTR [esp+0x10]
  4a5cbb:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5cc1:	d8 c9                	fmul   st,st(1)
  4a5cc3:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5cc9:	d8 cb                	fmul   st,st(3)
  4a5ccb:	de c1                	faddp  st(1),st
  4a5ccd:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5cd3:	d8 cc                	fmul   st,st(4)
  4a5cd5:	de c1                	faddp  st(1),st
  4a5cd7:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5cdd:	d9 5c 24 14          	fstp   DWORD PTR [esp+0x14]
  4a5ce1:	dd d8                	fstp   st(0)
  4a5ce3:	dd d8                	fstp   st(0)
  4a5ce5:	dd d8                	fstp   st(0)
  4a5ce7:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  4a5cea:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4a5ced:	d9 00                	fld    DWORD PTR [eax]
  4a5cef:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5cf5:	d8 c9                	fmul   st,st(1)
  4a5cf7:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5cfd:	d8 cb                	fmul   st,st(3)
  4a5cff:	de c1                	faddp  st(1),st
  4a5d01:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5d07:	d8 cc                	fmul   st,st(4)
  4a5d09:	de c1                	faddp  st(1),st
  4a5d0b:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5d11:	d9 5c 24 18          	fstp   DWORD PTR [esp+0x18]
  4a5d15:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5d1b:	d8 c9                	fmul   st,st(1)
  4a5d1d:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5d23:	d8 cb                	fmul   st,st(3)
  4a5d25:	de c1                	faddp  st(1),st
  4a5d27:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5d2d:	d8 cc                	fmul   st,st(4)
  4a5d2f:	de c1                	faddp  st(1),st
  4a5d31:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5d37:	d9 5c 24 1c          	fstp   DWORD PTR [esp+0x1c]
  4a5d3b:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5d41:	d8 c9                	fmul   st,st(1)
  4a5d43:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5d49:	d8 cb                	fmul   st,st(3)
  4a5d4b:	de c1                	faddp  st(1),st
  4a5d4d:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5d53:	d8 cc                	fmul   st,st(4)
  4a5d55:	de c1                	faddp  st(1),st
  4a5d57:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5d5d:	d9 5c 24 20          	fstp   DWORD PTR [esp+0x20]
  4a5d61:	dd d8                	fstp   st(0)
  4a5d63:	dd d8                	fstp   st(0)
  4a5d65:	dd d8                	fstp   st(0)
  4a5d67:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4a5d6a:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4a5d6d:	d9 00                	fld    DWORD PTR [eax]
  4a5d6f:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5d75:	d8 c9                	fmul   st,st(1)
  4a5d77:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5d7d:	d8 cb                	fmul   st,st(3)
  4a5d7f:	de c1                	faddp  st(1),st
  4a5d81:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5d87:	d8 cc                	fmul   st,st(4)
  4a5d89:	de c1                	faddp  st(1),st
  4a5d8b:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5d91:	d9 5c 24 24          	fstp   DWORD PTR [esp+0x24]
  4a5d95:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5d9b:	d8 c9                	fmul   st,st(1)
  4a5d9d:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5da3:	d8 cb                	fmul   st,st(3)
  4a5da5:	de c1                	faddp  st(1),st
  4a5da7:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5dad:	d8 cc                	fmul   st,st(4)
  4a5daf:	de c1                	faddp  st(1),st
  4a5db1:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5db7:	d9 5c 24 28          	fstp   DWORD PTR [esp+0x28]
  4a5dbb:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5dc1:	d8 c9                	fmul   st,st(1)
  4a5dc3:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5dc9:	d8 cb                	fmul   st,st(3)
  4a5dcb:	de c1                	faddp  st(1),st
  4a5dcd:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5dd3:	d8 cc                	fmul   st,st(4)
  4a5dd5:	de c1                	faddp  st(1),st
  4a5dd7:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5ddd:	d9 5c 24 2c          	fstp   DWORD PTR [esp+0x2c]
  4a5de1:	dd d8                	fstp   st(0)
  4a5de3:	dd d8                	fstp   st(0)
  4a5de5:	dd d8                	fstp   st(0)
  4a5de7:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  4a5dea:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4a5ded:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4a5df0:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5df6:	d8 c9                	fmul   st,st(1)
  4a5df8:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5dfe:	d8 cb                	fmul   st,st(3)
  4a5e00:	de c1                	faddp  st(1),st
  4a5e02:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5e08:	d8 cc                	fmul   st,st(4)
  4a5e0a:	de c1                	faddp  st(1),st
  4a5e0c:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5e12:	d9 5c 24 30          	fstp   DWORD PTR [esp+0x30]
  4a5e16:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5e1c:	d8 c9                	fmul   st,st(1)
  4a5e1e:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5e24:	d8 cb                	fmul   st,st(3)
  4a5e26:	de c1                	faddp  st(1),st
  4a5e28:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5e2e:	d8 cc                	fmul   st,st(4)
  4a5e30:	de c1                	faddp  st(1),st
  4a5e32:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5e38:	d9 5c 24 34          	fstp   DWORD PTR [esp+0x34]
  4a5e3c:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5e42:	d8 c9                	fmul   st,st(1)
  4a5e44:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5e4a:	d8 cb                	fmul   st,st(3)
  4a5e4c:	de c1                	faddp  st(1),st
  4a5e4e:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5e54:	d8 cc                	fmul   st,st(4)
  4a5e56:	de c1                	faddp  st(1),st
  4a5e58:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5e5e:	d9 5c 24 38          	fstp   DWORD PTR [esp+0x38]
  4a5e62:	dd d8                	fstp   st(0)
  4a5e64:	dd d8                	fstp   st(0)
  4a5e66:	dd d8                	fstp   st(0)
  4a5e68:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4a5e6b:	d9 40 04             	fld    DWORD PTR [eax+0x4]
  4a5e6e:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4a5e71:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5e77:	d8 c9                	fmul   st,st(1)
  4a5e79:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5e7f:	d8 cb                	fmul   st,st(3)
  4a5e81:	de c1                	faddp  st(1),st
  4a5e83:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5e89:	d8 cc                	fmul   st,st(4)
  4a5e8b:	de c1                	faddp  st(1),st
  4a5e8d:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5e93:	d9 5c 24 3c          	fstp   DWORD PTR [esp+0x3c]
  4a5e97:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5e9d:	d8 c9                	fmul   st,st(1)
  4a5e9f:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5ea5:	d8 cb                	fmul   st,st(3)
  4a5ea7:	de c1                	faddp  st(1),st
  4a5ea9:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5eaf:	d8 cc                	fmul   st,st(4)
  4a5eb1:	de c1                	faddp  st(1),st
  4a5eb3:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5eb9:	d9 5c 24 40          	fstp   DWORD PTR [esp+0x40]
  4a5ebd:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5ec3:	d8 c9                	fmul   st,st(1)
  4a5ec5:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5ecb:	d8 cb                	fmul   st,st(3)
  4a5ecd:	de c1                	faddp  st(1),st
  4a5ecf:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5ed5:	d8 cc                	fmul   st,st(4)
  4a5ed7:	de c1                	faddp  st(1),st
  4a5ed9:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5edf:	d9 5c 24 44          	fstp   DWORD PTR [esp+0x44]
  4a5ee3:	dd d8                	fstp   st(0)
  4a5ee5:	dd d8                	fstp   st(0)
  4a5ee7:	dd d8                	fstp   st(0)
  4a5ee9:	d9 40 08             	fld    DWORD PTR [eax+0x8]
  4a5eec:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4a5eef:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4a5ef2:	d9 05 28 d7 57 00    	fld    DWORD PTR ds:0x57d728
  4a5ef8:	d8 c9                	fmul   st,st(1)
  4a5efa:	d9 05 38 d7 57 00    	fld    DWORD PTR ds:0x57d738
  4a5f00:	d8 cb                	fmul   st,st(3)
  4a5f02:	de c1                	faddp  st(1),st
  4a5f04:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5f0a:	d8 cc                	fmul   st,st(4)
  4a5f0c:	de c1                	faddp  st(1),st
  4a5f0e:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5f14:	d9 5c 24 48          	fstp   DWORD PTR [esp+0x48]
  4a5f18:	d9 05 2c d7 57 00    	fld    DWORD PTR ds:0x57d72c
  4a5f1e:	d8 c9                	fmul   st,st(1)
  4a5f20:	d9 05 3c d7 57 00    	fld    DWORD PTR ds:0x57d73c
  4a5f26:	d8 cb                	fmul   st,st(3)
  4a5f28:	de c1                	faddp  st(1),st
  4a5f2a:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5f30:	d8 cc                	fmul   st,st(4)
  4a5f32:	de c1                	faddp  st(1),st
  4a5f34:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5f3a:	d9 5c 24 4c          	fstp   DWORD PTR [esp+0x4c]
  4a5f3e:	d9 05 30 d7 57 00    	fld    DWORD PTR ds:0x57d730
  4a5f44:	d8 c9                	fmul   st,st(1)
  4a5f46:	d9 05 40 d7 57 00    	fld    DWORD PTR ds:0x57d740
  4a5f4c:	d8 cb                	fmul   st,st(3)
  4a5f4e:	33 c9                	xor    ecx,ecx
  4a5f50:	8d 54 24 08          	lea    edx,[esp+0x8]
  4a5f54:	de c1                	faddp  st(1),st
  4a5f56:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5f5c:	d8 cc                	fmul   st,st(4)
  4a5f5e:	de c1                	faddp  st(1),st
  4a5f60:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5f66:	d9 5c 24 50          	fstp   DWORD PTR [esp+0x50]
  4a5f6a:	dd d8                	fstp   st(0)
  4a5f6c:	dd d8                	fstp   st(0)
  4a5f6e:	dd d8                	fstp   st(0)
  4a5f70:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  4a5f73:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  4a5f76:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  4a5f79:	d9 c0                	fld    st(0)
  4a5f7b:	d8 0d 28 d7 57 00    	fmul   DWORD PTR ds:0x57d728
  4a5f81:	d9 c2                	fld    st(2)
  4a5f83:	d8 0d 38 d7 57 00    	fmul   DWORD PTR ds:0x57d738
  4a5f89:	de c1                	faddp  st(1),st
  4a5f8b:	d9 05 48 d7 57 00    	fld    DWORD PTR ds:0x57d748
  4a5f91:	d8 cc                	fmul   st,st(4)
  4a5f93:	de c1                	faddp  st(1),st
  4a5f95:	d8 05 58 d7 57 00    	fadd   DWORD PTR ds:0x57d758
  4a5f9b:	d9 5c 24 54          	fstp   DWORD PTR [esp+0x54]
  4a5f9f:	d9 c1                	fld    st(1)
  4a5fa1:	d8 0d 3c d7 57 00    	fmul   DWORD PTR ds:0x57d73c
  4a5fa7:	d9 c1                	fld    st(1)
  4a5fa9:	d8 0d 2c d7 57 00    	fmul   DWORD PTR ds:0x57d72c
  4a5faf:	de c1                	faddp  st(1),st
  4a5fb1:	d9 05 4c d7 57 00    	fld    DWORD PTR ds:0x57d74c
  4a5fb7:	d8 cc                	fmul   st,st(4)
  4a5fb9:	de c1                	faddp  st(1),st
  4a5fbb:	d8 05 5c d7 57 00    	fadd   DWORD PTR ds:0x57d75c
  4a5fc1:	d9 5c 24 58          	fstp   DWORD PTR [esp+0x58]
  4a5fc5:	d9 c9                	fxch   st(1)
  4a5fc7:	d8 0d 40 d7 57 00    	fmul   DWORD PTR ds:0x57d740
  4a5fcd:	d9 c9                	fxch   st(1)
  4a5fcf:	d8 0d 30 d7 57 00    	fmul   DWORD PTR ds:0x57d730
  4a5fd5:	de c1                	faddp  st(1),st
  4a5fd7:	d9 05 50 d7 57 00    	fld    DWORD PTR ds:0x57d750
  4a5fdd:	d8 ca                	fmul   st,st(2)
  4a5fdf:	de c1                	faddp  st(1),st
  4a5fe1:	d8 05 60 d7 57 00    	fadd   DWORD PTR ds:0x57d760
  4a5fe7:	d9 5c 24 5c          	fstp   DWORD PTR [esp+0x5c]
  4a5feb:	dd d8                	fstp   st(0)
  4a5fed:	d9 02                	fld    DWORD PTR [edx]
  4a5fef:	d8 1d 34 71 4c 00    	fcomp  DWORD PTR ds:0x4c7134
  4a5ff5:	df e0                	fnstsw ax
  4a5ff7:	f6 c4 41             	test   ah,0x41
  4a5ffa:	74 09                	je     0x4a6005
  4a5ffc:	41                   	inc    ecx
  4a5ffd:	83 c2 0c             	add    edx,0xc
  4a6000:	83 f9 08             	cmp    ecx,0x8
  4a6003:	7c e8                	jl     0x4a5fed
  4a6005:	56                   	push   esi
  4a6006:	83 f9 08             	cmp    ecx,0x8
  4a6009:	57                   	push   edi
  4a600a:	75 08                	jne    0x4a6014
  4a600c:	5f                   	pop    edi
  4a600d:	33 c0                	xor    eax,eax
  4a600f:	5e                   	pop    esi
  4a6010:	83 c4 60             	add    esp,0x60
  4a6013:	c3                   	ret
  4a6014:	33 c9                	xor    ecx,ecx
  4a6016:	8d 54 24 10          	lea    edx,[esp+0x10]
  4a601a:	d9 02                	fld    DWORD PTR [edx]
  4a601c:	d8 1d e8 e7 4d 00    	fcomp  DWORD PTR ds:0x4de7e8
  4a6022:	df e0                	fnstsw ax
  4a6024:	f6 c4 01             	test   ah,0x1
  4a6027:	75 09                	jne    0x4a6032
  4a6029:	41                   	inc    ecx
  4a602a:	83 c2 0c             	add    edx,0xc
  4a602d:	83 f9 08             	cmp    ecx,0x8
  4a6030:	7c e8                	jl     0x4a601a
  4a6032:	83 f9 08             	cmp    ecx,0x8
  4a6035:	75 08                	jne    0x4a603f
  4a6037:	5f                   	pop    edi
  4a6038:	33 c0                	xor    eax,eax
  4a603a:	5e                   	pop    esi
  4a603b:	83 c4 60             	add    esp,0x60
  4a603e:	c3                   	ret
  4a603f:	33 ff                	xor    edi,edi
  4a6041:	be ac d6 57 00       	mov    esi,0x57d6ac
  4a6046:	33 d2                	xor    edx,edx
  4a6048:	8d 4c 24 0c          	lea    ecx,[esp+0xc]
  4a604c:	d9 46 fc             	fld    DWORD PTR [esi-0x4]
  4a604f:	d8 49 fc             	fmul   DWORD PTR [ecx-0x4]
  4a6052:	d9 41 04             	fld    DWORD PTR [ecx+0x4]
  4a6055:	d8 4e 04             	fmul   DWORD PTR [esi+0x4]
  4a6058:	de c1                	faddp  st(1),st
  4a605a:	d9 06                	fld    DWORD PTR [esi]
  4a605c:	d8 09                	fmul   DWORD PTR [ecx]
  4a605e:	de c1                	faddp  st(1),st
  4a6060:	d8 46 08             	fadd   DWORD PTR [esi+0x8]
  4a6063:	d8 1d 84 70 4c 00    	fcomp  DWORD PTR ds:0x4c7084
  4a6069:	df e0                	fnstsw ax
  4a606b:	f6 c4 41             	test   ah,0x41
  4a606e:	75 09                	jne    0x4a6079
  4a6070:	42                   	inc    edx
  4a6071:	83 c1 0c             	add    ecx,0xc
  4a6074:	83 fa 08             	cmp    edx,0x8
  4a6077:	7c d3                	jl     0x4a604c
  4a6079:	83 fa 08             	cmp    edx,0x8
  4a607c:	74 b9                	je     0x4a6037
  4a607e:	83 c6 10             	add    esi,0x10
  4a6081:	47                   	inc    edi
  4a6082:	83 ff 04             	cmp    edi,0x4
  4a6085:	7c bf                	jl     0x4a6046
  4a6087:	5f                   	pop    edi
  4a6088:	b8 01 00 00 00       	mov    eax,0x1
  4a608d:	5e                   	pop    esi
  4a608e:	83 c4 60             	add    esp,0x60
  4a6091:	c3                   	ret
  4a6092:	90                   	nop
  4a6093:	90                   	nop
  4a6094:	90                   	nop
  4a6095:	90                   	nop
  4a6096:	90                   	nop
  4a6097:	90                   	nop
  4a6098:	90                   	nop
  4a6099:	90                   	nop
  4a609a:	90                   	nop
  4a609b:	90                   	nop
  4a609c:	90                   	nop
  4a609d:	90                   	nop
  4a609e:	90                   	nop
  4a609f:	90                   	nop
