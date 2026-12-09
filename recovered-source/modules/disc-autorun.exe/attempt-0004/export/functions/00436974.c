/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436974 FUN_00436974
 * Signature and identifiers may be inferred. Body: 00436974-004369e5
 * Decompiler message: 
 */

void FUN_00436974(void)

{
  FUN_00402e44(*(int **)PTR_DAT_0047cc8c);
  *(undefined4 *)PTR_DAT_0047cc8c = 0;
  FUN_00402e44(*(int **)PTR_DAT_0047cdc4);
  *(undefined4 *)PTR_DAT_0047cdc4 = 0;
  FUN_00402e44(DAT_0047d748);
  DAT_0047d748 = (int *)0x0;
  FUN_00402e44(DAT_0047d788);
  GlobalDeleteAtom(DAT_0047d756);
  GlobalDeleteAtom(DAT_0047d754);
  if (DAT_0047b804 != (HMODULE)0x0) {
    FreeLibrary(DAT_0047b804);
  }
  return;
}

