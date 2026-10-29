/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004025c2 thunk_FUN_004aab00
 * Signature and identifiers may be inferred. Body: 004025c2-004025c6
 * Decompiler message: 
 */

void thunk_FUN_004aab00(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = 0;
  if (param_1 == 0) {
    param_1 = 0;
    if (DAT_00635798 != 0) {
      iVar3 = 0;
      do {
        iVar1 = iVar3 + DAT_00635794;
        if ((-1 < *(int *)(iVar3 + 0x6c + DAT_00635794)) && (iVar2 = __ftol(), 500 < iVar2)) {
          *(undefined4 *)(iVar1 + 0x60) = 0;
          *(undefined4 *)(iVar1 + 0x68) = 1;
          *(undefined4 *)(iVar1 + 0x6c) = 0xffffffff;
          *(undefined4 *)(iVar1 + 0x10c) = 1;
        }
        param_1 = param_1 + 1;
        iVar3 = iVar3 + 0x200;
      } while (param_1 < DAT_00635798);
    }
    uVar4 = 0;
    if (DAT_00635740 != 0) {
      iVar3 = 0;
      do {
        thunk_FUN_004aa890(iVar3 + DAT_00635744);
        uVar4 = uVar4 + 1;
        iVar3 = iVar3 + 0x200;
      } while (uVar4 < DAT_00635740);
    }
  }
  if (DAT_00635750 != 0) {
    iVar3 = 0;
    do {
      thunk_FUN_004aa890(iVar3 + DAT_00635754);
      uVar5 = uVar5 + 1;
      iVar3 = iVar3 + 0x200;
    } while (uVar5 < DAT_00635750);
  }
  return;
}

