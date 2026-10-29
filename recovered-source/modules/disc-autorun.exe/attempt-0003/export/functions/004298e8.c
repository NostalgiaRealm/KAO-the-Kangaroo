/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004298e8 reviewed_launcher_004298e8
 * Signature and identifiers may be inferred. Body: 004298e8-00429919
 * Decompiler message: 
 */

void reviewed_launcher_004298e8(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = param_1[2];
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_0040f860(param_1,iVar3);
      FUN_0040271c(iVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_0040f738(param_1);
  return;
}

