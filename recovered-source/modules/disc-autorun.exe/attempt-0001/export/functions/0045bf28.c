/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045bf28 FUN_0045bf28
 * Signature and identifiers may be inferred. Body: 0045bf28-0045bf50
 * Decompiler message: 
 */

void FUN_0045bf28(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1[5];
  if (0 < param_2) {
    for (; iVar2 = piVar1[1], iVar2 < param_2; param_2 = param_2 - iVar2) {
      FUN_0045beb8(param_1);
    }
    *piVar1 = *piVar1 + param_2;
    piVar1[1] = piVar1[1] - param_2;
  }
  return;
}

