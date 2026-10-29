/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456720 reviewed_launcher_00456720
 * Signature and identifiers may be inferred. Body: 00456720-0045679e
 * Decompiler message: 
 */

void reviewed_launcher_00456720(int *param_1,int *param_2)

{
  FUN_0045429c();
  FUN_0042f458(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"msctls_trackbar32");
  param_2[1] = param_2[1] | *(uint *)(&DAT_0047bc08 + (uint)*(byte *)(param_1 + 0x7c) * 4) |
               *(uint *)(&DAT_0047bc10 + (uint)*(byte *)((int)param_1 + 0x1f2) * 4) |
               *(uint *)(&DAT_0047bc1c + (uint)*(byte *)((int)param_1 + 0x1f1) * 4) | 0x60;
  param_2[9] = param_2[9] & 0xfffffffcU | 8;
  if ((char)param_1[0x80] == '\0') {
    param_2[1] = param_2[1] | 0x80;
  }
  return;
}

