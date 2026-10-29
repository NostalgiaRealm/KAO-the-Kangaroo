/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00439228 FUN_00439228
 * Signature and identifiers may be inferred. Body: 00439228-00439246
 * Decompiler message: 
 */

void FUN_00439228(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if (0 < param_1[0x14]) {
    param_1[0x14] = param_1[0x14] + -1;
  }
  if ((char)param_1[0x13] != '\0') {
    *(undefined1 *)(param_1 + 0x13) = 0;
    FUN_00403020(param_1,param_2,param_3);
  }
  return;
}

