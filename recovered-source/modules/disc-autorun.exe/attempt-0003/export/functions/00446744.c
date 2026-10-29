/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446744 reviewed_launcher_00446744
 * Signature and identifiers may be inferred. Body: 00446744-0044676c
 * Decompiler message: 
 */

void reviewed_launcher_00446744(int param_1,int param_2)

{
  if (*(short *)(param_2 + 8) != 0) {
    SetFocus(*(HWND *)(param_2 + 4));
    return;
  }
  func_0x004328b8(param_1,*(undefined4 *)(param_1 + 0x208),*(int *)(param_2 + 4) == 0,1);
  return;
}

