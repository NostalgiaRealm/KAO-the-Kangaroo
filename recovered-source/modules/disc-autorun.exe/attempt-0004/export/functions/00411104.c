/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411104 FUN_00411104
 * Signature and identifiers may be inferred. Body: 00411104-00411148
 * Decompiler message: 
 */

void FUN_00411104(int *param_1,int param_2,undefined4 *param_3)

{
  if ((char)param_1[6] != '\0') {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047cbac,0);
  }
  if ((param_2 < 0) || (param_1[4] < param_2)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  FUN_0041114c(param_1,param_2,param_3);
  return;
}

