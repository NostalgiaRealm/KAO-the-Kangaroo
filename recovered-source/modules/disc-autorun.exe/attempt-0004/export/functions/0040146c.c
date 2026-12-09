/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040146c FUN_0040146c
 * Signature and identifiers may be inferred. Body: 0040146c-00401483
 * Decompiler message: 
 */

void FUN_0040146c(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1[1];
  iVar2 = *param_1;
  *piVar1 = iVar2;
  *(int **)(iVar2 + 4) = piVar1;
  *param_1 = (int)DAT_0047d450;
  DAT_0047d450 = param_1;
  return;
}

