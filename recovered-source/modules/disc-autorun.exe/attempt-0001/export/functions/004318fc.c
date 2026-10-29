/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004318fc FUN_004318fc
 * Signature and identifiers may be inferred. Body: 004318fc-00431923
 * Decompiler message: 
 */

void FUN_004318fc(int param_1)

{
  SetWindowPos(*(HWND *)(param_1 + 0x14c),(HWND)0x0,0,0,0,0,
               (uint)*(ushort *)(&DAT_0047b7a8 + (uint)*(byte *)(param_1 + 0x168) * 2));
  return;
}

