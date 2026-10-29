/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425e9c reviewed_launcher_00425e9c
 * Signature and identifiers may be inferred. Body: 00425e9c-00425ebc
 * Decompiler message: 
 */

void reviewed_launcher_00425e9c(int *param_1,int param_2)

{
  bool bVar1;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  bVar1 = FUN_00425a6c(param_1);
  if (bVar1) {
    *(uint *)(param_2 + 0xc) = *(uint *)(param_2 + 0xc) | 4;
  }
  return;
}

