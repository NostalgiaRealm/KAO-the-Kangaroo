/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414a00 reviewed_launcher_00414a00
 * Signature and identifiers may be inferred. Body: 00414a00-00414a25
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00414a00(undefined4 param_1,int *param_2)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_2 + 0x38))(param_2,param_1);
  if (cVar1 != '\0') {
    (**(code **)(*param_2 + 0x40))(param_2,param_1);
    return 1;
  }
  return 0;
}

