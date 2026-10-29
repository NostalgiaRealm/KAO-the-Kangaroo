/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004111b4 reviewed_launcher_004111b4
 * Signature and identifiers may be inferred. Body: 004111b4-00411208
 * Decompiler message: 
 */

void reviewed_launcher_004111b4(int *param_1,int param_2,undefined4 *param_3)

{
  if ((char)param_1[6] != '\0') {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047cbac,0);
  }
  if ((param_2 < 0) || (param_1[4] <= param_2)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  (**(code **)(*param_1 + 0x74))();
  FUN_00403b3c((int *)(param_1[3] + param_2 * 8),param_3);
  (**(code **)(*param_1 + 0x70))();
  return;
}

