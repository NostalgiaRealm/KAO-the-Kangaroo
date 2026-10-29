/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044705c reviewed_launcher_0044705c
 * Signature and identifiers may be inferred. Body: 0044705c-004470a9
 * Decompiler message: 
 */

void reviewed_launcher_0044705c(int *param_1)

{
  (**(code **)(*param_1 + -0x10))();
  if (((*(char *)((int)param_1 + 0x217) == '\x01') && (*(int *)(DAT_0047d7d0 + 0x38) != 0)) &&
     (*(int *)(*(int *)(DAT_0047d7d0 + 0x38) + 0x23c) != 0)) {
    SendMessageA(*(HWND *)(*(int *)(DAT_0047d7d0 + 0x38) + 0x23c),0x234,0,0);
  }
  return;
}

