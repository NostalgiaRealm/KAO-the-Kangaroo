
/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe:     file format pei-i386


Disassembly of section .text:

0047aac0 <.text+0x79ac0>:
  47aac0:	83 ec 08             	sub    esp,0x8
  47aac3:	55                   	push   ebp
  47aac4:	56                   	push   esi
  47aac5:	8b 74 24 14          	mov    esi,DWORD PTR [esp+0x14]
  47aac9:	57                   	push   edi
  47aaca:	8b 7c 24 1c          	mov    edi,DWORD PTR [esp+0x1c]
  47aace:	33 ed                	xor    ebp,ebp
  47aad0:	89 6e 48             	mov    DWORD PTR [esi+0x48],ebp
  47aad3:	8b 47 0c             	mov    eax,DWORD PTR [edi+0xc]
  47aad6:	89 06                	mov    DWORD PTR [esi],eax
  47aad8:	8b 4f 10             	mov    ecx,DWORD PTR [edi+0x10]
  47aadb:	89 4e 04             	mov    DWORD PTR [esi+0x4],ecx
  47aade:	8b 57 14             	mov    edx,DWORD PTR [edi+0x14]
  47aae1:	89 56 08             	mov    DWORD PTR [esi+0x8],edx
  47aae4:	89 6e 0c             	mov    DWORD PTR [esi+0xc],ebp
  47aae7:	e8 da 6c f8 ff       	call   0x4017c6
  47aaec:	dc 0d 98 78 4c 00    	fmul   QWORD PTR ds:0x4c7898
  47aaf2:	8b 47 38             	mov    eax,DWORD PTR [edi+0x38]
  47aaf5:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  47aaf9:	89 44 24 0c          	mov    DWORD PTR [esp+0xc],eax
  47aafd:	89 6e 14             	mov    DWORD PTR [esi+0x14],ebp
  47ab00:	dc 05 50 73 4c 00    	fadd   QWORD PTR ds:0x4c7350
  47ab06:	df 6c 24 0c          	fild   QWORD PTR [esp+0xc]
  47ab0a:	89 6e 18             	mov    DWORD PTR [esi+0x18],ebp
  47ab0d:	89 6e 1c             	mov    DWORD PTR [esi+0x1c],ebp
  47ab10:	de c9                	fmulp  st(1),st
  47ab12:	89 6e 20             	mov    DWORD PTR [esi+0x20],ebp
  47ab15:	dc 0d 80 71 4c 00    	fmul   QWORD PTR ds:0x4c7180
  47ab1b:	d9 5e 10             	fstp   DWORD PTR [esi+0x10]
  47ab1e:	d9 47 1c             	fld    DWORD PTR [edi+0x1c]
  47ab21:	d8 67 10             	fsub   DWORD PTR [edi+0x10]
  47ab24:	d9 e1                	fabs
  47ab26:	d8 76 10             	fdiv   DWORD PTR [esi+0x10]
  47ab29:	e8 12 85 03 00       	call   0x4b3040
  47ab2e:	89 46 4c             	mov    DWORD PTR [esi+0x4c],eax
  47ab31:	8b 46 54             	mov    eax,DWORD PTR [esi+0x54]
  47ab34:	8b 4f 44             	mov    ecx,DWORD PTR [edi+0x44]
  47ab37:	83 f8 ff             	cmp    eax,0xffffffff
  47ab3a:	89 4e 44             	mov    DWORD PTR [esi+0x44],ecx
  47ab3d:	89 6e 40             	mov    DWORD PTR [esi+0x40],ebp
  47ab40:	75 27                	jne    0x47ab69
  47ab42:	c7 46 58 01 00 00 00 	mov    DWORD PTR [esi+0x58],0x1
  47ab49:	8b 15 00 cc 58 00    	mov    edx,DWORD PTR ds:0x58cc00
  47ab4f:	8b 47 4c             	mov    eax,DWORD PTR [edi+0x4c]
  47ab52:	52                   	push   edx
  47ab53:	50                   	push   eax
  47ab54:	e8 24 7e f8 ff       	call   0x40297d
  47ab59:	89 46 54             	mov    DWORD PTR [esi+0x54],eax
  47ab5c:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  47ab5f:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  47ab62:	83 c4 08             	add    esp,0x8
  47ab65:	c6 41 3e 01          	mov    BYTE PTR [ecx+0x3e],0x1
  47ab69:	5f                   	pop    edi
  47ab6a:	5e                   	pop    esi
  47ab6b:	5d                   	pop    ebp
  47ab6c:	83 c4 08             	add    esp,0x8
  47ab6f:	c3                   	ret
  47ab70:	cc                   	int3
  47ab71:	cc                   	int3
  47ab72:	cc                   	int3
  47ab73:	cc                   	int3
  47ab74:	cc                   	int3
  47ab75:	cc                   	int3
  47ab76:	cc                   	int3
  47ab77:	cc                   	int3
  47ab78:	cc                   	int3
  47ab79:	cc                   	int3
  47ab7a:	cc                   	int3
  47ab7b:	cc                   	int3
  47ab7c:	cc                   	int3
  47ab7d:	cc                   	int3
  47ab7e:	cc                   	int3
  47ab7f:	cc                   	int3
  47ab80:	cc                   	int3
  47ab81:	cc                   	int3
  47ab82:	cc                   	int3
  47ab83:	cc                   	int3
  47ab84:	cc                   	int3
  47ab85:	cc                   	int3
  47ab86:	cc                   	int3
  47ab87:	cc                   	int3
  47ab88:	cc                   	int3
  47ab89:	cc                   	int3
  47ab8a:	cc                   	int3
  47ab8b:	cc                   	int3
  47ab8c:	cc                   	int3
  47ab8d:	cc                   	int3
  47ab8e:	cc                   	int3
  47ab8f:	cc                   	int3
  47ab90:	cc                   	int3
  47ab91:	cc                   	int3
  47ab92:	cc                   	int3
  47ab93:	cc                   	int3
  47ab94:	cc                   	int3
  47ab95:	cc                   	int3
  47ab96:	cc                   	int3
  47ab97:	cc                   	int3
  47ab98:	cc                   	int3
  47ab99:	cc                   	int3
  47ab9a:	cc                   	int3
  47ab9b:	cc                   	int3
  47ab9c:	cc                   	int3
  47ab9d:	cc                   	int3
  47ab9e:	cc                   	int3
  47ab9f:	cc                   	int3
  47aba0:	83 ec 18             	sub    esp,0x18
  47aba3:	53                   	push   ebx
  47aba4:	56                   	push   esi
  47aba5:	8b 74 24 24          	mov    esi,DWORD PTR [esp+0x24]
  47aba9:	33 db                	xor    ebx,ebx
  47abab:	57                   	push   edi
  47abac:	8b 06                	mov    eax,DWORD PTR [esi]
  47abae:	8b 4e 04             	mov    ecx,DWORD PTR [esi+0x4]
  47abb1:	3b c1                	cmp    eax,ecx
  47abb3:	7d 33                	jge    0x47abe8
  47abb5:	8b 8e 94 00 00 00    	mov    ecx,DWORD PTR [esi+0x94]
  47abbb:	8b 96 90 00 00 00    	mov    edx,DWORD PTR [esi+0x90]
  47abc1:	3b ca                	cmp    ecx,edx
  47abc3:	7e 23                	jle    0x47abe8
  47abc5:	8b 7e 14             	mov    edi,DWORD PTR [esi+0x14]
  47abc8:	8d 04 40             	lea    eax,[eax+eax*2]
  47abcb:	c1 e0 05             	shl    eax,0x5
  47abce:	8d 56 1c             	lea    edx,[esi+0x1c]
  47abd1:	03 c7                	add    eax,edi
  47abd3:	52                   	push   edx
  47abd4:	50                   	push   eax
  47abd5:	e8 1a 7f f8 ff       	call   0x402af4
  47abda:	8b 06                	mov    eax,DWORD PTR [esi]
  47abdc:	83 c4 08             	add    esp,0x8
  47abdf:	40                   	inc    eax
  47abe0:	89 9e 94 00 00 00    	mov    DWORD PTR [esi+0x94],ebx
  47abe6:	89 06                	mov    DWORD PTR [esi],eax
  47abe8:	8b 96 94 00 00 00    	mov    edx,DWORD PTR [esi+0x94]
  47abee:	8b 8e 88 00 00 00    	mov    ecx,DWORD PTR [esi+0x88]
  47abf4:	8b 06                	mov    eax,DWORD PTR [esi]
  47abf6:	42                   	inc    edx
  47abf7:	41                   	inc    ecx
  47abf8:	3b c3                	cmp    eax,ebx
  47abfa:	89 96 94 00 00 00    	mov    DWORD PTR [esi+0x94],edx
  47ac00:	89 8e 88 00 00 00    	mov    DWORD PTR [esi+0x88],ecx
  47ac06:	89 5c 24 0c          	mov    DWORD PTR [esp+0xc],ebx
  47ac0a:	0f 86 89 01 00 00    	jbe    0x47ad99
  47ac10:	55                   	push   ebp
  47ac11:	33 ff                	xor    edi,edi
  47ac13:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47ac16:	03 c7                	add    eax,edi
  47ac18:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47ac1b:	d8 00                	fadd   DWORD PTR [eax]
  47ac1d:	d9 18                	fstp   DWORD PTR [eax]
  47ac1f:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47ac22:	d8 40 04             	fadd   DWORD PTR [eax+0x4]
  47ac25:	d9 58 04             	fstp   DWORD PTR [eax+0x4]
  47ac28:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47ac2b:	d8 40 08             	fadd   DWORD PTR [eax+0x8]
  47ac2e:	d9 58 08             	fstp   DWORD PTR [eax+0x8]
  47ac31:	d9 40 0c             	fld    DWORD PTR [eax+0xc]
  47ac34:	d8 40 18             	fadd   DWORD PTR [eax+0x18]
  47ac37:	d9 58 0c             	fstp   DWORD PTR [eax+0xc]
  47ac3a:	d9 40 10             	fld    DWORD PTR [eax+0x10]
  47ac3d:	d8 40 1c             	fadd   DWORD PTR [eax+0x1c]
  47ac40:	d9 58 10             	fstp   DWORD PTR [eax+0x10]
  47ac43:	d9 40 14             	fld    DWORD PTR [eax+0x14]
  47ac46:	d8 40 20             	fadd   DWORD PTR [eax+0x20]
  47ac49:	d9 58 14             	fstp   DWORD PTR [eax+0x14]
  47ac4c:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  47ac4f:	42                   	inc    edx
  47ac50:	89 50 48             	mov    DWORD PTR [eax+0x48],edx
  47ac53:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47ac56:	8b 54 39 48          	mov    edx,DWORD PTR [ecx+edi*1+0x48]
  47ac5a:	8d 04 39             	lea    eax,[ecx+edi*1]
  47ac5d:	8b 4c 39 4c          	mov    ecx,DWORD PTR [ecx+edi*1+0x4c]
  47ac61:	3b d1                	cmp    edx,ecx
  47ac63:	7c 0d                	jl     0x47ac72
  47ac65:	8d 4e 1c             	lea    ecx,[esi+0x1c]
  47ac68:	51                   	push   ecx
  47ac69:	50                   	push   eax
  47ac6a:	e8 85 7e f8 ff       	call   0x402af4
  47ac6f:	83 c4 08             	add    esp,0x8
  47ac72:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47ac75:	d9 44 3a 40          	fld    DWORD PTR [edx+edi*1+0x40]
  47ac79:	dc 1d 30 72 4c 00    	fcomp  QWORD PTR ds:0x4c7230
  47ac7f:	8d 4c 3a 40          	lea    ecx,[edx+edi*1+0x40]
  47ac83:	df e0                	fnstsw ax
  47ac85:	f6 c4 41             	test   ah,0x41
  47ac88:	75 08                	jne    0x47ac92
  47ac8a:	c7 01 00 00 80 3f    	mov    DWORD PTR [ecx],0x3f800000
  47ac90:	eb 0a                	jmp    0x47ac9c
  47ac92:	d9 01                	fld    DWORD PTR [ecx]
  47ac94:	dc 05 90 72 4c 00    	fadd   QWORD PTR ds:0x4c7290
  47ac9a:	d9 19                	fstp   DWORD PTR [ecx]
  47ac9c:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  47ac9f:	89 5c 24 18          	mov    DWORD PTR [esp+0x18],ebx
  47aca3:	03 c7                	add    eax,edi
  47aca5:	8b c8                	mov    ecx,eax
  47aca7:	8b 11                	mov    edx,DWORD PTR [ecx]
  47aca9:	89 54 24 1c          	mov    DWORD PTR [esp+0x1c],edx
  47acad:	8b 51 04             	mov    edx,DWORD PTR [ecx+0x4]
  47acb0:	89 54 24 20          	mov    DWORD PTR [esp+0x20],edx
  47acb4:	8b 50 48             	mov    edx,DWORD PTR [eax+0x48]
  47acb7:	89 54 24 2c          	mov    DWORD PTR [esp+0x2c],edx
  47acbb:	8b 49 08             	mov    ecx,DWORD PTR [ecx+0x8]
  47acbe:	db 44 24 2c          	fild   DWORD PTR [esp+0x2c]
  47acc2:	89 4c 24 24          	mov    DWORD PTR [esp+0x24],ecx
  47acc6:	8b 4e 54             	mov    ecx,DWORD PTR [esi+0x54]
  47acc9:	89 4c 24 14          	mov    DWORD PTR [esp+0x14],ecx
  47accd:	da 70 4c             	fidiv  DWORD PTR [eax+0x4c]
  47acd0:	dc 2d 70 70 4c 00    	fsubr  QWORD PTR ds:0x4c7070
  47acd6:	d8 48 40             	fmul   DWORD PTR [eax+0x40]
  47acd9:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  47acdc:	dc 0d a0 74 4c 00    	fmul   QWORD PTR ds:0x4c74a0
  47ace2:	db 44 24 2c          	fild   DWORD PTR [esp+0x2c]
  47ace6:	dc 0d f8 78 4c 00    	fmul   QWORD PTR ds:0x4c78f8
  47acec:	dc 05 f0 71 4c 00    	fadd   QWORD PTR ds:0x4c71f0
  47acf2:	df 6c 24 14          	fild   QWORD PTR [esp+0x14]
  47acf6:	de c9                	fmulp  st(1),st
  47acf8:	dc 0d 80 71 4c 00    	fmul   QWORD PTR ds:0x4c7180
  47acfe:	d9 50 1c             	fst    DWORD PTR [eax+0x1c]
  47ad01:	d9 58 20             	fstp   DWORD PTR [eax+0x20]
  47ad04:	8b 56 14             	mov    edx,DWORD PTR [esi+0x14]
  47ad07:	8b 6c 3a 44          	mov    ebp,DWORD PTR [edx+edi*1+0x44]
  47ad0b:	8d 1c 3a             	lea    ebx,[edx+edi*1]
  47ad0e:	81 e5 ff ff ff 00    	and    ebp,0xffffff
  47ad14:	e8 27 83 03 00       	call   0x4b3040
  47ad19:	c1 e0 18             	shl    eax,0x18
  47ad1c:	0b e8                	or     ebp,eax
  47ad1e:	8b 43 54             	mov    eax,DWORD PTR [ebx+0x54]
  47ad21:	8b 5c 24 1c          	mov    ebx,DWORD PTR [esp+0x1c]
  47ad25:	89 68 34             	mov    DWORD PTR [eax+0x34],ebp
  47ad28:	8b 6c 24 10          	mov    ebp,DWORD PTR [esp+0x10]
  47ad2c:	8b 4e 14             	mov    ecx,DWORD PTR [esi+0x14]
  47ad2f:	8b d5                	mov    edx,ebp
  47ad31:	83 e2 01             	and    edx,0x1
  47ad34:	8d 04 39             	lea    eax,[ecx+edi*1]
  47ad37:	8d 4c 12 ff          	lea    ecx,[edx+edx*1-0x1]
  47ad3b:	33 d2                	xor    edx,edx
  47ad3d:	0f af 48 48          	imul   ecx,DWORD PTR [eax+0x48]
  47ad41:	8b 40 54             	mov    eax,DWORD PTR [eax+0x54]
  47ad44:	8a f1                	mov    dh,cl
  47ad46:	8b ca                	mov    ecx,edx
  47ad48:	8d 50 0c             	lea    edx,[eax+0xc]
  47ad4b:	66 89 48 3c          	mov    WORD PTR [eax+0x3c],cx
  47ad4f:	89 1a                	mov    DWORD PTR [edx],ebx
  47ad51:	8b 5c 24 20          	mov    ebx,DWORD PTR [esp+0x20]
  47ad55:	89 5a 04             	mov    DWORD PTR [edx+0x4],ebx
  47ad58:	8b 5c 24 24          	mov    ebx,DWORD PTR [esp+0x24]
  47ad5c:	89 5a 08             	mov    DWORD PTR [edx+0x8],ebx
  47ad5f:	8a 50 3f             	mov    dl,BYTE PTR [eax+0x3f]
  47ad62:	33 db                	xor    ebx,ebx
  47ad64:	81 f9 00 00 ff ff    	cmp    ecx,0xffff0000
  47ad6a:	0f 94 c1             	sete   cl
  47ad6d:	80 e1 01             	and    cl,0x1
  47ad70:	80 e2 ef             	and    dl,0xef
  47ad73:	c0 e1 04             	shl    cl,0x4
  47ad76:	0a ca                	or     cl,dl
  47ad78:	66 89 58 38          	mov    WORD PTR [eax+0x38],bx
  47ad7c:	80 c9 0c             	or     cl,0xc
  47ad7f:	66 89 58 3a          	mov    WORD PTR [eax+0x3a],bx
  47ad83:	88 48 3f             	mov    BYTE PTR [eax+0x3f],cl
  47ad86:	8b 06                	mov    eax,DWORD PTR [esi]
  47ad88:	45                   	inc    ebp
  47ad89:	83 c7 60             	add    edi,0x60
  47ad8c:	3b e8                	cmp    ebp,eax
  47ad8e:	89 6c 24 10          	mov    DWORD PTR [esp+0x10],ebp
  47ad92:	0f 82 7b fe ff ff    	jb     0x47ac13
  47ad98:	5d                   	pop    ebp
  47ad99:	5f                   	pop    edi
  47ad9a:	5e                   	pop    esi
  47ad9b:	5b                   	pop    ebx
  47ad9c:	83 c4 18             	add    esp,0x18
  47ad9f:	c3                   	ret
  47ada0:	cc                   	int3
  47ada1:	cc                   	int3
  47ada2:	cc                   	int3
  47ada3:	cc                   	int3
  47ada4:	cc                   	int3
  47ada5:	cc                   	int3
  47ada6:	cc                   	int3
  47ada7:	cc                   	int3
  47ada8:	cc                   	int3
  47ada9:	cc                   	int3
  47adaa:	cc                   	int3
  47adab:	cc                   	int3
  47adac:	cc                   	int3
  47adad:	cc                   	int3
  47adae:	cc                   	int3
  47adaf:	cc                   	int3
  47adb0:	cc                   	int3
  47adb1:	cc                   	int3
  47adb2:	cc                   	int3
  47adb3:	cc                   	int3
  47adb4:	cc                   	int3
  47adb5:	cc                   	int3
  47adb6:	cc                   	int3
  47adb7:	cc                   	int3
  47adb8:	cc                   	int3
  47adb9:	cc                   	int3
  47adba:	cc                   	int3
  47adbb:	cc                   	int3
  47adbc:	cc                   	int3
  47adbd:	cc                   	int3
  47adbe:	cc                   	int3
  47adbf:	cc                   	int3
  47adc0:	cc                   	int3
  47adc1:	cc                   	int3
  47adc2:	cc                   	int3
  47adc3:	cc                   	int3
  47adc4:	cc                   	int3
  47adc5:	cc                   	int3
  47adc6:	cc                   	int3
  47adc7:	cc                   	int3
  47adc8:	cc                   	int3
  47adc9:	cc                   	int3
  47adca:	cc                   	int3
  47adcb:	cc                   	int3
  47adcc:	cc                   	int3
  47adcd:	cc                   	int3
  47adce:	cc                   	int3
  47adcf:	cc                   	int3
  47add0:	cc                   	int3
  47add1:	cc                   	int3
  47add2:	cc                   	int3
  47add3:	cc                   	int3
  47add4:	cc                   	int3
  47add5:	cc                   	int3
  47add6:	cc                   	int3
  47add7:	cc                   	int3
  47add8:	cc                   	int3
  47add9:	cc                   	int3
  47adda:	cc                   	int3
  47addb:	cc                   	int3
  47addc:	cc                   	int3
  47addd:	cc                   	int3
  47adde:	cc                   	int3
  47addf:	cc                   	int3
  47ade0:	cc                   	int3
  47ade1:	cc                   	int3
  47ade2:	cc                   	int3
  47ade3:	cc                   	int3
  47ade4:	cc                   	int3
  47ade5:	cc                   	int3
  47ade6:	cc                   	int3
  47ade7:	cc                   	int3
  47ade8:	cc                   	int3
  47ade9:	cc                   	int3
  47adea:	cc                   	int3
  47adeb:	cc                   	int3
  47adec:	cc                   	int3
  47aded:	cc                   	int3
  47adee:	cc                   	int3
  47adef:	cc                   	int3
  47adf0:	cc                   	int3
  47adf1:	cc                   	int3
  47adf2:	cc                   	int3
  47adf3:	cc                   	int3
  47adf4:	cc                   	int3
  47adf5:	cc                   	int3
  47adf6:	cc                   	int3
  47adf7:	cc                   	int3
  47adf8:	cc                   	int3
  47adf9:	cc                   	int3
  47adfa:	cc                   	int3
  47adfb:	cc                   	int3
  47adfc:	cc                   	int3
  47adfd:	cc                   	int3
  47adfe:	cc                   	int3
  47adff:	cc                   	int3
  47ae00:	cc                   	int3
  47ae01:	cc                   	int3
  47ae02:	cc                   	int3
  47ae03:	cc                   	int3
  47ae04:	cc                   	int3
  47ae05:	cc                   	int3
  47ae06:	cc                   	int3
  47ae07:	cc                   	int3
  47ae08:	cc                   	int3
  47ae09:	cc                   	int3
  47ae0a:	cc                   	int3
  47ae0b:	cc                   	int3
  47ae0c:	cc                   	int3
  47ae0d:	cc                   	int3
  47ae0e:	cc                   	int3
  47ae0f:	cc                   	int3
  47ae10:	cc                   	int3
  47ae11:	cc                   	int3
  47ae12:	cc                   	int3
  47ae13:	cc                   	int3
  47ae14:	cc                   	int3
  47ae15:	cc                   	int3
  47ae16:	cc                   	int3
  47ae17:	cc                   	int3
  47ae18:	cc                   	int3
  47ae19:	cc                   	int3
  47ae1a:	cc                   	int3
  47ae1b:	cc                   	int3
  47ae1c:	cc                   	int3
  47ae1d:	cc                   	int3
  47ae1e:	cc                   	int3
  47ae1f:	cc                   	int3
  47ae20:	83 ec 20             	sub    esp,0x20
  47ae23:	b8 c0 d5 58 00       	mov    eax,0x58d5c0
  47ae28:	53                   	push   ebx
  47ae29:	55                   	push   ebp
  47ae2a:	56                   	push   esi
  47ae2b:	33 f6                	xor    esi,esi
  47ae2d:	57                   	push   edi
  47ae2e:	33 c9                	xor    ecx,ecx
  47ae30:	39 30                	cmp    DWORD PTR [eax],esi
  47ae32:	0f 84 4f 01 00 00    	je     0x47af87
  47ae38:	05 e0 00 00 00       	add    eax,0xe0
  47ae3d:	41                   	inc    ecx
  47ae3e:	3d c0 95 5a 00       	cmp    eax,0x5a95c0
  47ae43:	7c eb                	jl     0x47ae30
  47ae45:	68 24 df 4d 00       	push   0x4ddf24
  47ae4a:	e8 95 73 f8 ff       	call   0x4021e4
  47ae4f:	83 c4 04             	add    esp,0x4
  47ae52:	83 cd ff             	or     ebp,0xffffffff
  47ae55:	8b 4c 24 6c          	mov    ecx,DWORD PTR [esp+0x6c]
  47ae59:	89 74 24 14          	mov    DWORD PTR [esp+0x14],esi
  47ae5d:	89 4c 24 10          	mov    DWORD PTR [esp+0x10],ecx
  47ae61:	8d 1c ed 00 00 00 00 	lea    ebx,[ebp*8+0x0]
  47ae68:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  47ae6c:	2b dd                	sub    ebx,ebp
  47ae6e:	c1 e3 05             	shl    ebx,0x5
  47ae71:	dc 3d 18 79 4c 00    	fdivr  QWORD PTR ds:0x4c7918
  47ae77:	e8 c4 81 03 00       	call   0x4b3040
  47ae7c:	d9 44 24 50          	fld    DWORD PTR [esp+0x50]
  47ae80:	d8 64 24 44          	fsub   DWORD PTR [esp+0x44]
  47ae84:	8b 54 24 68          	mov    edx,DWORD PTR [esp+0x68]
  47ae88:	89 74 24 14          	mov    DWORD PTR [esp+0x14],esi
  47ae8c:	89 54 24 10          	mov    DWORD PTR [esp+0x10],edx
  47ae90:	89 83 38 d6 58 00    	mov    DWORD PTR [ebx+0x58d638],eax
  47ae96:	d9 e1                	fabs
  47ae98:	dc 0d 08 79 4c 00    	fmul   QWORD PTR ds:0x4c7908
  47ae9e:	df 6c 24 10          	fild   QWORD PTR [esp+0x10]
  47aea2:	de c1                	faddp  st(1),st
  47aea4:	e8 97 81 03 00       	call   0x4b3040
  47aea9:	56                   	push   esi
  47aeaa:	56                   	push   esi
  47aeab:	56                   	push   esi
  47aeac:	50                   	push   eax
  47aead:	68 f4 2a 40 00       	push   0x402af4
  47aeb2:	68 0c 18 40 00       	push   0x40180c
  47aeb7:	83 ec 68             	sub    esp,0x68
  47aeba:	b9 1a 00 00 00       	mov    ecx,0x1a
  47aebf:	8d b4 24 b4 00 00 00 	lea    esi,[esp+0xb4]
  47aec6:	8b fc                	mov    edi,esp
  47aec8:	89 84 24 e8 00 00 00 	mov    DWORD PTR [esp+0xe8],eax
  47aecf:	8d 93 a8 d5 58 00    	lea    edx,[ebx+0x58d5a8]
  47aed5:	f3 a5                	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]
  47aed7:	8b c8                	mov    ecx,eax
  47aed9:	d1 e9                	shr    ecx,1
  47aedb:	51                   	push   ecx
  47aedc:	50                   	push   eax
  47aedd:	52                   	push   edx
  47aede:	e8 f1 64 f8 ff       	call   0x4013d4
  47aee3:	d9 84 24 cc 00 00 00 	fld    DWORD PTR [esp+0xcc]
  47aeea:	dc 25 b0 71 4c 00    	fsub   QWORD PTR ds:0x4c71b0
  47aef0:	8b 93 10 d6 58 00    	mov    edx,DWORD PTR [ebx+0x58d610]
  47aef6:	8d 84 24 a4 00 00 00 	lea    eax,[esp+0xa4]
  47aefd:	8d 8c 24 b0 00 00 00 	lea    ecx,[esp+0xb0]
  47af04:	50                   	push   eax
  47af05:	51                   	push   ecx
  47af06:	52                   	push   edx
  47af07:	d9 9c 24 bc 00 00 00 	fstp   DWORD PTR [esp+0xbc]
  47af0e:	d9 84 24 e4 00 00 00 	fld    DWORD PTR [esp+0xe4]
  47af15:	dc 05 b0 71 4c 00    	fadd   QWORD PTR ds:0x4c71b0
  47af1b:	d9 9c 24 b0 00 00 00 	fstp   DWORD PTR [esp+0xb0]
  47af22:	d9 84 24 e8 00 00 00 	fld    DWORD PTR [esp+0xe8]
  47af29:	dc 05 a0 72 4c 00    	fadd   QWORD PTR ds:0x4c72a0
  47af2f:	d9 9c 24 b4 00 00 00 	fstp   DWORD PTR [esp+0xb4]
  47af36:	d9 84 24 dc 00 00 00 	fld    DWORD PTR [esp+0xdc]
  47af3d:	dc 25 b0 72 4c 00    	fsub   QWORD PTR ds:0x4c72b0
  47af43:	d9 9c 24 c0 00 00 00 	fstp   DWORD PTR [esp+0xc0]
  47af4a:	d9 84 24 e0 00 00 00 	fld    DWORD PTR [esp+0xe0]
  47af51:	dc 25 b0 71 4c 00    	fsub   QWORD PTR ds:0x4c71b0
  47af57:	d9 9c 24 c4 00 00 00 	fstp   DWORD PTR [esp+0xc4]
  47af5e:	d9 84 24 ec 00 00 00 	fld    DWORD PTR [esp+0xec]
  47af65:	dc 05 b0 71 4c 00    	fadd   QWORD PTR ds:0x4c71b0
  47af6b:	d9 9c 24 b8 00 00 00 	fstp   DWORD PTR [esp+0xb8]
  47af72:	e8 83 61 f8 ff       	call   0x4010fa
  47af77:	81 c4 98 00 00 00    	add    esp,0x98
  47af7d:	8b c5                	mov    eax,ebp
  47af7f:	5f                   	pop    edi
  47af80:	5e                   	pop    esi
  47af81:	5d                   	pop    ebp
  47af82:	5b                   	pop    ebx
  47af83:	83 c4 20             	add    esp,0x20
  47af86:	c3                   	ret
  47af87:	8d 04 cd 00 00 00 00 	lea    eax,[ecx*8+0x0]
  47af8e:	2b c1                	sub    eax,ecx
  47af90:	c1 e0 05             	shl    eax,0x5
  47af93:	c7 80 c0 d5 58 00 01 	mov    DWORD PTR [eax+0x58d5c0],0x1
  47af9a:	00 00 00 
  47af9d:	89 88 34 d6 58 00    	mov    DWORD PTR [eax+0x58d634],ecx
  47afa3:	3b 0d 7c b2 5a 00    	cmp    ecx,DWORD PTR ds:0x5ab27c
  47afa9:	7e 06                	jle    0x47afb1
  47afab:	89 0d 7c b2 5a 00    	mov    DWORD PTR ds:0x5ab27c,ecx
  47afb1:	66 0f be 05 b0 95 5a 	movsx  ax,BYTE PTR ds:0x5a95b0
  47afb8:	00 
  47afb9:	66 89 04 4d d0 cc 58 	mov    WORD PTR [ecx*2+0x58ccd0],ax
  47afc0:	00 
  47afc1:	8b e9                	mov    ebp,ecx
  47afc3:	e9 8d fe ff ff       	jmp    0x47ae55
  47afc8:	90                   	nop
  47afc9:	90                   	nop
  47afca:	90                   	nop
  47afcb:	90                   	nop
  47afcc:	90                   	nop
  47afcd:	90                   	nop
  47afce:	90                   	nop
  47afcf:	90                   	nop
  47afd0:	cc                   	int3
  47afd1:	cc                   	int3
  47afd2:	cc                   	int3
  47afd3:	cc                   	int3
  47afd4:	cc                   	int3
  47afd5:	cc                   	int3
  47afd6:	cc                   	int3
  47afd7:	cc                   	int3
  47afd8:	cc                   	int3
  47afd9:	cc                   	int3
  47afda:	cc                   	int3
  47afdb:	cc                   	int3
  47afdc:	cc                   	int3
  47afdd:	cc                   	int3
  47afde:	cc                   	int3
  47afdf:	cc                   	int3
  47afe0:	cc                   	int3
  47afe1:	cc                   	int3
  47afe2:	cc                   	int3
  47afe3:	cc                   	int3
  47afe4:	cc                   	int3
  47afe5:	cc                   	int3
  47afe6:	cc                   	int3
  47afe7:	cc                   	int3
  47afe8:	cc                   	int3
  47afe9:	cc                   	int3
  47afea:	cc                   	int3
  47afeb:	cc                   	int3
  47afec:	cc                   	int3
  47afed:	cc                   	int3
  47afee:	cc                   	int3
  47afef:	cc                   	int3
