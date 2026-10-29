/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004019d8 reviewed_ilt_target_004300d0
 * Signature and identifiers may be inferred. Body: 004019d8-004019dc
 * Decompiler message: 
 */

void reviewed_ilt_target_004300d0(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = 0;
  if (0 < DAT_005a95a8) {
    do {
      iVar1 = *(int *)(DAT_00526218 + iVar2 * 4);
      if (iVar1 == 0) {
        uVar3 = 1;
LAB_00430100:
        thunk_FUN_00491640(iVar2,uVar3);
      }
      else if (iVar1 == 1) {
        thunk_FUN_004916c0(iVar2);
      }
      else if (iVar1 == 2) {
        uVar3 = 0;
        goto LAB_00430100;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < DAT_005a95a8);
  }
  return;
}

