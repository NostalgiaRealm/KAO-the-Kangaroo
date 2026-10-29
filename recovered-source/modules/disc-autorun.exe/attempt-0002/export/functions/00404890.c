/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404890 FUN_00404890
 * Signature and identifiers may be inferred. Body: 00404890-004048d1
 * Decompiler message: 
 */

void FUN_00404890(VARIANTARG *param_1)

{
  ushort uVar1;
  
  uVar1 = (param_1->n1).n2.vt;
  if (((uVar1 & 0x4000) != 0) || (uVar1 < 8)) {
    (param_1->n1).n2.vt = 0;
    return;
  }
  if (uVar1 == 0x100) {
    (param_1->n1).n2.vt = 0;
    FUN_00403ae8((int *)((int)&param_1->n1 + 8));
    return;
  }
  if (uVar1 == 0x101) {
                    /* WARNING: Could not recover jumptable at 0x004048b2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*DAT_0047d3e4)();
    return;
  }
  VariantClear(param_1);
  return;
}

