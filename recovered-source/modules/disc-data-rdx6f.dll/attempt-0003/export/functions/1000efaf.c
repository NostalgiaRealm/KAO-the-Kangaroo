/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000efaf gap_routine_1000efaf
 * Signature and identifiers may be inferred. Body: 1000efaa-1000efef;1000f019-1000f01c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 gap_routine_1000efaf(void)

{
  uint uVar1;
  char *unaff_ESI;
  
  uVar1 = FUN_1000f01d(unaff_ESI);
  if (uVar1 != 0) {
    FUN_1000f36b((undefined4 *)unaff_ESI);
    FUN_10007370(unaff_ESI);
    return 1;
  }
  PTR_PTR_10021b18 = unaff_ESI;
  FUN_1000f36b((undefined4 *)_DAT_100ded84);
  FUN_10007370(_DAT_100ded84);
  _DAT_100ded84 = unaff_ESI;
  return 0;
}

