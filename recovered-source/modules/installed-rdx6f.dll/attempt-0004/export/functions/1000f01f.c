/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f01f gap_routine_1000f01f
 * Signature and identifiers may be inferred. Body: 1000f01a-1000f05f;1000f089-1000f08c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 gap_routine_1000f01f(void)

{
  uint uVar1;
  char *unaff_ESI;
  
  uVar1 = FUN_1000f08d(unaff_ESI);
  if (uVar1 != 0) {
    FUN_1000f3db((undefined4 *)unaff_ESI);
    FUN_100073e0(unaff_ESI);
    return 1;
  }
  PTR_PTR_10021b18 = unaff_ESI;
  FUN_1000f3db((undefined4 *)_DAT_100ded7c);
  FUN_100073e0(_DAT_100ded7c);
  _DAT_100ded7c = unaff_ESI;
  return 0;
}

