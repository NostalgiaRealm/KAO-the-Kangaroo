/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004517bc FUN_004517bc
 * Signature and identifiers may be inferred. Body: 004517bc-004517e6
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x004517c3) */

void FUN_004517bc(int *param_1,byte param_2)

{
  if (4 < param_2) {
    param_2 = 4;
  }
  if (param_2 != *(byte *)(param_1[0x81] + 0x20)) {
    FUN_00450590(param_1[0x81],param_2);
    (**(code **)(*param_1 + 0x74))();
  }
  return;
}

