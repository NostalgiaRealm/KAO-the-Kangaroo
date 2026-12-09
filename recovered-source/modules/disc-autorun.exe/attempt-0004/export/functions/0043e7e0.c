/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e7e0 gap_routine_0043e7e0
 * Signature and identifiers may be inferred. Body: 0043e7e0-0043e7fe
 * Decompiler message: 
 */

void gap_routine_0043e7e0(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x4c)) {
    *(char *)(param_1 + 0x4c) = param_2;
    if (*(HWND *)(param_1 + 0x2c) != (HWND)0x0) {
      SendMessageA(*(HWND *)(param_1 + 0x2c),0xb015,0,0);
    }
  }
  return;
}

