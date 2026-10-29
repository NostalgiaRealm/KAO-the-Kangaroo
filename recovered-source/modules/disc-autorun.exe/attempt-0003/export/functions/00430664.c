/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430664 reviewed_launcher_00430664
 * Signature and identifiers may be inferred. Body: 00430664-00430686
 * Decompiler message: 
 */

void reviewed_launcher_00430664(int *param_1,int *param_2)

{
  bool bVar1;
  
  bVar1 = FUN_00430008(*(HWND *)(param_2[2] + 4),param_2);
  if (!bVar1) {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  return;
}

