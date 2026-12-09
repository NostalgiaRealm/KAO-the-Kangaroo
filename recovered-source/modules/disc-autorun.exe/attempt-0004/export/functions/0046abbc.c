/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046abbc FUN_0046abbc
 * Signature and identifiers may be inferred. Body: 0046abbc-0046abe5
 * Decompiler message: 
 */

void FUN_0046abbc(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0xc) != 0) {
    piVar1 = (int *)(*(int *)(param_1 + 0x5c + param_2 * 4) + param_3 * 4);
    *piVar1 = *piVar1 + 1;
    return;
  }
  iVar2 = *(int *)(param_1 + 0x4c + param_2 * 4);
  FUN_0046ab00(param_1,*(uint *)(iVar2 + param_3 * 4),(int)*(char *)(iVar2 + 0x400 + param_3));
  return;
}

