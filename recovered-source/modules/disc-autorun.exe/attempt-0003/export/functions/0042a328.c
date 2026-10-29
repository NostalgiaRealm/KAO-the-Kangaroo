/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a328 FUN_0042a328
 * Signature and identifiers may be inferred. Body: 0042a328-0042a362
 * Decompiler message: 
 */

bool FUN_0042a328(uint param_1)

{
  LRESULT LVar1;
  bool bVar2;
  
  bVar2 = false;
  if (*(int *)(DAT_0047d75c + 4) != 0) {
    LVar1 = FUN_0042a230(*(HWND *)(DAT_0047d75c + 8),param_1,DAT_0047d75c,
                         (undefined4 *)(DAT_0047d75c + 0xc),*(int *)(DAT_0047d75c + 4));
    bVar2 = LVar1 != 0;
  }
  return bVar2;
}

