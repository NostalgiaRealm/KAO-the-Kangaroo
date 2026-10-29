/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00413e50 FUN_00413e50
 * Signature and identifiers may be inferred. Body: 00413e50-00413e97
 * Decompiler message: 
 */

int FUN_00413e50(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x30)) {
    iVar3 = 0;
    do {
      iVar1 = FUN_004c0fb0(*(int *)(param_1 + 0x38) + 4 + iVar3,param_2,0x20);
      if (iVar1 == 0) {
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0x28;
    } while (iVar2 < *(int *)(param_1 + 0x30));
  }
  return -1;
}

