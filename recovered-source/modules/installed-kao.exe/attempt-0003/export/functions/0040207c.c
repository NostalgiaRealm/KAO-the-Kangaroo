/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040207c thunk_FUN_0048ddc0
 * Signature and identifiers may be inferred. Body: 0040207c-00402080
 * Decompiler message: 
 */

int thunk_FUN_0048ddc0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 auStack_9c [26];
  code *pcStack_34;
  code *pcStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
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
      goto LAB_0048ddf4;
    }
    piVar1 = piVar1 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x48ddee;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_0048ddf4:
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0;
  pcStack_30 = reviewed_ilt_target_0048d690;
  pcStack_34 = thunk_FUN_0048d6b0;
  puVar6 = auStack_9c;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  iVar4 = iVar3 * 0xe0;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0,0);
  *(undefined4 *)(&DAT_0058d62c + iVar4) = 0;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar3 * 0x38],&uStack_c,&param_1);
  pcStack_20 = s_C__Tate_Tatuator_denis_jsrc_part_004ddfc4;
  uStack_24 = 0x1801;
  uStack_28 = 0x100;
  uStack_2c = 0x48deb3;
  uVar2 = thunk_FUN_0049a380();
  *(undefined4 *)(&DAT_0058d678 + iVar4) = uVar2;
  *(undefined4 *)(&DAT_0058d638 + iVar4) = 0;
  return iVar3;
}

