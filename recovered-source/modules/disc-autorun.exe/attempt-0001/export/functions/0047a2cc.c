/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047a2cc FUN_0047a2cc
 * Signature and identifiers may be inferred. Body: 0047a2cc-0047a2ed
 * Decompiler message: 
 */

undefined4 FUN_0047a2cc(void)

{
  BOOL BVar1;
  
  DAT_0048e634 = 0;
  BVar1 = EnumWindows((WNDENUMPROC)&LAB_00479d44,0);
  if (DAT_0048e634 != 0) {
    return CONCAT31((int3)((uint)BVar1 >> 8),1);
  }
  return 0;
}

