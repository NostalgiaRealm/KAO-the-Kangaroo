/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044abec FUN_0044abec
 * Signature and identifiers may be inferred. Body: 0044abec-0044ac45
 * Decompiler message: 
 */

void FUN_0044abec(byte param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  BOOL BVar1;
  
  BVar1 = IsWindowVisible(*(HWND *)(*(int *)(param_4 + -4) + 0x24));
  if (((BVar1 != 0) == (bool)DAT_0047ba50) && (param_1 != DAT_0047ba50)) {
    SetWindowPos(*(HWND *)(*(int *)(param_4 + -4) + 0x24),(HWND)0x0,0,0,0,0,
                 (uint)*(ushort *)(&DAT_0047ba54 + (uint)param_1 * 2));
    DAT_0047ba50 = param_1;
  }
  return;
}

