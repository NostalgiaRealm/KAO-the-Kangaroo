/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438b54 FUN_00438b54
 * Signature and identifiers may be inferred. Body: 00438b54-00438b6d
 * Decompiler message: 
 */

void FUN_00438b54(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != (char)param_1[0xd]) {
    *(char *)(param_1 + 0xd) = (char)param_2;
    FUN_00403020(param_1,param_2,param_3);
  }
  return;
}

