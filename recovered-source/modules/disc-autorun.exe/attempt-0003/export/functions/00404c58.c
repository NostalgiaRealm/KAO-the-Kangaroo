/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404c58 FUN_00404c58
 * Signature and identifiers may be inferred. Body: 00404c58-00404c8b
 * Decompiler message: 
 */

void FUN_00404c58(VARIANTARG *param_1,OLECHAR *param_2)

{
  BSTR pOVar1;
  
  if (7 < (param_1->n1).n2.vt) {
    FUN_00404890(param_1);
  }
  pOVar1 = (BSTR)0x0;
  if ((param_2 != (OLECHAR *)0x0) && (pOVar1 = (BSTR)0x0, *(uint *)(param_2 + -2) >> 1 != 0)) {
    pOVar1 = SysAllocStringLen(param_2,*(uint *)(param_2 + -2) >> 1);
    if (pOVar1 == (BSTR)0x0) {
      FUN_00402790(1);
      return;
    }
  }
  (param_1->n1).n2.vt = 8;
  *(BSTR *)((int)&param_1->n1 + 8) = pOVar1;
  return;
}

