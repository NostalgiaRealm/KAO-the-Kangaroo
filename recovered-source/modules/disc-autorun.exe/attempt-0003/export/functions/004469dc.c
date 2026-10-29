/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004469dc reviewed_launcher_004469dc
 * Signature and identifiers may be inferred. Body: 004469dc-004469fa
 * Decompiler message: 
 */

void reviewed_launcher_004469dc(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((*(byte *)(param_1 + 8) & 2) == 0) {
    FUN_00403020(param_1,param_2,param_3);
    return;
  }
  *(byte *)(param_1 + 0xb3) = *(byte *)(param_1 + 0xb3) | 0x20;
  return;
}

