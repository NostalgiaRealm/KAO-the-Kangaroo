/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00449ed0 FUN_00449ed0
 * Signature and identifiers may be inferred. Body: 00449ed0-00449f17
 * Decompiler message: 
 */

void FUN_00449ed0(int param_1,int *param_2)

{
  uint uVar1;
  CHAR local_108 [256];
  
  if (*(char *)(param_1 + 0x94) == '\0') {
    FUN_00403b3c(param_2,*(undefined4 **)(param_1 + 0x7c));
  }
  else {
    uVar1 = GetWindowTextA(*(HWND *)(param_1 + 0x24),local_108,0x100);
    FUN_00403bd0(param_2,(undefined4 *)local_108,uVar1);
  }
  return;
}

