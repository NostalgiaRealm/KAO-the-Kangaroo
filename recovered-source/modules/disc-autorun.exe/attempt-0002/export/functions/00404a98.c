/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404a98 FUN_00404a98
 * Signature and identifiers may be inferred. Body: 00404a98-00404ac4
 * Decompiler message: 
 */

void FUN_00404a98(VARIANTARG *param_1,int param_2)

{
  int local_8;
  
  local_8 = 0;
  FUN_004047d8(*(LPCWSTR *)(param_2 + 8),&local_8);
  FUN_00404890(param_1);
  (param_1->n1).n2.vt = 0x100;
  *(int *)((int)&param_1->n1 + 8) = local_8;
  return;
}

