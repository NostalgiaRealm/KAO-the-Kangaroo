/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414b54 reviewed_launcher_00414b54
 * Signature and identifiers may be inferred. Body: 00414b54-00414b7e
 * Decompiler message: 
 */

void reviewed_launcher_00414b54(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00414ce0(iVar1,param_1);
    }
    *(int *)(param_1 + 0x10) = param_2;
    if (param_2 != 0) {
      FUN_00414cd4(param_2,param_1);
    }
  }
  return;
}

