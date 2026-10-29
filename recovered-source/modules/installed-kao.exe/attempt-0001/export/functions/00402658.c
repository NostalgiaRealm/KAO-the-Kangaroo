/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402658 thunk_FUN_004b0ad0
 * Signature and identifiers may be inferred. Body: 00402658-0040265c
 * Decompiler message: 
 */

undefined4 thunk_FUN_004b0ad0(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if (param_2 == 0) {
    uVar2 = (&DAT_00645324)[param_1 * 0x44];
    puVar3 = &DAT_00645304 + param_1 * 0x44;
  }
  else {
    uVar2 = (&DAT_00645348)[param_1 * 0x44];
    puVar3 = &DAT_00645328 + param_1 * 0x44;
  }
  if ((uVar2 != 0) && (uVar1 = 0, uVar2 != 0)) {
    do {
      if ((puVar3[uVar1 >> 5] & 1 << ((byte)uVar1 & 0x1f)) != 0) {
        return 1;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < uVar2);
  }
  return 0;
}

