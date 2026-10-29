/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00458560 reviewed_ilt_target_00458560
 * Signature and identifiers may be inferred. Body: 00458560-004585a6
 * Decompiler message: 
 */

int reviewed_ilt_target_00458560(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = param_2;
  param_1 = param_1 + param_2 * 0x34;
  if (*(int *)(param_1 + 0xc) != 10) {
    piVar3 = (int *)(param_1 + 0x24);
    while ((piVar3[-3] == 0 ||
           ((((int *)*piVar3 != (int *)0x0 && (*(int *)*piVar3 != 0)) || (piVar3[-6] == 2))))) {
      piVar1 = piVar3 + 7;
      piVar3 = piVar3 + 0xd;
      param_2 = param_2 + 1;
      if (*piVar1 == 10) {
        return iVar2;
      }
    }
  }
  return param_2;
}

