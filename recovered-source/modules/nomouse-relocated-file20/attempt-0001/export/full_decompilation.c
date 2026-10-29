/* Ghidra-generated inspection pseudocode, not original source or a buildable reconstruction. module=nomouse-relocated-file20 sha256=ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f */
/* C unavailable for 0000:0000; see assembly/0000_0000.asm and decompile_attempts.jsonl. */
/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:00fe FUN_0000_00fe
 * Signature and identifiers may be inferred. Body: 0000:00fe-0000:01da
 * Decompiler message: 
 */

/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far FUN_0000_00fe(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 in_AX;
  uint uVar3;
  undefined2 in_CX;
  int iVar4;
  undefined2 in_DX;
  undefined2 in_BX;
  undefined2 unaff_BP;
  undefined2 unaff_SI;
  undefined2 *puVar5;
  undefined2 unaff_DI;
  undefined2 *puVar6;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte in_CF;
  undefined1 uVar7;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_OF;
  byte in_NT;
  
                    /* WARNING: Read-only address (ram,0x0000010f) is written */
                    /* WARNING: Read-only address (ram,0x0000011a) is written */
                    /* WARNING: Read-only address (ram,0x0000011c) is written */
                    /* WARNING: Read-only address (ram,0x00000120) is written */
                    /* WARNING: Read-only address (ram,0x00000124) is written */
                    /* WARNING: Read-only address (ram,0x00000128) is written */
                    /* WARNING: Read-only address (ram,0x0000012c) is written */
                    /* WARNING: Read-only address (ram,0x00000130) is written */
  DAT_0000_3efd =
       (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | 0x200 | (uint)(in_TF & 1) * 0x100 |
       (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 | (uint)(in_AF & 1) * 0x10 |
       (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1);
  DAT_0000_3efb = 0;
  puVar6 = (undefined2 *)0x96;
  puVar5 = (undefined2 *)0x0;
  DAT_0000_0090 = (undefined1 *)register0x00000010;
  DAT_0000_0092 = unaff_SS;
  DAT_0000_0094 = in_AX;
  uRam0000010f = unaff_DS;
  uRam0000011a = unaff_ES;
  uRam0000011c = in_BX;
  uRam00000120 = in_CX;
  uRam00000124 = in_DX;
  uRam00000128 = unaff_SI;
  uRam0000012c = unaff_DI;
  uRam00000130 = unaff_BP;
  for (iVar4 = 0x12; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar2 = *puVar1;
  }
  puVar5 = (undefined2 *)0x80;
  for (iVar4 = 4; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar2 = *puVar1;
  }
  DAT_0000_3ef9 = 0x1557;
  DAT_0000_3ef7 = 0x15a;
  FUN_0000_2fbc();
  uVar7 = 0;
  s_NOMOUSE_SP_0000_0003[9] = '\x18';
  s_NOMOUSE_SP_0000_0003[10] = ')';
  _nomouse_relocated_file20_entry = 0x2d37;
  uRam00000010 = 0x2d3a;
  uRam00000018 = 0x2d08;
  uRam00000020 = 0x2d3f;
  s_NOMOUSE_SP_0000_0003[0xb] = '\0';
  s_NOMOUSE_SP_0000_0003[0xc] = '\0';
  uRam00000002 = 0;
  uRam00000012 = 0;
  uRam0000001a = 0;
  uRam00000022 = 0;
                    /* WARNING: Read-only address (ram,0x0000013a) is written */
  uRam0000013a = 0;
  DAT_0000_3ef7 = 0x19e;
  FUN_0000_2ed2();
  DAT_0000_3ef7 = 0x1a4;
  FUN_0000_2ef7();
  DAT_0000_3ef7 = 0x1a7;
  FUN_0000_308e();
  DAT_0000_3ef7 = 0x1aa;
  FUN_0000_30e3();
  DAT_0000_3ef7 = 0x1ad;
  FUN_0000_124c();
  DAT_0000_3ef7 = 0;
  if ((bool)uVar7) {
    FUN_0000_2d94();
    return;
  }
  DAT_0000_3ef7 = 0x1ba;
  FUN_0000_13f1();
  DAT_0000_3ef7 = 0x1bd;
  FUN_0000_12cf();
  uVar3 = 0x3d12;
  if (cRam0000005f == '\0') {
    uVar3 = 0x3d00;
  }
  DAT_0000_3ef7 = 0;
  DAT_0000_3ef5 = CONCAT11((char)(uVar3 % 0),(char)(uVar3 / 0));
  DAT_0000_3ef3 = (undefined2 *)&DAT_0000_3ef5;
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:124c FUN_0000_124c
 * Signature and identifiers may be inferred. Body: 0000:124c-0000:12bf
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_124c(void)

{
  code *pcVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined2 unaff_DS;
  undefined1 uVar5;
  
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  FUN_0000_1407();
  if (*(char *)0x1df == '\x01') {
LAB_0000_12ac:
    FUN_0000_143f();
    FUN_0000_1428();
    return;
  }
  iVar3 = 0;
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if (iVar3 != 0) {
    ((char *)s_Checking_CD_ROM__This_will_take_1_0000_11be)[0x51] = (char)iVar3;
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    uVar4 = 0;
    uVar5 = false;
    uVar2 = (uint)(byte)((char *)s_Checking_CD_ROM__This_will_take_1_0000_11be)[0x51];
    do {
      FUN_0000_12fb();
      FUN_0000_1320();
      if (!(bool)uVar5) goto LAB_0000_12ac;
      uVar5 = 0xfffa < uVar4;
      uVar4 = uVar4 + 5;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
  FUN_0000_1428();
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:12cf FUN_0000_12cf
 * Signature and identifiers may be inferred. Body: 0000:12cf-0000:12fa
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_12cf(void)

{
  code *pcVar1;
  undefined2 unaff_DS;
  bool bVar2;
  
  *(undefined1 *)0x1ee = 0;
  if (DAT_0000_2f82 != '\0') {
    bVar2 = 0xbe < *(byte *)0x1f6;
    *(char *)s_x__AUTORUN_INF_0000_12c0 = *(byte *)0x1f6 + 0x41;
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    if (!bVar2) {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
      *(undefined1 *)0x1ee = 1;
    }
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:12fb FUN_0000_12fb
 * Signature and identifiers may be inferred. Body: 0000:12fb-0000:131f
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_12fb(void)

{
  int in_BX;
  int unaff_SI;
  int iVar1;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  undefined2 uVar2;
  
  *(undefined1 *)0x1f6 = ((undefined *)&DAT_0000_1210)[in_BX];
  *(undefined1 *)0x201 = ((undefined *)&DAT_0000_121a)[unaff_SI];
  FUN_0000_13b1();
  uVar2 = (undefined2)((ulong)*(undefined4 *)((undefined *)&DAT_0000_121b + unaff_SI) >> 0x10);
  iVar1 = (int)*(undefined4 *)((undefined *)&DAT_0000_121b + unaff_SI);
  *(undefined2 *)0x1f8 = *(undefined2 *)(iVar1 + 6);
  *(undefined2 *)0x1fa = uVar2;
  *(undefined2 *)0x1fc = *(undefined2 *)(iVar1 + 8);
  *(undefined2 *)0x1fe = uVar2;
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:1320 FUN_0000_1320
 * Signature and identifiers may be inferred. Body: 0000:1320-0000:137d
 * Decompiler message: 
 */

undefined2 __cdecl16near FUN_0000_1320(void)

{
  code *pcVar1;
  uint uVar2;
  undefined2 uVar3;
  byte in_CL;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined1 uVar8;
  bool bVar9;
  undefined2 uVar10;
  
  uVar4 = (uint)in_CL;
  uVar8 = 0xbe < in_CL;
  s_x__LASERLOK_LASERLOK_IN_0000_30bc[0] = in_CL + 0x41;
  iVar6 = 10;
  iVar7 = 3;
  uVar2 = uRam000001f2;
  uVar5 = uRam000001f4;
  do {
    while( true ) {
      FUN_0000_137e(iVar6,uVar5,uVar4);
      if ((bool)uVar8) break;
      bVar9 = 0xfffe < uVar2;
      uVar2 = uVar2 + 1;
      uVar8 = CARRY2(uVar5,(uint)bVar9);
      uVar5 = uVar5 + bVar9;
      iVar6 = iVar6 + -1;
      if (iVar6 == 0) {
        uVar10 = 0;
        iVar6 = 5;
        do {
          pcVar1 = (code *)swi(0x21);
          uVar3 = (*pcVar1)(uVar4,uVar10);
          if (!(bool)uVar8) {
            pcVar1 = (code *)swi(0x21);
            (*pcVar1)();
            return 0;
          }
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
        return uVar3;
      }
    }
    iVar7 = iVar7 + -1;
    uVar8 = true;
  } while (iVar7 != 0);
  return 1;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:137e FUN_0000_137e
 * Signature and identifiers may be inferred. Body: 0000:137e-0000:13b0
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_137e(void)

{
  code *pcVar1;
  undefined2 in_AX;
  undefined2 in_DX;
  undefined2 unaff_DS;
  undefined1 in_CF;
  
  *(undefined2 *)0x214 = in_AX;
  *(undefined2 *)0x216 = in_DX;
  *(undefined2 *)0x20e = 0x21e;
  *(undefined2 *)0x210 = 0;
  *(undefined2 *)0x212 = 1;
  *(undefined2 *)0x203 = 0;
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if ((!(bool)in_CF) && ((*(uint *)0x203 & 0x8000) == 0)) {
    return;
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:13b1 FUN_0000_13b1
 * Signature and identifiers may be inferred. Body: 0000:13b1-0000:13e8
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_13b1(void)

{
  char *pcVar1;
  char *pcVar2;
  undefined4 *puVar3;
  int iVar4;
  int unaff_SI;
  char *pcVar5;
  char *pcVar6;
  undefined4 *puVar7;
  undefined2 uVar8;
  undefined2 unaff_DS;
  bool bVar9;
  
  puVar3 = *(undefined4 **)((undefined *)&DAT_0000_121b + unaff_SI);
  pcVar6 = (char *)0x13e9;
  iVar4 = 8;
  pcVar5 = (char *)((int)(undefined4 *)puVar3 + 10);
  bVar9 = pcVar5 == (char *)0x0;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    pcVar2 = pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar9 = *pcVar1 == *pcVar2;
  } while (bVar9);
  uVar8 = (undefined2)((ulong)*puVar3 >> 0x10);
  puVar7 = (undefined4 *)(undefined4 *)*puVar3;
  if (bVar9) {
    while (*(int *)(puVar7 + 1) != -0x3800) {
      puVar3 = puVar7;
      puVar7 = (undefined4 *)(undefined4 *)*puVar3;
      uVar8 = (undefined2)((ulong)*puVar3 >> 0x10);
    }
    *(undefined4 **)((undefined *)&DAT_0000_121b + unaff_SI) = puVar7;
    *(undefined2 *)((undefined *)&DAT_0000_121d + unaff_SI) = uVar8;
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:13f1 FUN_0000_13f1
 * Signature and identifiers may be inferred. Body: 0000:13f1-0000:1401
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_13f1(void)

{
  code *pcVar1;
  byte bVar2;
  
  pcVar1 = (code *)swi(0x10);
  bVar2 = (*pcVar1)();
  if (bVar2 < 4) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:1407 FUN_0000_1407
 * Signature and identifiers may be inferred. Body: 0000:1407-0000:1427
 * Decompiler message: 
 */

undefined2 __cdecl16near FUN_0000_1407(void)

{
  undefined2 in_AX;
  
  DAT_0000_1403 = s_NOMOUSE_SP_0000_0003._9_2_;
  DAT_0000_1405 = s_NOMOUSE_SP_0000_0003._11_2_;
  s_NOMOUSE_SP_0000_0003[9] = '\x02';
  s_NOMOUSE_SP_0000_0003[10] = '\x14';
  s_NOMOUSE_SP_0000_0003[0xb] = '\0';
  s_NOMOUSE_SP_0000_0003[0xc] = '\0';
  return in_AX;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:1428 FUN_0000_1428
 * Signature and identifiers may be inferred. Body: 0000:1428-0000:143e
 * Decompiler message: 
 */

undefined2 __cdecl16near FUN_0000_1428(void)

{
  undefined2 in_AX;
  
  s_NOMOUSE_SP_0000_0003._9_2_ = DAT_0000_1403;
  s_NOMOUSE_SP_0000_0003._11_2_ = DAT_0000_1405;
  return in_AX;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:143f FUN_0000_143f
 * Signature and identifiers may be inferred. Body: 0000:143f-0000:1461
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_143f(void)

{
  code *pcVar1;
  char cVar2;
  int iVar3;
  undefined2 unaff_DS;
  bool bVar4;
  
  pcVar1 = (code *)swi(0x21);
  cVar2 = (*pcVar1)();
  if (cVar2 == *(char *)0x1f6) {
    iVar3 = 10;
    do {
      bVar4 = false;
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
      if (!bVar4) {
        return;
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    *(undefined2 *)0x1480 = 0xffff;
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2d5f FUN_0000_2d5f
 * Signature and identifiers may be inferred. Body: 0000:2d5f-0000:2d93
 * Decompiler message: 
 */

undefined2 __cdecl16near FUN_0000_2d5f(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 in_AX;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  
  puVar4 = (undefined2 *)0x96;
  puVar5 = (undefined2 *)0x0;
  for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  puVar5 = (undefined2 *)0x80;
  for (iVar3 = 4; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  if (cRam000000c4 != -1) {
    out(0x21,0);
  }
  return in_AX;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2d94 FUN_0000_2d94
 * Signature and identifiers may be inferred. Body: 0000:2d94-0000:2de4
 * Decompiler message: 
 */

/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * __cdecl16far FUN_0000_2d94(void)

{
  undefined1 *puVar1;
  code *pcVar2;
  undefined2 uVar3;
  int iVar4;
  undefined1 *puVar5;
  
  FUN_0000_2d5f();
  puVar5 = (undefined1 *)0x153;
  for (iVar4 = 0x2c4e; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar1 = 0;
  }
  FUN_0000_331e();
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  FUN_0000_2fa8();
  uVar3 = DAT_0000_0092;
  iVar4 = DAT_0000_0090;
  _DAT_d000_b42f = 0x21cd;
  *(undefined2 *)(DAT_0000_0090 + -2) = 0xdb33;
  *(undefined2 *)(iVar4 + -4) = 0xff;
  return (undefined *)&DAT_0000_4cff;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2de5 FUN_0000_2de5
 * Signature and identifiers may be inferred. Body: 0000:2de5-0000:2df1
 * Decompiler message: 
 */

void FUN_0000_2de5(void)

{
  undefined1 in_AL;
  uint uVar1;
  byte bVar2;
  int unaff_SI;
  undefined2 unaff_DS;
  
  uVar1 = CONCAT11(in_AL,in_AL) & 0xfff;
  uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 >> 4) | 0x3030;
  if (0x39 < (byte)uVar1) {
    uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 + 7);
  }
  bVar2 = (byte)(uVar1 >> 8);
  if (0x39 < bVar2) {
    uVar1 = CONCAT11(bVar2 + 7,(char)uVar1);
  }
  *(uint *)(unaff_SI + 2) = uVar1;
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2df2 FUN_0000_2df2
 * Signature and identifiers may be inferred. Body: 0000:2df2-0000:2e12
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2df2(void)

{
  undefined1 in_AL;
  uint uVar1;
  byte bVar2;
  uint *unaff_SI;
  undefined2 unaff_DS;
  
  uVar1 = CONCAT11(in_AL,in_AL) & 0xfff;
  uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 >> 4) | 0x3030;
  if (0x39 < (byte)uVar1) {
    uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 + 7);
  }
  bVar2 = (byte)(uVar1 >> 8);
  if (0x39 < bVar2) {
    uVar1 = CONCAT11(bVar2 + 7,(char)uVar1);
  }
  *unaff_SI = uVar1;
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2ed2 FUN_0000_2ed2
 * Signature and identifiers may be inferred. Body: 0000:2ed2-0000:2ef6
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2ed2(void)

{
  code *pcVar1;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if (!(bool)in_CF) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    DAT_0000_2ed1 = 1;
    return;
  }
  DAT_0000_2ed1 = 0;
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2ef7 FUN_0000_2ef7
 * Signature and identifiers may be inferred. Body: 0000:2ef7-0000:2f7f
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2ef7(void)

{
  char *pcVar1;
  code *pcVar2;
  char *unaff_DI;
  undefined1 uVar3;
  
  if (DAT_0000_2ed1 != '\0') {
    uVar3 = unaff_DI < (char *)0x2ea1;
    if (unaff_DI == (char *)0x2ea1) {
      FUN_0000_2de5();
      FUN_0000_2df2();
      FUN_0000_2df2();
      FUN_0000_2df2();
      FUN_0000_2df2();
      uVar3 = 0;
      FUN_0000_2df2();
    }
    pcVar2 = (code *)swi(0x21);
    (*pcVar2)();
    if (!(bool)uVar3) {
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      do {
        pcVar1 = unaff_DI;
        unaff_DI = unaff_DI + 1;
      } while (*pcVar1 != '\0');
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
    }
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2fa8 FUN_0000_2fa8
 * Signature and identifiers may be inferred. Body: 0000:2fa7-0000:2fbb
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2fa8(void)

{
  code *pcVar1;
  
  if (DAT_0000_2f80 == '\x01') {
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    DAT_0000_2f80 = 0;
    return;
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2fbc FUN_0000_2fbc
 * Signature and identifiers may be inferred. Body: 0000:2fbc-0000:2fe1
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2fbc(void)

{
  code *pcVar1;
  byte bVar2;
  char cVar3;
  
  cVar3 = '\0';
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if (cVar3 != '\0') {
    DAT_0000_2f81 = 1;
    pcVar1 = (code *)swi(0x21);
    bVar2 = (*pcVar1)();
    if (6 < bVar2) {
      DAT_0000_2f82 = 1;
    }
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:308e FUN_0000_308e
 * Signature and identifiers may be inferred. Body: 0000:308e-0000:30bb
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_308e(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  code *pcVar3;
  uint uVar4;
  undefined2 in_BX;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  puVar5 = (undefined1 *)0x81;
  uVar4 = (uint)*(byte *)0x80;
  if (0x12 < uVar4) {
    uVar4 = 0x13;
  }
  cRam0000307a = (char)uVar4;
  puVar6 = (undefined1 *)0x307b;
  if (cRam0000307a != '\0') {
    do {
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      puVar2 = puVar6;
      puVar6 = puVar6 + 1;
      *puVar2 = *puVar1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:30e3 FUN_0000_30e3
 * Signature and identifiers may be inferred. Body: 0000:30e3-0000:311d
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_30e3(void)

{
  char *pcVar1;
  char *pcVar2;
  code *pcVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 unaff_DS;
  undefined1 uVar7;
  
  if (*(char *)0x5f == '\x01') {
    iVar4 = 5;
    uVar7 = 0;
    while( true ) {
      pcVar3 = (code *)swi(0x21);
      (*pcVar3)();
      if (!(bool)uVar7) break;
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) {
        return;
      }
    }
    pcVar3 = (code *)swi(0x21);
    (*pcVar3)();
    pcVar5 = (char *)s_C__NOMOUSE_SP_0000_30d4;
    pcVar6 = (char *)s_NOMOUSE_SP_0000_0003;
    for (iVar4 = 0xe; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2 = pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar1 = pcVar5;
      pcVar5 = pcVar5 + 1;
      *pcVar2 = *pcVar1;
    }
    *(undefined1 *)0x30e2 = 1;
  }
  return;
}


/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:331e FUN_0000_331e
 * Signature and identifiers may be inferred. Body: 0000:331e-0000:3344
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_331e(void)

{
  code *pcVar1;
  int in_CX;
  undefined2 unaff_DS;
  
  if (in_CX != 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    *(undefined1 *)0xc6 = 1;
  }
  return;
}


