/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024a5 reviewed_ilt_target_00497d70
 * Signature and identifiers may be inferred. Body: 004024a5-004024a9
 * Decompiler message: 
 */

int reviewed_ilt_target_00497d70(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = 0;
  if (DAT_005c8bd8 != 0) {
    piVar2 = &DAT_005b4be4;
    iVar3 = DAT_005c8bd8;
    do {
      if (piVar2[0x10] == 0) {
        iVar1 = iVar1 + *piVar2;
      }
      piVar2 = piVar2 + 0x14;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return iVar1;
}

