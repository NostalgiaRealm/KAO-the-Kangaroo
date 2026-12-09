/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f6e8 FUN_0041f6e8
 * Signature and identifiers may be inferred. Body: 0041f6e8-0041f716
 * Decompiler message: 
 */

void FUN_0041f6e8(int param_1)

{
  int iVar1;
  
  FUN_0041f5bc(param_1,'\x01');
  EndPage(*(HDC *)(param_1 + 0x20));
  StartPage(*(HDC *)(param_1 + 0x20));
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  iVar1 = FUN_0041f99c(param_1);
  FUN_00417ba0(iVar1);
  return;
}

