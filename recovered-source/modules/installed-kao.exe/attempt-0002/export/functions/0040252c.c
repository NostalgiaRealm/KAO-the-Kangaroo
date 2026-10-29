/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040252c thunk_FUN_0041e570
 * Signature and identifiers may be inferred. Body: 0040252c-00402530
 * Decompiler message: 
 */

void thunk_FUN_0041e570(undefined4 *param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x18) != 'A') {
    return;
  }
  if ((param_1[0x8a] != 3) ||
     (iVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]),
     param_1[0xd] + 1 < (uint)(iVar1 - param_1[0x29]))) {
    if (*(char *)(param_1 + 0x18) != 'A') {
      return;
    }
    if (param_1[0x8a] != 4) {
      return;
    }
    iVar1 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    if (param_1[0xd] + 1 < (uint)(iVar1 - param_1[0x29])) {
      return;
    }
  }
  *(undefined1 *)(param_1 + 0x18) = 1;
  param_1[0xc] = param_1[0x21];
  param_1[0x8a] = 0;
  param_1[0xd] = 0;
  param_1[0x16] = 0x200;
  if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
    if (DAT_004d2d48 == 4) {
      param_1[0x46] = 0x19;
      DAT_005238b8 = 0;
      return;
    }
    param_1[0x46] = 100;
    DAT_005238b8 = 0;
    return;
  }
  param_1[0x46] = 0x14;
  DAT_005238b8 = 0;
  return;
}

