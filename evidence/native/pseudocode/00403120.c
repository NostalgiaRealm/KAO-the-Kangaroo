// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00403120

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00483be0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  int *piVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  float in_stack_0000001c;
  float in_stack_00000020;
  float in_stack_00000024;
  undefined4 auStack_c0 [24];
  undefined4 uStack_60;
  char *pcStack_5c;
  undefined1 *puStack_58;
  float *pfStack_54;
  float fStack_50;
  float fStack_4c;
  undefined4 uStack_48;
  char *pcStack_44;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar4 = 0;
  piVar7 = &DAT_0058d5c0;
  do {
    if (*piVar7 == 0) {
      (&DAT_0058d5c0)[iVar4 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar4 * 0xe0) = iVar4;
      if (DAT_005ab27c < iVar4) {
        DAT_005ab27c = iVar4;
      }
      *(short *)(iVar4 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_00483c16;
    }
    piVar7 = piVar7 + 0x38;
    iVar4 = iVar4 + 1;
  } while ((int)piVar7 < 0x5a95c0);
  pcStack_44 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_48 = 0x483c10;
  thunk_FUN_0042ec60();
  iVar4 = -1;
LAB_00483c16:
  fVar1 = in_stack_00000010 - in_stack_0000001c;
  fVar2 = in_stack_00000014 - in_stack_00000020;
  *(undefined4 *)(&DAT_0058d638 + iVar4 * 0xe0) = 3;
  fVar3 = in_stack_00000018 - in_stack_00000024;
  pcStack_44 = (char *)0x483c75;
  uVar5 = __ftol();
  if (0x10 < uVar5) {
    uVar5 = 0x10;
  }
  pcStack_44 = (char *)0x0;
  uStack_48 = 0;
  fStack_4c = 0.0;
  pfStack_54 = (float *)thunk_FUN_00483500;
  puStack_58 = &LAB_00401d43;
  puVar10 = auStack_c0;
  puVar9 = (undefined4 *)register0x00000010;
  fStack_50 = (float)uVar5;
  for (iVar8 = 0x1a; puVar9 = puVar9 + 1, iVar8 != 0; iVar8 = iVar8 + -1) {
    *puVar10 = *puVar9;
    puVar10 = puVar10 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar4 * 0x38,uVar5,1);
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar4 * 0x38],&uStack_c,&uStack_18);
  pcStack_44 = (char *)0x0;
  uStack_48 = 0;
  fStack_24 = (in_stack_0000001c + in_stack_00000010) * _DAT_004c714c;
  fStack_20 = (in_stack_00000020 + in_stack_00000014) * _DAT_004c714c;
  fStack_1c = (in_stack_00000024 + in_stack_00000018) * _DAT_004c714c;
  fStack_4c = SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3) * (float)_DAT_004c76c0;
  pfStack_54 = &fStack_24;
  fStack_50 = SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3) * (float)_DAT_004c7470;
  puStack_58 = (undefined1 *)0x1;
  pcStack_5c = s_engine_flamer_004de114;
  uStack_60 = 0x483dff;
  puStack_58 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_5c = (char *)0x483e08;
  uVar6 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar4 * 0xe0) = uVar6;
  return iVar4;
}


