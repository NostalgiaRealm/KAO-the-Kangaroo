/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433dc8 reviewed_launcher_00433dc8
 * Signature and identifiers may be inferred. Body: 00433dc8-00433de5
 * Decompiler message: 
 */

void reviewed_launcher_00433dc8(int *param_1,int param_2)

{
  *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) | 0x100;
  FUN_004303c4(param_1,param_2);
  *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) & 0xfeff;
  return;
}

