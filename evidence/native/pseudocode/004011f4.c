// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004011f4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00484820(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  float10 fVar6;
  undefined4 in_stack_0000001c;
  undefined4 in_stack_00000020;
  undefined4 in_stack_00000024;
  undefined4 auStack_110 [19];
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 *puStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined4 *puStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 *puStack_98;
  char *pcStack_94;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_20;
  
  fStack_5c = DAT_00578d24;
  fStack_58 = DAT_00578d28;
  fStack_54 = DAT_00578d2c;
  fStack_50 = DAT_00578d24;
  fStack_4c = DAT_00578d28;
  fStack_48 = DAT_00578d2c;
  pcStack_94 = (char *)0x484858;
  fVar6 = (float10)thunk_FUN_004991f0();
  fStack_5c = (float)((float10)fStack_5c - fVar6 * (float10)_DAT_004c72b0);
  pcStack_94 = (char *)0x48486b;
  fVar6 = (float10)thunk_FUN_004991f0();
  fStack_54 = (float)((float10)fStack_54 - fVar6 * (float10)_DAT_004c72b0);
  pcStack_94 = (char *)0x48487e;
  fVar6 = (float10)thunk_FUN_004991f0();
  fStack_58 = (float)((float10)fStack_58 - ((float10)_DAT_004c7134 - fVar6 * (float10)_DAT_004c74b0)
                     );
  pcStack_94 = (char *)0x484897;
  fVar6 = (float10)thunk_FUN_004991f0();
  fStack_50 = (float)(fVar6 * (float10)_DAT_004c72b0 + (float10)fStack_50);
  pcStack_94 = (char *)0x4848aa;
  fVar6 = (float10)thunk_FUN_004991f0();
  puStack_98 = &uStack_68;
  pcStack_94 = (char *)0x0;
  uStack_9c = 5;
  fStack_4c = (float)in_stack_00000020;
  uStack_20 = 0;
  uStack_34 = 8;
  uStack_30 = 1;
  fStack_48 = (float)(fVar6 * (float10)_DAT_004c72b0 + (float10)fStack_48);
  uStack_28 = 1;
  uStack_a0 = 0x4848ee;
  FUN_00477a10();
  uStack_68 = in_stack_0000001c;
  puStack_a4 = &uStack_68;
  uStack_a0 = 0;
  puStack_a8 = (undefined1 *)0x6;
  uStack_64 = in_stack_00000020;
  uStack_60 = in_stack_00000024;
  uStack_34 = 0x20;
  uStack_30 = 0xf0;
  uStack_2c = 0x2d;
  uStack_ac = 0x484935;
  FUN_00477a10();
  param_1 = in_stack_0000001c;
  param_2 = in_stack_00000020;
  param_3 = in_stack_00000024;
  iVar1 = 0;
  piVar2 = &DAT_0058d5c0;
  do {
    if (*piVar2 == 0) {
      (&DAT_0058d5c0)[iVar1 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar1 * 0xe0) = iVar1;
      if (DAT_005ab27c < iVar1) {
        DAT_005ab27c = iVar1;
      }
      *(short *)(iVar1 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_00484991;
    }
    piVar2 = piVar2 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_94 = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_98 = (undefined4 *)0x48498b;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_00484991:
  pcStack_94 = (char *)0x0;
  puStack_98 = (undefined4 *)0x0;
  uStack_9c = 0;
  uStack_a0 = 0x10;
  puStack_a4 = (undefined4 *)&LAB_00401d8e;
  puStack_a8 = &LAB_004014b5;
  puVar5 = auStack_110;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,0x10,0x10);
  *(undefined4 *)(&DAT_0058d62c + iVar1 * 0xe0) = 0x80;
  uStack_74 = 0xc7800880;
  uStack_70 = 0xc7800880;
  uStack_6c = 0xc7800880;
  uStack_80 = 0x47800880;
  uStack_7c = 0x47800880;
  uStack_78 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_74,&uStack_80);
  pcStack_94 = (char *)0x0;
  puStack_98 = (undefined4 *)0x0;
  uStack_9c = 0;
  uStack_a0 = 0;
  puStack_a4 = (undefined4 *)0x0;
  puStack_a8 = (undefined1 *)DAT_0058d134;
  uStack_ac = 0x484a55;
  thunk_FUN_0049e620();
  uStack_ac = 0;
  uStack_b0 = 0;
  uStack_b4 = 0x43fa0000;
  puStack_bc = &param_1;
  uStack_b8 = 0x43800000;
  uStack_c0 = DAT_0058d0e4;
  uStack_c4 = 0x484a77;
  thunk_FUN_0049e620();
  return iVar1;
}


