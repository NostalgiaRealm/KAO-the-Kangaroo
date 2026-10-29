/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040119a thunk_FUN_0048be00
 * Signature and identifiers may be inferred. Body: 0040119a-0040119e
 * Decompiler message: 
 */

int thunk_FUN_0048be00(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 in_stack_00000038;
  undefined4 in_stack_0000003c;
  undefined4 in_stack_0000004c;
  undefined4 auStack_90 [16];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  char *pcStack_2c;
  undefined1 *puStack_28;
  undefined *puStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  char *pcStack_14;
  
  iVar4 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar4 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar4 * 0xe0) = iVar4;
      if (DAT_005ab27c < iVar4) {
        DAT_005ab27c = iVar4;
      }
      *(short *)(iVar4 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0048be31;
    }
    piVar1 = piVar1 + 0x38;
    iVar4 = iVar4 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_14 = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_18 = (undefined1 *)0x48be2b;
  thunk_FUN_0042ec60();
  iVar4 = -1;
LAB_0048be31:
  pcStack_14 = (char *)0x0;
  puStack_18 = (undefined1 *)0x0;
  uStack_1c = 0;
  uStack_20 = 1;
  puStack_24 = &DAT_0040267b;
  puStack_28 = &LAB_004031fc;
  puVar6 = auStack_90;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar5 = puVar5 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  iVar3 = iVar4 * 0xe0;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar4 * 0x38,1,0);
  in_stack_00000038 = 0xf;
  in_stack_0000003c = 0;
  in_stack_0000004c = 1;
  uVar2 = FUN_00477a10(0x27,&stack0x00000004,0);
  *(undefined4 *)(iVar3 + 0x58d64c) = uVar2;
  puStack_18 = &stack0x00000004;
  in_stack_00000038 = 0x19;
  pcStack_14 = (char *)0x0;
  uStack_1c = 0x27;
  in_stack_0000003c = 0x96;
  in_stack_0000004c = 0;
  uStack_20 = 0x48bece;
  uVar2 = FUN_00477a10();
  puStack_24 = &stack0x00000004;
  uStack_20 = 0;
  puStack_28 = (undefined1 *)0x27;
  *(undefined4 *)(iVar3 + 0x58d650) = uVar2;
  in_stack_00000038 = 0x23;
  in_stack_0000003c = 300;
  pcStack_2c = (char *)0x48bef1;
  uVar2 = FUN_00477a10();
  puStack_30 = &stack0x00000004;
  pcStack_2c = (char *)0x0;
  uStack_34 = 0x27;
  *(undefined4 *)(iVar3 + 0x58d654) = uVar2;
  in_stack_00000038 = 0x2d;
  in_stack_0000003c = 600;
  in_stack_0000004c = 1;
  uStack_38 = 0x48bf1b;
  uVar2 = FUN_00477a10();
  *(undefined4 *)(iVar3 + 0x58d658) = uVar2;
  puStack_3c = &stack0x00000004;
  uStack_38 = 0;
  uStack_40 = 0x27;
  in_stack_00000038 = 10;
  in_stack_0000003c = 0x30c;
  in_stack_0000004c = 0;
  uStack_44 = 0x48bf45;
  uVar2 = FUN_00477a10();
  puStack_48 = &stack0x00000004;
  uStack_44 = 0;
  uStack_4c = 0x27;
  *(undefined4 *)(iVar3 + 0x58d65c) = uVar2;
  in_stack_00000038 = 0x14;
  in_stack_0000003c = 0x2ee;
  uStack_50 = 0x48bf6e;
  uVar2 = FUN_00477a10();
  puStack_24 = &stack0x00000010;
  *(undefined4 *)(iVar3 + 0x58d660) = uVar2;
  pcStack_14 = (char *)0x0;
  puStack_18 = (undefined1 *)0x0;
  uStack_1c = 0x44160000;
  uStack_20 = 0x41800000;
  puStack_28 = (undefined1 *)0x1;
  pcStack_2c = s_engine_telepb_004de1f4;
  puStack_30 = (undefined1 *)0x48bf93;
  puStack_28 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_2c = (char *)0x48bf9c;
  uVar2 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar3) = uVar2;
  return iVar4;
}

