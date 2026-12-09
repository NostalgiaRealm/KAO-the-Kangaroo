/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040201d thunk_FUN_0047ec10
 * Signature and identifiers may be inferred. Body: 0040201d-00402021
 * Decompiler message: 
 */

void thunk_FUN_0047ec10(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  
  param_2[0xd] = param_2[0xd] + 1;
  param_1[0x12] = 0;
  param_1[0xf] = (float)(uint)(param_2[0xd] << 1);
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  uVar1 = param_2[10];
  uVar2 = param_2[0xb];
  param_1[3] = param_2[9];
  param_1[6] = 0;
  param_1[4] = uVar1;
  param_1[7] = 0xb8d1b717;
  param_1[8] = 0;
  param_1[5] = uVar2;
  param_1[0x13] = 0x3c;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar3 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
    param_1[0x15] = iVar3;
    *(undefined1 *)(iVar3 + 0x3e) = 1;
  }
  return;
}

