/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404ac8 FUN_00404ac8
 * Signature and identifiers may be inferred. Body: 00404ac8-00404ae7
 * Decompiler message: 
 */

void FUN_00404ac8(VARIANTARG *param_1,int param_2)

{
  BSTR pOVar1;
  
  pOVar1 = FUN_004047fc(*(LPCSTR *)(param_2 + 8));
  FUN_00404890(param_1);
  (param_1->n1).n2.vt = 8;
  *(BSTR *)((int)&param_1->n1 + 8) = pOVar1;
  return;
}

