/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040271c FUN_0040271c
 * Signature and identifiers may be inferred. Body: 0040271c-00402731
 * Decompiler message: 
 */

void FUN_0040271c(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    iVar1 = (*(code *)PTR_FUN_0047b020)();
    if (iVar1 != 0) {
      FUN_00402790(CONCAT31((int3)((uint)iVar1 >> 8),2));
      return;
    }
  }
  return;
}

