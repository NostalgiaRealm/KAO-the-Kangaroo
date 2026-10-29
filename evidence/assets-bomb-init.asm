
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

00485ee0 <.text+0x84ee0>:
  485ee0:	83 ec 08             	sub    esp,0x8
  485ee3:	53                   	push   ebx
  485ee4:	56                   	push   esi
  485ee5:	8b 74 24 14          	mov    esi,DWORD PTR [esp+0x14]
  485ee9:	57                   	push   edi
  485eea:	8b 7c 24 1c          	mov    edi,DWORD PTR [esp+0x1c]
  485eee:	33 db                	xor    ebx,ebx
  485ef0:	89 5e 48             	mov    DWORD PTR [esi+0x48],ebx
  485ef3:	8b 47 0c             	mov    eax,DWORD PTR [edi+0xc]
  485ef6:	89 06                	mov    DWORD PTR [esi],eax
  485ef8:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  485efb:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  485efe:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  485f01:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  485f04:	d9 47 18             	fld    DWORD PTR [edi+0x18]
  485f07:	d8 67 0c             	fsub   DWORD PTR [edi+0xc]
  485f0a:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  485f0d:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  485f10:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  485f13:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  485f16:	d9 47 20             	fld    DWORD PTR [edi+0x20]
  485f19:	d8 67 14             	fsub   DWORD PTR [edi+0x14]
  485f1c:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  485f1f:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  485f22:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  485f25:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  485f28:	d9 c0                	fld    st(0)
  485f2a:	d8 c9                	fmul   st,st(1)
  485f2c:	d9 c2                	fld    st(2)
  485f2e:	d8 cb                	fmul   st,st(3)
  485f30:	8b 46 10             	mov    eax,DWORD PTR [esi+0x10]
  485f33:	89 46 34             	mov    DWORD PTR [esi+0x34],eax
  485f36:	de c1                	faddp  st(1),st
  485f38:	d9 c3                	fld    st(3)
  485f3a:	d8 cc                	fmul   st,st(4)
  485f3c:	de c1                	faddp  st(1),st
  485f3e:	d9 fa                	fsqrt
  485f40:	dd db                	fstp   st(3)
  485f42:	dd d8                	fstp   st(0)
  485f44:	dd d8                	fstp   st(0)
  485f46:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  485f49:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  485f4c:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  485f4f:	d9 c0                	fld    st(0)
  485f51:	d8 c9                	fmul   st,st(1)
  485f53:	d9 c2                	fld    st(2)
  485f55:	d8 cb                	fmul   st,st(3)
  485f57:	de c1                	faddp  st(1),st
  485f59:	d9 c3                	fld    st(3)
  485f5b:	d8 cc                	fmul   st,st(4)
  485f5d:	de c1                	faddp  st(1),st
  485f5f:	d9 fa                	fsqrt
  485f61:	dd db                	fstp   st(3)
  485f63:	dd d8                	fstp   st(0)
  485f65:	dd d8                	fstp   st(0)
  485f67:	d8 15 84 70 4c 00    	fcom   DWORD PTR ds:0x4c7084
  485f6d:	df e0                	fnstsw ax
  485f6f:	f6 c4 41             	test   ah,0x41
  485f72:	75 1e                	jne    0x485f92
  485f74:	d8 3d 7c 70 4c 00    	fdivr  DWORD PTR ds:0x4c707c
  485f7a:	d9 c0                	fld    st(0)
  485f7c:	d8 4e 0c             	fmul   DWORD PTR [esi+0xc]
  485f7f:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  485f82:	d9 c0                	fld    st(0)
  485f84:	d8 4e 10             	fmul   DWORD PTR [esi+0x10]
  485f87:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  485f8a:	d8 4e 14             	fmul   DWORD PTR [esi+0x14]
  485f8d:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  485f90:	eb 02                	jmp    0x485f94
  485f92:	dd d8                	fstp   st(0)
  485f94:	8b 4f 34             	mov    ecx,DWORD PTR [edi+0x34]
  485f97:	89 5c 24 10          	mov    DWORD PTR [esp+0x10],ebx
  485f9b:	89 4c 24 0c          	mov    DWORD PTR [esp+0xc],ecx
  485f9f:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  485fa3:	dc 05 f0 71 4c 00    	fadd   QWORD PTR ds:0x4c71f0
  485fa9:	d9 c0                	fld    st(0)
  485fab:	d8 4e 0c             	fmul   DWORD PTR [esi+0xc]
  485fae:	d9 5e 0c             	fstp   DWORD PTR [esi+0xc]
  485fb1:	d9 c0                	fld    st(0)
  485fb3:	d8 4e 10             	fmul   DWORD PTR [esi+0x10]
  485fb6:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  485fb9:	d8 4e 14             	fmul   DWORD PTR [esi+0x14]
  485fbc:	d9 5e 14             	fstp   DWORD PTR [esi+0x14]
  485fbf:	d9 46 14             	fld    DWORD PTR [esi+0x14]
  485fc2:	d9 46 10             	fld    DWORD PTR [esi+0x10]
  485fc5:	d9 46 0c             	fld    DWORD PTR [esi+0xc]
  485fc8:	d9 c0                	fld    st(0)
  485fca:	d8 c9                	fmul   st,st(1)
  485fcc:	d9 c2                	fld    st(2)
  485fce:	d8 cb                	fmul   st,st(3)
  485fd0:	de c1                	faddp  st(1),st
  485fd2:	d9 c3                	fld    st(3)
  485fd4:	d8 cc                	fmul   st,st(4)
  485fd6:	de c1                	faddp  st(1),st
  485fd8:	d9 fa                	fsqrt
  485fda:	de fc                	fdivp  st(4),st
  485fdc:	d9 cb                	fxch   st(3)
  485fde:	e8 5d d0 02 00       	call   0x4b3040
  485fe3:	d9 ca                	fxch   st(2)
  485fe5:	dd d8                	fstp   st(0)
  485fe7:	d9 c9                	fxch   st(1)
  485fe9:	dd d8                	fstp   st(0)
  485feb:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  485fee:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  485ff1:	89 5e 10             	mov    DWORD PTR [esi+0x10],ebx
  485ff4:	89 5e 18             	mov    DWORD PTR [esi+0x18],ebx
  485ff7:	89 5e 1c             	mov    DWORD PTR [esi+0x1c],ebx
  485ffa:	89 5e 20             	mov    DWORD PTR [esi+0x20],ebx
  485ffd:	c7 46 3c 00 00 40 42 	mov    DWORD PTR [esi+0x3c],0x42400000
  486004:	8b 57 44             	mov    edx,DWORD PTR [edi+0x44]
  486007:	83 f8 ff             	cmp    eax,0xffffffff
  48600a:	89 56 44             	mov    DWORD PTR [esi+0x44],edx
  48600d:	dd d8                	fstp   st(0)
  48600f:	75 25                	jne    0x486036
  486011:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  486018:	a1 70 cc 58 00       	mov    eax,ds:0x58cc70
  48601d:	8b 4f 4c             	mov    ecx,DWORD PTR [edi+0x4c]
  486020:	50                   	push   eax
  486021:	51                   	push   ecx
  486022:	e8 56 c9 f7 ff       	call   0x40297d
  486027:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  48602a:	89 58 34             	mov    DWORD PTR [eax+0x34],ebx
  48602d:	8b 56 54             	mov    edx,DWORD PTR [esi+0x54]
  486030:	83 c4 08             	add    esp,0x8
  486033:	88 5a 3e             	mov    BYTE PTR [edx+0x3e],bl
  486036:	c7 47 3c 01 00 00 00 	mov    DWORD PTR [edi+0x3c],0x1
  48603d:	5f                   	pop    edi
  48603e:	5e                   	pop    esi
  48603f:	5b                   	pop    ebx
  486040:	83 c4 08             	add    esp,0x8
  486043:	c3                   	ret
  486044:	90                   	nop
  486045:	90                   	nop
  486046:	90                   	nop
  486047:	90                   	nop
  486048:	90                   	nop
  486049:	90                   	nop
  48604a:	90                   	nop
  48604b:	90                   	nop
  48604c:	90                   	nop
  48604d:	90                   	nop
  48604e:	90                   	nop
  48604f:	90                   	nop
  486050:	cc                   	int3
  486051:	cc                   	int3
  486052:	cc                   	int3
  486053:	cc                   	int3
  486054:	cc                   	int3
  486055:	cc                   	int3
  486056:	cc                   	int3
  486057:	cc                   	int3
  486058:	cc                   	int3
  486059:	cc                   	int3
  48605a:	cc                   	int3
  48605b:	cc                   	int3
  48605c:	cc                   	int3
  48605d:	cc                   	int3
  48605e:	cc                   	int3
  48605f:	cc                   	int3
  486060:	cc                   	int3
  486061:	cc                   	int3
  486062:	cc                   	int3
  486063:	cc                   	int3
  486064:	cc                   	int3
  486065:	cc                   	int3
  486066:	cc                   	int3
  486067:	cc                   	int3
  486068:	cc                   	int3
  486069:	cc                   	int3
  48606a:	cc                   	int3
  48606b:	cc                   	int3
  48606c:	cc                   	int3
  48606d:	cc                   	int3
  48606e:	cc                   	int3
  48606f:	cc                   	int3
