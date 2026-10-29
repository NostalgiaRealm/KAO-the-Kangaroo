/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401fc4 FUN_00401fc4
 * Signature and identifiers may be inferred. Body: 00401fc4-00401fee
 * Decompiler message: 
 */

undefined4 FUN_00401fc4(int param_1)

{
  undefined4 uVar1;
  uint local_c [2];
  
  FUN_00401830(param_1 + 4,(int *)local_c);
  if ((local_c[0] != 0) && (uVar1 = FUN_00401f38(local_c), (char)uVar1 != '\0')) {
    return CONCAT31((int3)((uint)uVar1 >> 8),1);
  }
  return 0;
}

