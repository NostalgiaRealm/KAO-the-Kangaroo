/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437b58 FUN_00437b58
 * Signature and identifiers may be inferred. Body: 00437b58-00437b75
 * Decompiler message: 
 */

int FUN_00437b58(uint param_1)

{
  int iVar1;
  
  iVar1 = FUN_004169e8(param_1);
  if (iVar1 == 0x1fffffff) {
    return -1;
  }
  if (iVar1 == 0x20000000) {
    iVar1 = -0x1000000;
  }
  return iVar1;
}

