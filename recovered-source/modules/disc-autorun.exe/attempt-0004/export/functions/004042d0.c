/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004042d0 FUN_004042d0
 * Signature and identifiers may be inferred. Body: 004042d0-004042e4
 * Decompiler message: 
 */

void FUN_004042d0(UINT param_1)

{
  BSTR pOVar1;
  
  if (param_1 != 0) {
    pOVar1 = SysAllocStringLen((OLECHAR *)0x0,param_1);
    if (pOVar1 == (BSTR)0x0) {
      FUN_00402790(1);
      return;
    }
  }
  return;
}

