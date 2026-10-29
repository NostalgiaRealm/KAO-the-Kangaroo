/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401aaa thunk_FUN_004809e0
 * Signature and identifiers may be inferred. Body: 00401aaa-00401aae
 * Decompiler message: 
 */

int thunk_FUN_004809e0(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 auStack_a8 [25];
  undefined4 uStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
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
  
  iVar1 = 0;
  piVar3 = &DAT_0058d5c0;
  do {
    if (*piVar3 == 0) {
      (&DAT_0058d5c0)[iVar1 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar1 * 0xe0) = iVar1;
      if (DAT_005ab27c < iVar1) {
        DAT_005ab27c = iVar1;
      }
      *(short *)(iVar1 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_00480a16;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x480a10;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_00480a16:
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_38 = 0x10;
  pcStack_3c = thunk_FUN_004805b0;
  puStack_40 = &LAB_0040218a;
  puVar6 = auStack_a8;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar1 * 0xe0) = 2;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,0x10,1);
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&uStack_18);
  pcStack_3c = (code *)&stack0x00000004;
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0x44000000;
  uStack_38 = 0x43000000;
  puStack_40 = (undefined1 *)DAT_0058d110;
  uStack_44 = 0x480ae4;
  uVar2 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar1 * 0xe0) = uVar2;
  return iVar1;
}

