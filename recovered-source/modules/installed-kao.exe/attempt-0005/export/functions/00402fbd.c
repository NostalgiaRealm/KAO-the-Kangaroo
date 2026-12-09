/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402fbd reviewed_ilt_target_004586d0
 * Signature and identifiers may be inferred. Body: 00402fbd-00402fc1
 * Decompiler message: 
 */

int reviewed_ilt_target_004586d0(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar3 = 0;
  piVar4 = (int *)(param_1 + 0xc);
  iVar2 = *piVar4;
  while (iVar2 != 10) {
    piVar1 = piVar4 + 0xd;
    piVar4 = piVar4 + 0xd;
    iVar3 = iVar3 + 1;
    iVar2 = *piVar1;
  }
  return iVar3;
}

