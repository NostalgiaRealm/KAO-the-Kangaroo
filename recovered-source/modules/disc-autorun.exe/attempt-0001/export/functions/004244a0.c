/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004244a0 FUN_004244a0
 * Signature and identifiers may be inferred. Body: 004244a0-004244c6
 * Decompiler message: 
 */

void FUN_004244a0(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != *(char *)((int)param_1 + 0x12f)) {
    *(char *)((int)param_1 + 0x12f) = (char)param_2;
    FUN_00403020(param_1,param_2,param_3);
    (**(code **)(*param_1 + 0x74))();
  }
  return;
}

