/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402162 thunk_FUN_0043dcf0
 * Signature and identifiers may be inferred. Body: 00402162-00402166
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043dcf0(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar1 = param_1 * 0x200 + DAT_00635744;
  if (*(int *)(iVar1 + 0xf8) != 0) {
    iVar3 = 0;
    do {
      uVar2 = uVar2 + 1;
      *(undefined4 *)(*(int *)(iVar1 + 0xfc) + 0x40 + iVar3) = 3;
      iVar3 = iVar3 + 0x7c;
    } while (uVar2 < *(uint *)(iVar1 + 0xf8));
  }
  return 1;
}

