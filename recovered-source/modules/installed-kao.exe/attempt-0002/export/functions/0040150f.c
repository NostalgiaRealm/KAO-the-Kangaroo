/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040150f thunk_FUN_004790a0
 * Signature and identifiers may be inferred. Body: 0040150f-00401513
 * Decompiler message: 
 */

void thunk_FUN_004790a0(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0xd8) != 0) && (param_2 == 0)) {
    *(undefined4 *)(param_1 + 0xdc) = 1;
    return;
  }
  if (DAT_005a95a8 != 0) {
    piVar1 = &DAT_0057fe78;
    iVar2 = DAT_005a95a8;
    do {
      if ((*piVar1 != 0) && (piVar1[1] == *(int *)(param_1 + 0x8c))) {
        *piVar1 = 0;
      }
      piVar1 = piVar1 + 0x23;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (*(int *)(param_1 + 0xd0) != 0) {
    thunk_FUN_0049a740(*(int *)(param_1 + 0xd0),0x369,s_C__Tate_Tatuator_denis_jsrc_part_004ddfc4);
  }
  if (-1 < *(int *)(param_1 + 0x9c)) {
    thunk_FUN_0049e950(*(int *)(param_1 + 0x9c),0);
    *(undefined4 *)(param_1 + 0x9c) = 0xffffffff;
  }
  if (*(int *)(param_1 + 0x9c) == -2) {
    if (DAT_004dc850 != -1) {
      thunk_FUN_0049e950(DAT_004dc850,0);
    }
    if (DAT_004dc854 != -1) {
      thunk_FUN_0049e950(DAT_004dc854,0);
    }
    DAT_004dc850 = -1;
    DAT_004dc854 = -1;
  }
  if (*(int *)(param_1 + 0xa0) != -1) {
    thunk_FUN_004790a0(&DAT_0058d5a8 + *(int *)(param_1 + 0xa0) * 0x38,1);
  }
  piVar1 = (int *)(param_1 + 0xa4);
  iVar2 = 8;
  do {
    if (*piVar1 != -1) {
      thunk_FUN_004790a0(&DAT_0058d5a8 + *piVar1 * 0x38,1);
    }
    piVar1 = piVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  (&DAT_0058d5c0)[*(int *)(param_1 + 0x8c) * 0x38] = 0;
  if ((&DAT_0058d640)[*(int *)(param_1 + 0x8c) * 0x38] != -1) {
    thunk_FUN_00499eb0((&DAT_0058d640)[*(int *)(param_1 + 0x8c) * 0x38]);
    (&DAT_0058d640)[*(int *)(param_1 + 0x8c) * 0x38] = 0xffffffff;
  }
  if ((&DAT_0058d610)[*(int *)(param_1 + 0x8c) * 0x38] != -1) {
    thunk_FUN_00496b10((&DAT_0058d610)[*(int *)(param_1 + 0x8c) * 0x38]);
  }
  (&DAT_0058d610)[*(int *)(param_1 + 0x8c) * 0x38] = 0xffffffff;
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x14),0x395,
                     s_C__Tate_Tatuator_denis_jsrc_part_004ddfc4);
  return;
}

