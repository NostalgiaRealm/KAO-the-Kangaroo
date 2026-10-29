/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441a28 FUN_00441a28
 * Signature and identifiers may be inferred. Body: 00441a28-00441a88
 * Decompiler message: 
 */

undefined4 FUN_00441a28(void)

{
  BOOL BVar1;
  uint uVar2;
  HWND in_stack_00000004;
  
  if ((in_stack_00000004 != DAT_0047b928) && (in_stack_00000004 != *(HWND *)(DAT_0047d7d0 + 0x24)))
  {
    BVar1 = IsWindowVisible(in_stack_00000004);
    if (BVar1 != 0) {
      BVar1 = IsWindowEnabled(in_stack_00000004);
      if (BVar1 != 0) {
        uVar2 = GetWindowLongA(in_stack_00000004,-0x14);
        if ((uVar2 & 8) == 0) {
          if (DAT_0047b92c == (HWND)0x0) {
            DAT_0047b92c = in_stack_00000004;
          }
        }
        else if (DAT_0047b930 == (HWND)0x0) {
          DAT_0047b930 = in_stack_00000004;
        }
      }
    }
  }
  return 0xffffffff;
}

