/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c0d thunk_FUN_0043e660
 * Signature and identifiers may be inferred. Body: 00401c0d-00401c11
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e660(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = param_1;
  iVar4 = 0;
  param_1 = 0;
  iVar1 = DAT_0063575c + iVar1 * 0x4c;
  if (DAT_0063578c != 0) {
    do {
      iVar2 = iVar4 + DAT_00635790;
      iVar3 = thunk_FUN_004a61d0(iVar2,iVar1 + 0x20,iVar1 + 0x2c);
      if (iVar3 != 0) {
        *(undefined1 *)(iVar2 + 0x2a) = 1;
      }
      param_1 = param_1 + 1;
      iVar4 = iVar4 + 0x30;
    } while (param_1 < DAT_0063578c);
    return 1;
  }
  return 1;
}

