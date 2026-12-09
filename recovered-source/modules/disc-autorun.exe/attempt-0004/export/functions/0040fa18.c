/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fa18 FUN_0040fa18
 * Signature and identifiers may be inferred. Body: 0040fa18-0040fa51
 * Decompiler message: 
 */

void FUN_0040fa18(undefined4 *param_1,int param_2)

{
  if ((param_2 < (int)param_1[2]) || (0x7ffffff < param_2)) {
    FUN_0040f7ec(*param_1,(undefined4 *)PTR_PTR_0047cc38,param_2);
  }
  if (param_2 != param_1[3]) {
    FUN_00402734(param_1 + 1,param_2 << 2);
    param_1[3] = param_2;
  }
  return;
}

