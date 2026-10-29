/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401807 thunk_FUN_0043e6f0
 * Signature and identifiers may be inferred. Body: 00401807-0040180b
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e6f0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  iVar1 = DAT_0063575c + param_1 * 0x4c;
  if (DAT_0063578c == 0) {
    return 1;
  }
  iVar5 = 0;
  do {
    iVar2 = iVar5 + DAT_00635790;
    if (((*(char *)(iVar5 + 0x29 + DAT_00635790) != '\0') || (param_2 != 0)) &&
       (iVar3 = thunk_FUN_004a61d0(iVar2,iVar1 + 0x20,iVar1 + 0x2c), iVar3 != 0)) {
      *(undefined1 *)(iVar2 + 0x29) = 1;
      *(undefined1 *)(iVar2 + 0x2a) = 0;
    }
    uVar4 = uVar4 + 1;
    iVar5 = iVar5 + 0x30;
  } while (uVar4 < DAT_0063578c);
  return 1;
}

