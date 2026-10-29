/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017df thunk_FUN_004a9ce0
 * Signature and identifiers may be inferred. Body: 004017df-004017e3
 * Decompiler message: 
 */

void thunk_FUN_004a9ce0(void)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_00635738 != 0) {
    piVar2 = (int *)(DAT_0063573c + 0x60);
    do {
      if ((((DAT_004d2d48 & piVar2[-0xb]) == 0) || (*piVar2 == 0)) || (piVar2[1] != 0)) {
LAB_004a9d25:
        iVar1 = 0;
      }
      else {
        iVar1 = thunk_FUN_004a5be0(piVar2 + -0x17);
        if (iVar1 == 0) goto LAB_004a9d25;
        iVar1 = 1;
      }
      piVar2[-1] = iVar1;
      piVar2 = piVar2 + 0x80;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635738);
  }
  uVar3 = 0;
  if (DAT_00635740 != 0) {
    piVar2 = (int *)(DAT_00635744 + 0x60);
    do {
      if ((((DAT_004d2d48 & piVar2[-0xb]) == 0) || (*piVar2 == 0)) || (piVar2[1] != 0)) {
LAB_004a9d7e:
        iVar1 = 0;
      }
      else {
        iVar1 = thunk_FUN_004a5be0(piVar2 + -0x17);
        if (iVar1 == 0) goto LAB_004a9d7e;
        iVar1 = 1;
      }
      piVar2[-1] = iVar1;
      piVar2 = piVar2 + 0x80;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635740);
  }
  uVar3 = 0;
  if (DAT_00635748 != 0) {
    piVar2 = (int *)(DAT_0063574c + 0x60);
    do {
      if ((((DAT_004d2d48 & piVar2[-0xb]) == 0) || (*piVar2 == 0)) || (piVar2[1] != 0)) {
LAB_004a9dd7:
        iVar1 = 0;
      }
      else {
        iVar1 = thunk_FUN_004a5be0(piVar2 + -0x17);
        if (iVar1 == 0) goto LAB_004a9dd7;
        iVar1 = 1;
      }
      piVar2[-1] = iVar1;
      piVar2 = piVar2 + 0x80;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635748);
  }
  uVar3 = 0;
  if (DAT_00635750 != 0) {
    piVar2 = (int *)(DAT_00635754 + 0x60);
    do {
      if ((((DAT_004d2d48 & piVar2[-0xb]) == 0) || (*piVar2 == 0)) || (piVar2[1] != 0)) {
LAB_004a9e2f:
        iVar1 = 0;
      }
      else {
        iVar1 = thunk_FUN_004a5be0(piVar2 + -0x17);
        if (iVar1 == 0) goto LAB_004a9e2f;
        iVar1 = 1;
      }
      piVar2[-1] = iVar1;
      piVar2 = piVar2 + 0x80;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635750);
  }
  return;
}

