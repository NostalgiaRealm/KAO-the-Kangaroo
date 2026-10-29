/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044a530 reviewed_ilt_target_0044a530
 * Signature and identifiers may be inferred. Body: 0044a530-0044a5a3
 * Decompiler message: 
 */

void reviewed_ilt_target_0044a530(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined1 auStack_400 [1024];
  
  DAT_00557d38 = 0;
  if ((DAT_005581a4 == 0) && (DAT_005581a8 == 0)) {
    iVar2 = -1;
    pcVar3 = &DAT_005581f4;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    if (iVar2 != -2) {
      FUN_004b364e(auStack_400,s__s__i_dw2_004d30ec,&DAT_005581f4,DAT_005582f4);
      thunk_FUN_00443340();
      thunk_FUN_00434c60(0,auStack_400);
      DAT_005581a8 = 1;
    }
  }
  return;
}

