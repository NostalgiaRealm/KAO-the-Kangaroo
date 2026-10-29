/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d66 thunk_FUN_0047fd20
 * Signature and identifiers may be inferred. Body: 00401d66-00401d6a
 * Decompiler message: 
 */

void thunk_FUN_0047fd20(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = 0;
  param_1[4] = 0x40400000;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0x3e4ccccd;
  param_1[8] = 0;
  param_1[0xf] = 0x3f800000;
  param_1[0x11] = 0xffffff;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar1 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc30);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

