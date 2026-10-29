/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401677 thunk_FUN_0048df70
 * Signature and identifiers may be inferred. Body: 00401677-0040167b
 * Decompiler message: 
 */

void thunk_FUN_0048df70(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[9];
  param_1[4] = param_2[10];
  uVar1 = param_2[0xb];
  param_1[6] = 0;
  param_1[5] = uVar1;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[0x13] = 0x28;
  param_1[0x11] = 0xffffffff;
  param_1[0x10] = 0;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

