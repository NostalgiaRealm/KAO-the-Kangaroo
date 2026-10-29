/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011d6 thunk_FUN_0047c640
 * Signature and identifiers may be inferred. Body: 004011d6-004011da
 * Decompiler message: 
 */

int thunk_FUN_0047c640(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int in_stack_0000004c;
  undefined4 auStack_a8 [25];
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  char *pcStack_2c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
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
      goto LAB_0047c674;
    }
    piVar1 = piVar1 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x47c66e;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_0047c674:
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_38 = 0x46;
  puStack_3c = &LAB_00402d79;
  puStack_40 = &LAB_00402789;
  puVar6 = auStack_a8;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x46,0x46);
  *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = 0x3c;
  uVar2 = thunk_FUN_00499e10();
  (&DAT_0058d640)[iVar3 * 0x38] = uVar2;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar3 * 0x38],&uStack_c,&uStack_18);
  if (in_stack_0000004c != 99) {
    pcStack_2c = (char *)0x0;
    uStack_30 = 0;
    uStack_34 = 0;
    uStack_38 = 0;
    puStack_3c = (undefined1 *)0x0;
    puStack_40 = (undefined1 *)DAT_0058d0ec;
    uStack_44 = 0x47c750;
    thunk_FUN_0049e620();
  }
  return iVar3;
}

