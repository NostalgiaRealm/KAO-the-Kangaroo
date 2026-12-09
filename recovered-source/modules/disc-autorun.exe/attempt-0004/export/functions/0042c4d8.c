/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c4d8 FUN_0042c4d8
 * Signature and identifiers may be inferred. Body: 0042c4d8-0042c4ff
 * Decompiler message: 
 */

void FUN_0042c4d8(int *param_1,char param_2)

{
  bool bVar1;
  
  bVar1 = FUN_0042c4c8(param_1);
  if ((bool)param_2 != bVar1) {
    if (param_2 == '\0') {
      FUN_00429784((int *)0x0);
    }
    else {
      FUN_00429784(param_1);
    }
  }
  return;
}

