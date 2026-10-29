/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00441a40 reviewed_ilt_target_00441a40
 * Signature and identifiers may be inferred. Body: 00441a40-00441a7b
 * Decompiler message: 
 */

uint reviewed_ilt_target_00441a40(undefined4 param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0xffffffff;
  if (DAT_00546db4 != 0) {
    puVar1 = &DAT_00549ee0;
    iVar2 = DAT_00546db4;
    do {
      uVar3 = *puVar1;
      if (puVar1[2] != 0) {
        uVar3 = ~uVar3;
      }
      uVar4 = uVar4 & uVar3;
      puVar1 = puVar1 + 3;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if ((uVar4 & 0xf) == 0) {
    thunk_FUN_0043ffd0(param_1);
  }
  return uVar4 & 0xf;
}

