/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401064 thunk_FUN_00413ec0
 * Signature and identifiers may be inferred. Body: 00401064-00401068
 * Decompiler message: 
 */

int thunk_FUN_00413ec0(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    iVar3 = 0;
    do {
      iVar1 = FUN_004c0fb0(*(int *)(param_1 + 0x40) + 8 + iVar3,param_2,0x20);
      if (iVar1 == 0) {
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0x60;
    } while (iVar2 < *(int *)(param_1 + 0x3c));
  }
  return -1;
}

