/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040296e thunk_FUN_0041c010
 * Signature and identifiers may be inferred. Body: 0040296e-00402972
 * Decompiler message: 
 */

void thunk_FUN_0041c010(undefined4 *param_1)

{
  undefined4 uVar1;
  
  if (DAT_00566998 == 0) {
    param_1[0x8a] = 2;
    param_1[0xc] = param_1[0x23];
    param_1[0x46] = 0;
    param_1[0xb7] = 0x43020000;
  }
  else {
    param_1[0x8a] = 3;
    param_1[0xc] = param_1[0x24];
    if ((DAT_004d2d48 == 1) || (DAT_004d2d48 == 2)) {
      uVar1 = 0x14;
    }
    else if (DAT_004d2d48 == 4) {
      uVar1 = 0x19;
    }
    else {
      uVar1 = 100;
    }
    param_1[0x46] = uVar1;
    param_1[0xb7] = 0x42a00000;
  }
  param_1[0x16] = 0;
  param_1[0xd] = 0;
  *(undefined1 *)(param_1 + 0x18) = 0x20;
  uVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  param_1[0xe] = uVar1;
  return;
}

