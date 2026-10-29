/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401be5 thunk_FUN_004ad5c0
 * Signature and identifiers may be inferred. Body: 00401be5-00401be9
 * Decompiler message: 
 */

void thunk_FUN_004ad5c0(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (DAT_00635750 != 0) {
    iVar2 = 0;
    do {
      uVar1 = uVar1 + 1;
      *(undefined1 **)(iVar2 + 0x20 + DAT_00635754) = &LAB_00401cf3;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635750);
  }
  uVar1 = 0;
  if (DAT_00635738 != 0) {
    iVar2 = 0;
    do {
      uVar1 = uVar1 + 1;
      *(undefined1 **)(iVar2 + 0x20 + DAT_0063573c) = &LAB_0040316b;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635738);
  }
  uVar1 = 0;
  if (DAT_00635740 != 0) {
    iVar2 = 0;
    do {
      uVar1 = uVar1 + 1;
      *(undefined1 **)(iVar2 + 0x20 + DAT_00635744) = &LAB_00402536;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635740);
  }
  uVar1 = 0;
  if (DAT_00635748 != 0) {
    iVar2 = 0;
    do {
      uVar1 = uVar1 + 1;
      *(undefined1 **)(iVar2 + 0x20 + DAT_0063574c) = &LAB_00402c9d;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635748);
  }
  uVar1 = 0;
  if (DAT_00635798 != 0) {
    iVar2 = 0;
    do {
      thunk_FUN_004ad250(iVar2 + DAT_00635794);
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635798);
  }
  return;
}

