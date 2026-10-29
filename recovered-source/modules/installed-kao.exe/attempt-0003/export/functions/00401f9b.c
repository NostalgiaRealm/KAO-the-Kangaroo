/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f9b reviewed_ilt_target_00458700
 * Signature and identifiers may be inferred. Body: 00401f9b-00401f9f
 * Decompiler message: 
 */

int reviewed_ilt_target_00458700(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = param_1 + 0xc;
  iVar1 = *(int *)(param_1 + 0xc);
  while( true ) {
    if (iVar1 == 10) {
      return -1;
    }
    if (iVar1 == 6) break;
    iVar1 = *(int *)(iVar3 + 0x34);
    iVar3 = iVar3 + 0x34;
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}

