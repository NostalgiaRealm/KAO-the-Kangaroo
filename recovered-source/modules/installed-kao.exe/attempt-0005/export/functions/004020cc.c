/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020cc reviewed_ilt_target_00406500
 * Signature and identifiers may be inferred. Body: 004020cc-004020d0
 * Decompiler message: 
 */

void reviewed_ilt_target_00406500(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_00635798 != 0) {
    iVar1 = 0;
    do {
      uVar2 = uVar2 + 1;
      *(undefined4 *)(iVar1 + 0x60 + DAT_00635794) = 1;
      iVar1 = iVar1 + 0x200;
    } while (uVar2 < DAT_00635798);
  }
  return;
}

