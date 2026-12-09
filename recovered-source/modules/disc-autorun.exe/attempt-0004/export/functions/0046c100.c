/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c100 FUN_0046c100
 * Signature and identifiers may be inferred. Body: 0046c100-0046c12c
 * Decompiler message: 
 */

undefined4 FUN_0046c100(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_0046c058(param_1,0x7f,7);
  if (iVar1 == 0) {
    return 0;
  }
  param_1[2] = 0;
  param_1[3] = 0;
  return 1;
}

