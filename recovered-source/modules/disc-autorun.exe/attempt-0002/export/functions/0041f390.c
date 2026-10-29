/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f390 FUN_0041f390
 * Signature and identifiers may be inferred. Body: 0041f390-0041f3d4
 * Decompiler message: 
 */

void FUN_0041f390(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = GetDeviceCaps(*(HDC *)(*(int *)(param_1 + 0x58) + 0x20),0x5a);
  if (iVar2 != *(int *)(*(int *)(param_1 + 0xc) + 0x1c)) {
    iVar2 = FUN_0041712c(*(int *)(param_1 + 0xc));
    iVar3 = GetDeviceCaps(*(HDC *)(*(int *)(param_1 + 0x58) + 0x20),0x5a);
    piVar1 = *(int **)(param_1 + 0xc);
    piVar1[7] = iVar3;
    FUN_00417148(piVar1,iVar2);
  }
  return;
}

