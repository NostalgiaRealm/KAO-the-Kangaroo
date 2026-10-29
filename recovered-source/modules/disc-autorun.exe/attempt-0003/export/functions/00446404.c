/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446404 reviewed_launcher_00446404
 * Signature and identifiers may be inferred. Body: 00446404-00446438
 * Decompiler message: 
 */

void reviewed_launcher_00446404(int *param_1,int param_2)

{
  if (param_1[0x8c] == 0) {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  else {
    FUN_0043e508(param_1[0x8c],param_2);
    if (*(int *)(param_2 + 0xc) == 0) {
      (**(code **)(*param_1 + -0x10))(param_1,param_2);
      return;
    }
  }
  return;
}

