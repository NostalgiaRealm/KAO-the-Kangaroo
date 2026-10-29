/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00484b80 FUN_00484b80
 * Signature and identifiers may be inferred. Body: 00484b80-00484bed
 * Decompiler message: 
 */

void FUN_00484b80(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[0xf] = 0x3f800000;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 2;
    iVar1 = thunk_FUN_00496610(*(undefined4 *)(param_2 + 0x4c),DAT_005ab00c);
    param_1[0x15] = iVar1;
    *(byte *)(iVar1 + 0x6d) = *(byte *)(iVar1 + 0x6d) & 0xfb;
    *(undefined1 *)(param_1[0x15] + 0x6c) = 1;
    *(byte *)(param_1[0x15] + 0x6d) = *(byte *)(param_1[0x15] + 0x6d) | 1;
    *(undefined4 *)(param_1[0x15] + 0x18) = 0;
  }
  return;
}

