/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021d0 thunk_FUN_0044d300
 * Signature and identifiers may be inferred. Body: 004021d0-004021d4
 * Decompiler message: 
 */

void thunk_FUN_0044d300(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if (DAT_00635738 != 0) {
    piVar2 = (int *)(DAT_0063573c + 0x58);
    iVar3 = DAT_00635738;
    do {
      if (piVar2[1] != 0) {
        for (iVar1 = *piVar2; iVar1 != 0; iVar1 = iVar1 + -1) {
        }
      }
      piVar2 = piVar2 + 0x80;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (DAT_00635748 != 0) {
    piVar2 = (int *)(DAT_0063574c + 0x58);
    iVar3 = DAT_00635748;
    do {
      if (piVar2[1] != 0) {
        for (iVar1 = *piVar2; iVar1 != 0; iVar1 = iVar1 + -1) {
        }
      }
      piVar2 = piVar2 + 0x80;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (DAT_00635740 != 0) {
    piVar2 = (int *)(DAT_00635744 + 0x58);
    iVar3 = DAT_00635740;
    do {
      if (piVar2[1] != 0) {
        for (iVar1 = *piVar2; iVar1 != 0; iVar1 = iVar1 + -1) {
        }
      }
      piVar2 = piVar2 + 0x80;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

