/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00459db0 reviewed_ilt_target_00459db0
 * Signature and identifiers may be inferred. Body: 00459db0-00459e1f
 * Decompiler message: 
 */

void reviewed_ilt_target_00459db0(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if ((DAT_0055ac40 != 0) &&
     (((iVar3 = DAT_0055ac40 + DAT_0055ac3c * 0x34,
       *(int *)(DAT_0055ac40 + 0x18 + DAT_0055ac3c * 0x34) == 0 ||
       ((*(int **)(iVar3 + 0x24) != (int *)0x0 && (**(int **)(iVar3 + 0x24) != 0)))) &&
      (*(int *)(iVar3 + 0xc) != 10)))) {
    piVar2 = (int *)(iVar3 + 0x24);
    iVar3 = DAT_0055ac3c;
    do {
      if ((piVar2[-3] != 0) &&
         ((((int *)*piVar2 == (int *)0x0 || (*(int *)*piVar2 == 0)) && (piVar2[-6] != 2)))) {
        DAT_0055ac3c = iVar3;
        return;
      }
      piVar1 = piVar2 + 7;
      piVar2 = piVar2 + 0xd;
      iVar3 = iVar3 + 1;
    } while (*piVar1 != 10);
  }
  return;
}

