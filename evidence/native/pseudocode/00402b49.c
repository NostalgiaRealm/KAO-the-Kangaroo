// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b49

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047e300(float param_1,float param_2,float param_3)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  float10 fVar7;
  float in_stack_0000001c;
  float in_stack_00000020;
  float in_stack_00000024;
  float fStack00000028;
  uint in_stack_00000038;
  uint in_stack_0000003c;
  int in_stack_00000044;
  uint in_stack_0000004c;
  undefined4 auStack_118 [26];
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  float *pfStack_a0;
  uint *puStack_9c;
  int iStack_88;
  uint auStack_84 [3];
  float fStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  undefined4 uStack_20;
  
  auStack_84[0] = in_stack_0000003c;
  auStack_84[1] = 0;
  fStack00000028 = (float)in_stack_0000003c;
  if (in_stack_00000038 < 3) {
    puStack_9c = (uint *)s_Electricity_should_have_more_tha_004de03c;
    pfStack_a0 = (float *)0x47e343;
    thunk_FUN_0042ec60();
  }
  iStack_88 = 0;
  piVar3 = &DAT_0058d5c0;
  do {
    if (*piVar3 == 0) {
      (&DAT_0058d5c0)[iStack_88 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_88 * 0xe0) = iStack_88;
      if (DAT_005ab27c < iStack_88) {
        DAT_005ab27c = iStack_88;
      }
      *(short *)(iStack_88 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047e37d;
    }
    piVar3 = piVar3 + 0x38;
    iStack_88 = iStack_88 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  puStack_9c = (uint *)s_Internal_Error__cannot_create_pa_004ddf24;
  pfStack_a0 = (float *)0x47e36e;
  thunk_FUN_0042ec60();
  iStack_88 = -1;
LAB_0047e37d:
  auStack_84[0] = in_stack_0000004c & 0xff;
  if (auStack_84[0] == 2) {
    fStack_78 = fStack00000028 + fStack00000028;
    param_2 = in_stack_00000020;
    puStack_9c = (uint *)0x47e3ce;
    fVar7 = (float10)thunk_FUN_004991f0();
    param_1 = (float)(((float10)fStack00000028 - fVar7 * (float10)fStack_78) +
                     (float10)in_stack_0000001c);
    puStack_9c = (uint *)0x47e3ec;
    fVar7 = (float10)thunk_FUN_004991f0();
    param_3 = (float)(((float10)fStack00000028 - fVar7 * (float10)fStack_78) +
                     (float10)in_stack_00000024);
  }
  puStack_9c = (uint *)0x1;
  pfStack_a0 = (float *)0x0;
  uStack_a4 = 0;
  uStack_a8 = 0;
  puStack_ac = &LAB_00401dc0;
  puStack_b0 = &LAB_00402ee6;
  puVar6 = auStack_118;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  iVar4 = iStack_88 * 0xe0;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iStack_88 * 0x38,1,1);
  *(undefined4 *)(iVar4 + 0x58d5b0) = *(undefined4 *)(iVar4 + 0x58d5ac);
  (&DAT_0058d5a8)[iStack_88 * 0x38] = *(undefined4 *)(iVar4 + 0x58d5ac);
  if (in_stack_00000044 != 0) {
    puStack_9c = (uint *)0x47e471;
    uVar2 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iStack_88 * 0x38] = uVar2;
  }
  uVar1 = auStack_84[0];
  if (auStack_84[0] == 1) {
    fStack_64 = DAT_00578d28 + _DAT_004c7118;
    fStack_68 = DAT_00578d24;
    pfStack_a0 = &fStack_68;
    puStack_9c = (uint *)0x0;
    uStack_a4 = 0x10;
    fStack_60 = DAT_00578d2c;
    uStack_20 = 1;
    uStack_a8 = 0x47e4bf;
    uVar2 = FUN_00477a10();
    *(undefined4 *)(&DAT_0058d648 + iVar4) = uVar2;
  }
  if (uVar1 == 2) {
    fStack_68 = param_1;
    pfStack_a0 = &fStack_68;
    puStack_9c = (uint *)0x0;
    uStack_a4 = 0x10;
    fStack_64 = param_2;
    fStack_60 = param_3;
    uStack_20 = 0;
    uStack_a8 = 0x47e507;
    uVar2 = FUN_00477a10();
    *(undefined4 *)(&DAT_0058d648 + iVar4) = uVar2;
  }
  uStack_a4 = (&DAT_0058d610)[iStack_88 * 0x38];
  puStack_9c = auStack_84;
  pfStack_a0 = (float *)&uStack_74;
  uStack_74 = 0xc7800880;
  uStack_70 = 0xc7800880;
  uStack_6c = 0xc7800880;
  auStack_84[0] = 0x47800880;
  auStack_84[1] = 0x47800880;
  auStack_84[2] = 0x47800880;
  uStack_a8 = 0x47e556;
  thunk_FUN_00496c30();
  (&DAT_0058d674)[iStack_88 * 0x38] = 1;
  return iStack_88;
}


