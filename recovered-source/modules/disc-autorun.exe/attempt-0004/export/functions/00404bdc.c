/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404bdc FUN_00404bdc
 * Signature and identifiers may be inferred. Body: 00404bdc-00404c14
 * Decompiler message: 
 */

void FUN_00404bdc(int *param_1,VARIANTARG *param_2)

{
  _union_2683 local_14;
  
  if ((param_2->n1).n2.vt == 0x100) {
    FUN_00403b3c(param_1,*(undefined4 **)((int)&param_2->n1 + 8));
    return;
  }
  local_14.n2.vt = 0;
  FUN_00404ae8((VARIANT *)&local_14.n2,param_2,0x100);
  FUN_00403ae8(param_1);
  *param_1 = local_14._8_4_;
  return;
}

