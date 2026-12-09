/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040c994 gap_routine_0040c994
 * Signature and identifiers may be inferred. Body: 0040c994-0040c9a5
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void gap_routine_0040c994(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined1 *unaff_EDI;
  
  if (_DAT_0047d4f0 != (undefined1 *)0x0) {
    puVar2 = _DAT_0047d4f0;
    for (iVar1 = *(int *)(_DAT_0047d4f0 + -4); iVar1 != 0; iVar1 = iVar1 + -1) {
      *unaff_EDI = *puVar2;
      puVar2 = puVar2 + 1;
      unaff_EDI = unaff_EDI + 1;
    }
  }
  return;
}

