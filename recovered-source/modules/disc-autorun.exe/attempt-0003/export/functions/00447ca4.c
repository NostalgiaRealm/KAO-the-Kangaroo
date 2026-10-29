/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447ca4 reviewed_launcher_00447ca4
 * Signature and identifiers may be inferred. Body: 00447ca4-00447cc8
 * Decompiler message: 
 */

void reviewed_launcher_00447ca4(int *param_1,int param_2)

{
  FUN_004316d4(param_1,param_2);
  if (((*(byte *)(param_1 + 8) & 0x10) == 0) && (*(int *)(param_2 + 0xc) == 1)) {
    *(undefined4 *)(param_2 + 0xc) = 2;
  }
  return;
}

