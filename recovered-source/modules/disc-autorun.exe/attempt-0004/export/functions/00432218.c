/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432218 reviewed_launcher_00432218
 * Signature and identifiers may be inferred. Body: 00432218-00432265
 * Decompiler message: 
 */

void reviewed_launcher_00432218(int param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = FUN_00432690(param_1);
  if (bVar1) {
    if (*(int *)(param_1 + 0x24) != 0) {
      FUN_0042d260(*(int *)(param_1 + 0x24),0xb034,1,0);
    }
    if (*(int *)(param_2 + 4) == 0) {
      InvalidateRect(*(HWND *)(param_1 + 0x14c),(RECT *)0x0,
                     -(uint)((*(byte *)(param_1 + 0x40) & 0x40) == 0));
    }
  }
  return;
}

