/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048b140 FUN_0048b140
 * Signature and identifiers may be inferred. Body: 0048b140-0048b1c9
 * Decompiler message: 
 */

void FUN_0048b140(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[0xf] = 0x42a00000;
  param_1[0x11] = 0xffffffff;
  if (param_1[0x15] == -1) {
    if (param_2[0xe] == 0) {
      uVar1 = param_2[0x13];
      uVar2 = DAT_0058cc88;
    }
    else {
      uVar1 = param_2[0x13];
      uVar2 = DAT_004dc878;
    }
    uVar1 = thunk_FUN_00496740(uVar1,uVar2,4,8);
    param_1[0x15] = uVar1;
    thunk_FUN_0048abf0(uVar1,param_2 + 3,param_2 + 6);
    *(undefined1 *)(param_1[0x15] + 0x20) = 1;
    *(byte *)(param_1[0x15] + 0x21) = *(byte *)(param_1[0x15] + 0x21) & 0xfe;
  }
  return;
}

