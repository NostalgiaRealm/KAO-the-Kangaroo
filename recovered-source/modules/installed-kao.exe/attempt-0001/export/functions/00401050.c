/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401050 thunk_FUN_004914b0
 * Signature and identifiers may be inferred. Body: 00401050-00401054
 * Decompiler message: 
 */

int thunk_FUN_004914b0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStack_9c [26];
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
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
      goto LAB_004914e6;
    }
    piVar2 = piVar2 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x4914e0;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_004914e6:
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0x280;
  puStack_30 = &LAB_0040164f;
  puStack_34 = &LAB_00402bad;
  puVar5 = auStack_9c;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar1 * 0xe0) = 1;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,0x280,1);
  *(undefined4 *)(&DAT_0058d680 + iVar1 * 0xe0) = 1;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&param_1);
  return iVar1;
}

