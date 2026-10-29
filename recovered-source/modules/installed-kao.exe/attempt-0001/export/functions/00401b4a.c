/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b4a thunk_FUN_0047e670
 * Signature and identifiers may be inferred. Body: 00401b4a-00401b4e
 * Decompiler message: 
 */

void thunk_FUN_0047e670(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[0xf] = 0x3f800000;
  param_1[0x12] = 0;
  param_1[4] = 0x40800000;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[0xd] = *(undefined4 *)(param_2 + 0x1c);
  param_1[7] = 0x39d1b717;
  param_1[8] = 0;
  param_1[6] = 0;
  param_1[0x11] = *(undefined4 *)(param_2 + 0x44);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 2;
    iVar1 = thunk_FUN_00496610(*(undefined4 *)(param_2 + 0x4c),DAT_005aafd0);
    param_1[0x15] = iVar1;
    *(byte *)(iVar1 + 0x6d) = *(byte *)(iVar1 + 0x6d) | 4;
    *(undefined1 *)(param_1[0x15] + 0x6c) = 1;
    *(byte *)(param_1[0x15] + 0x6d) = *(byte *)(param_1[0x15] + 0x6d) | 1;
  }
  return;
}

