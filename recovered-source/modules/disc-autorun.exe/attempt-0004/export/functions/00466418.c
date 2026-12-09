/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466418 FUN_00466418
 * Signature and identifiers may be inferred. Body: 00466418-0046644b
 * Decompiler message: 
 */

int FUN_00466418(int param_1)

{
  int iVar1;
  
  if (param_1 < 1) {
    param_1 = 1;
  }
  if (100 < param_1) {
    param_1 = 100;
  }
  if (param_1 < 0x32) {
    iVar1 = (int)(5000 / (longlong)param_1);
  }
  else {
    iVar1 = param_1 * -2 + 200;
  }
  return iVar1;
}

