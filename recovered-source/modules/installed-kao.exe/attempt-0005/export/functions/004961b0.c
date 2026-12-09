/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004961b0 reviewed_ilt_target_004961b0
 * Signature and identifiers may be inferred. Body: 004961b0-004961ea
 * Decompiler message: 
 */

void reviewed_ilt_target_004961b0(int param_1)

{
  uint uVar1;
  int *piVar2;
  
  uVar1 = 0;
  piVar2 = DAT_005c8bdc;
  if (DAT_005c8be0 != 0) {
    do {
      if (*piVar2 == param_1) break;
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (uVar1 < DAT_005c8be0);
  }
  DAT_005c8bdc[uVar1] = DAT_005c8bdc[DAT_005c8be0 - 1];
  DAT_005c8be0 = DAT_005c8be0 - 1;
  return;
}

