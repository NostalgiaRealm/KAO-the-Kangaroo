/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004243fc reviewed_launcher_004243fc
 * Signature and identifiers may be inferred. Body: 004243fc-00424415
 * Decompiler message: 
 */

void reviewed_launcher_004243fc(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != *(char *)((int)param_1 + 0x12d)) {
    *(char *)((int)param_1 + 0x12d) = (char)param_2;
    FUN_00403020(param_1,param_2,param_3);
  }
  return;
}

