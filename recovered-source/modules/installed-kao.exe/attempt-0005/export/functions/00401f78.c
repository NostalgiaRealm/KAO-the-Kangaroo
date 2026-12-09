/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f78 thunk_FUN_0042bc90
 * Signature and identifiers may be inferred. Body: 00401f78-00401f7c
 * Decompiler message: 
 */

void thunk_FUN_0042bc90(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if (DAT_004d2d48 == 1) {
    param_1[200] = param_1[0xd3];
    param_1[0xc9] = param_1[0xd4];
    param_1[0xca] = param_1[0xd5];
    param_1[0xcb] = param_1[0xd6];
    param_1[0xcc] = param_1[0xd7];
    param_1[0xcd] = param_1[0xd8];
    param_1[0xce] = param_1[0xd9];
    param_1[0xcf] = param_1[0xda];
    param_1[0xd0] = param_1[0xdb];
    param_1[0xd1] = param_1[0xdc];
    uVar1 = param_1[0xdd];
  }
  else if (DAT_004d2d48 == 2) {
    param_1[200] = param_1[0xde];
    param_1[0xc9] = param_1[0xdf];
    param_1[0xca] = param_1[0xe0];
    param_1[0xcb] = param_1[0xe1];
    param_1[0xcc] = param_1[0xe2];
    param_1[0xcd] = param_1[0xe3];
    param_1[0xce] = param_1[0xe4];
    param_1[0xcf] = param_1[0xe5];
    param_1[0xd0] = param_1[0xe6];
    param_1[0xd1] = param_1[0xe7];
    uVar1 = param_1[0xe8];
  }
  else {
    param_1[200] = param_1[0xe9];
    param_1[0xc9] = param_1[0xea];
    param_1[0xca] = param_1[0xeb];
    param_1[0xcb] = param_1[0xec];
    param_1[0xcc] = param_1[0xed];
    param_1[0xcd] = param_1[0xee];
    param_1[0xce] = param_1[0xef];
    param_1[0xcf] = param_1[0xf0];
    param_1[0xd0] = param_1[0xf1];
    param_1[0xd1] = param_1[0xf2];
    uVar1 = param_1[0xf3];
  }
  param_1[0xd2] = uVar1;
  *param_1 = param_2;
  param_1[0xbc] = 0;
  param_1[0xbe] = 1;
  param_1[0xc0] = 0;
  param_1[0xbf] = 0;
  param_1[0xbb] = 0;
  param_1[0xbd] = 0;
  param_1[0xf7] = 0;
  param_1[0xf9] = 1;
  param_1[0xff] = 0;
  param_1[0x100] = 0;
  param_1[0xc1] = 0;
  param_1[0x101] = 1;
  param_1[0x102] = 0;
  param_1[0x104] = 0xffffffff;
  param_1[0x105] = 0xffffffff;
  param_1[0x106] = 0xffffffff;
  param_1[0x107] = 0xffffffff;
  param_1[0x12f] = param_1[10];
  puVar3 = param_1 + 0x127;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0xffffffff;
    puVar3 = puVar3 + 1;
  }
  return;
}

