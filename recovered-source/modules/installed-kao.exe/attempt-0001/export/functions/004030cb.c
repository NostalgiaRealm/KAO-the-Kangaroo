/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030cb thunk_FUN_00431c90
 * Signature and identifiers may be inferred. Body: 004030cb-004030cf
 * Decompiler message: 
 */

void thunk_FUN_00431c90(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  
  if ((((byte)DAT_00557d3c & 3) == 0) && (uVar5 = 0, DAT_006357a0 != 0)) {
    piVar3 = (int *)(DAT_00526214 + 4);
    piVar4 = DAT_0063579c;
    do {
      if ((*piVar4 == 1) && (piVar3[2] == 0)) {
        iVar1 = *piVar3;
        iVar2 = *(int *)(piVar4[0xc] + 0x38 + piVar3[1] * 0x7c);
        *piVar3 = iVar1 + 1;
        if (iVar1 + 1 == iVar2) {
          if (*(int *)(piVar4[0xc] + 0x44 + piVar3[1] * 0x7c) == 0) {
            piVar3[2] = 1;
            *piVar3 = iVar2 + -1;
          }
          else {
            *piVar3 = 0;
          }
        }
      }
      piVar3 = piVar3 + 4;
      piVar4 = piVar4 + 0x28;
      uVar5 = uVar5 + 1;
    } while (uVar5 < DAT_006357a0);
  }
  return;
}

