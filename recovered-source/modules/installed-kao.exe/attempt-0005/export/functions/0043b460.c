/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043b460 reviewed_callback_0043b460
 * Signature and identifiers may be inferred. Body: 0043b460-0043b4c5
 * Decompiler message: 
 */

int reviewed_callback_0043b460(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 + 0x10 != param_1 + 0x7fff0) {
    iVar3 = param_1 + 0x10;
    do {
      iVar1 = *(int *)(iVar3 + 8);
      if (param_2 + 0x10U <= ((iVar1 - *(int *)(iVar3 + 0xc)) - iVar3) - 0x10U) {
        iVar1 = *(int *)(iVar3 + 0xc);
        iVar2 = *(int *)(iVar3 + 8);
        *(int *)(iVar1 + 0x1c + iVar3) = param_2;
        *(undefined4 *)(iVar1 + 0x10 + iVar3) = 0x65746174;
        iVar1 = iVar1 + 0x10 + iVar3;
        *(int *)(iVar1 + 4) = iVar3;
        *(int *)(iVar1 + 8) = iVar2;
        *(int *)(iVar2 + 4) = iVar1;
        *(int *)(iVar3 + 8) = iVar1;
        return iVar1 + 0x10;
      }
      iVar3 = iVar1;
    } while (iVar1 != param_1 + 0x7fff0);
  }
  return 0;
}

