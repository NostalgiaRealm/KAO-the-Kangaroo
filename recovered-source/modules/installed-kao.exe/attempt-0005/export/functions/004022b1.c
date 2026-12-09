/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022b1 thunk_FUN_004ab200
 * Signature and identifiers may be inferred. Body: 004022b1-004022b5
 * Decompiler message: 
 */

void thunk_FUN_004ab200(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  if ((param_1 != 0) && (uVar4 = 0, DAT_00635768 != 0)) {
    piVar3 = (int *)(DAT_0063576c + 100);
    do {
      if (piVar3[4] == 0) {
        iVar1 = *piVar3;
        iVar2 = *(int *)(piVar3[-0xd] + 0x38 + piVar3[2] * 0x7c);
        *piVar3 = iVar1 + 1;
        if (iVar1 + 1 == iVar2) {
          if (*(int *)(piVar3[-0xd] + 0x44 + piVar3[2] * 0x7c) == 0) {
            piVar3[4] = 1;
            *piVar3 = iVar2 + -1;
            piVar3[5] = 1;
          }
          else {
            *piVar3 = 0;
          }
        }
      }
      piVar3 = piVar3 + 0x28;
      uVar4 = uVar4 + 1;
    } while (uVar4 < DAT_00635768);
  }
  return;
}

