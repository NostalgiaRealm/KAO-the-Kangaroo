/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f860 FUN_0040f860
 * Signature and identifiers may be inferred. Body: 0040f860-0040f886
 * Decompiler message: 
 */

undefined4 FUN_0040f860(undefined4 *param_1,int param_2)

{
  if ((param_2 < 0) || ((int)param_1[2] <= param_2)) {
    FUN_0040f7ec(*param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  return *(undefined4 *)(param_1[1] + param_2 * 4);
}

