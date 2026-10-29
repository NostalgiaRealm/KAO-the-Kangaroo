// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402603

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0048bb40(float param_1,float param_2,float param_3,float param_4,float param_5,
                      float param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  float in_stack_00000028;
  float in_stack_0000002c;
  float in_stack_00000030;
  undefined4 in_stack_0000003c;
  int in_stack_0000004c;
  undefined4 auStack_a8 [23];
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  char *pcStack_2c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  piVar1 = &DAT_0058d5c0;
  iVar3 = 0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar3 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar3 * 0xe0) = iVar3;
      if (DAT_005ab27c < iVar3) {
        DAT_005ab27c = iVar3;
      }
      *(short *)(iVar3 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0048bb74;
    }
    piVar1 = piVar1 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x48bb6e;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_0048bb74:
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_38 = 0x1e;
  puStack_3c = &LAB_0040250e;
  puStack_40 = &LAB_00402612;
  param_2 = param_5;
  in_stack_0000002c = param_5;
  param_1 = param_4;
  param_3 = param_6;
  in_stack_00000028 = param_4;
  in_stack_00000030 = param_6;
  puVar5 = auStack_a8;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar2 = 0x1a; puVar4 = puVar4 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 2;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x1e,1);
  fStack_c = param_1 - _DAT_004c74f0;
  *(undefined4 *)(&DAT_0058d630 + iVar3 * 0xe0) = in_stack_0000003c;
  fStack_8 = param_2 - _DAT_004c74f0;
  fStack_4 = param_3 - _DAT_004c74f0;
  fStack_18 = param_1 + _DAT_004c74f0;
  fStack_14 = param_2 + _DAT_004c74f0;
  fStack_10 = param_3 + _DAT_004c74f0;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar3 * 0x38],&fStack_c,&fStack_18);
  if (in_stack_0000004c != 0) {
    pcStack_2c = (char *)0x48bcac;
    uStack_30 = thunk_FUN_00499e10();
    pcStack_2c = (char *)&param_1;
    (&DAT_0058d640)[iVar3 * 0x38] = uStack_30;
    uStack_34 = 0x48bcbd;
    thunk_FUN_00499f90();
    puStack_40 = (undefined1 *)(&DAT_0058d640)[iVar3 * 0x38];
    uStack_34 = 0x42800000;
    uStack_38 = 0x44000000;
    puStack_3c = (undefined1 *)0x42800000;
    uStack_44 = 0x48bcd8;
    thunk_FUN_00499f20();
    uStack_48 = (&DAT_0058d640)[iVar3 * 0x38];
    uStack_44 = 0x43000000;
    uStack_4c = 0x48bce9;
    thunk_FUN_00499f60();
  }
  return iVar3;
}


