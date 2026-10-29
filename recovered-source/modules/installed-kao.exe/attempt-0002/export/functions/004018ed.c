/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018ed thunk_FUN_0044e5a0
 * Signature and identifiers may be inferred. Body: 004018ed-004018f1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0044e5a0(int param_1)

{
  int iVar1;
  int iStack_10;
  undefined4 uStack_c;
  byte abStack_4 [4];
  
  if (DAT_0055a7e0 == (int *)0x0) {
    _DAT_0055a7d4 = 0;
    _DAT_0055a7d0 = 0;
    return 1;
  }
  do {
    iVar1 = (**(code **)(*DAT_0055a7e0 + 0x24))(DAT_0055a7e0,0x10,&iStack_10);
    if (iVar1 != -0x7ff8ffe2) break;
    iVar1 = (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
    if (iVar1 < 0) {
      return 0;
    }
  } while (iVar1 == -0x7ff8ffe2);
  if (iVar1 < 0) {
    return 0;
  }
  _DAT_0055a7d0 = uStack_c;
  _DAT_0055a7d4 = iStack_10;
  if (iStack_10 < -2) {
    *(undefined1 *)(param_1 + 0xcb) = 0x80;
    _DAT_0055a7d4 = -1000;
  }
  else if (2 < iStack_10) {
    *(undefined1 *)(param_1 + 0xcd) = 0x80;
    _DAT_0055a7d4 = 1000;
  }
  iVar1 = 0;
  do {
    if ((abStack_4[iVar1] & 0x80) != 0) {
      *(undefined1 *)(iVar1 + 0x100 + param_1) = 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  return 1;
}

