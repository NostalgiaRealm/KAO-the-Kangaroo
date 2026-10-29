/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026d0 thunk_FUN_004a87c0
 * Signature and identifiers may be inferred. Body: 004026d0-004026d4
 * Decompiler message: 
 */

void thunk_FUN_004a87c0(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_0063578c != 0) {
    iVar1 = DAT_00635790 + 0x29;
    do {
      *(bool *)iVar1 = (DAT_004d2d48 & *(uint *)(iVar1 + -0x1d)) != 0;
      *(undefined1 *)(iVar1 + 1) = 0;
      iVar1 = iVar1 + 0x30;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_0063578c);
  }
  return;
}

