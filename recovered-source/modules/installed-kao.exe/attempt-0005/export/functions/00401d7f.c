/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d7f reviewed_ilt_target_0049e0e0
 * Signature and identifiers may be inferred. Body: 00401d7f-00401d83
 * Decompiler message: 
 */

void reviewed_ilt_target_0049e0e0(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  
  uVar1 = (&DAT_005ccfa8)[param_1 * 9];
  if (DAT_005e3564 != 0) {
    return;
  }
  if (DAT_005ccf80 == 0x2b11) {
    piVar2 = (int *)(&DAT_005ccf98)[param_1 * 9];
    iVar3 = *piVar2;
    uVar4 = __ftol();
    (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
  }
  if (DAT_005ccf80 == 0x5622) {
    piVar2 = (int *)(&DAT_005ccf98)[param_1 * 9];
    if (DAT_005e3564 != 0) goto LAB_0049e18e;
    iVar3 = *piVar2;
    uVar4 = __ftol();
    (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
  }
  if ((DAT_005ccf80 == 0xac44) && (piVar2 = (int *)(&DAT_005ccf98)[param_1 * 9], DAT_005e3564 == 0))
  {
    iVar3 = *piVar2;
    uVar4 = __ftol();
    (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
  }
LAB_0049e18e:
  (&DAT_005ccfa8)[param_1 * 9] = uVar1;
  return;
}

