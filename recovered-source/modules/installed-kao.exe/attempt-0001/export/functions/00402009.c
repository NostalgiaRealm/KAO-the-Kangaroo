/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402009 thunk_FUN_00482860
 * Signature and identifiers may be inferred. Body: 00402009-0040200d
 * Decompiler message: 
 */

int thunk_FUN_00482860(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  undefined4 in_stack_00000038;
  uint in_stack_00000044;
  int in_stack_0000004c;
  undefined4 auStack_b4 [25];
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined4 *puStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  float *pfStack_3c;
  float *pfStack_38;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar3 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar3 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar3 * 0xe0) = iVar3;
      if (DAT_005ab27c < iVar3) {
        DAT_005ab27c = iVar3;
      }
      *(short *)(iVar3 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_00482894;
    }
    piVar1 = piVar1 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pfStack_38 = (float *)s_Internal_Error__cannot_create_pa_004ddf24;
  pfStack_3c = (float *)0x48288e;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_00482894:
  pfStack_38 = (float *)0x0;
  pfStack_3c = (float *)0x0;
  uStack_40 = 0;
  uStack_44 = in_stack_00000038;
  puStack_48 = (undefined4 *)&DAT_004021b7;
  puStack_4c = &LAB_00402f4f;
  iVar6 = iVar3 * 0xe0;
  puVar8 = auStack_b4;
  puVar7 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar7 = puVar7 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar8 = *puVar7;
    puVar8 = puVar8 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar6) = 3;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,in_stack_00000038,1);
  pfStack_38 = (float *)0x4828ec;
  thunk_FUN_004991f0();
  pfStack_38 = (float *)0x4828f7;
  uVar2 = __ftol();
  *(undefined4 *)(&DAT_0058d630 + iVar6) = uVar2;
  if (in_stack_00000044 != 0) {
    pfStack_38 = (float *)0x48290a;
    uVar2 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar3 * 0x38] = uVar2;
  }
  uVar5 = DAT_0057fdec % 10;
  DAT_0057fdec = DAT_0057fdec + 1;
  pfStack_38 = &fStack_18;
  *(uint *)(&DAT_0058d5f8 + iVar6) = *(int *)(&DAT_0058d630 + iVar6) + uVar5 * 2;
  fStack_10 = (float)in_stack_00000044;
  uStack_40 = *(undefined4 *)(&DAT_0058d634 + iVar6);
  pfStack_3c = &fStack_c;
  fStack_c = in_stack_00000010 - fStack_10;
  fStack_8 = in_stack_00000014 - fStack_10;
  fStack_4 = in_stack_00000018 - fStack_10;
  fStack_18 = in_stack_00000010 + fStack_10;
  fStack_14 = in_stack_00000014 + fStack_10;
  fStack_10 = in_stack_00000018 + fStack_10;
  uStack_44 = 0x4829af;
  thunk_FUN_00496c30();
  if (in_stack_0000004c == 1) {
    pfStack_38 = (float *)0x0;
    pfStack_3c = (float *)0x0;
    uStack_40 = 0x44000000;
    puStack_48 = &stack0x00000010;
    uStack_44 = 0;
    puStack_4c = (undefined1 *)(DAT_0058d124 + -1);
    uStack_50 = 0x4829db;
    uVar2 = thunk_FUN_0049e620();
    *(undefined4 *)(&DAT_0058d644 + iVar6) = uVar2;
    return iVar3;
  }
  *(undefined4 *)(&DAT_0058d644 + iVar6) = 0xffffffff;
  return iVar3;
}

