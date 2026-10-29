/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a8b thunk_FUN_0049de80
 * Signature and identifiers may be inferred. Body: 00402a8b-00402a8f
 * Decompiler message: 
 */

void thunk_FUN_0049de80(int param_1,float param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (DAT_005e3564 != 0) {
    return;
  }
  if (((float)(&DAT_005ccfa8)[param_1 * 9] == param_2) && (param_3 == 0)) {
    return;
  }
  if (DAT_005ccf80 == 0x2b11) {
    piVar1 = (int *)(&DAT_005ccf98)[param_1 * 9];
    iVar2 = *piVar1;
    uVar3 = __ftol();
    (**(code **)(iVar2 + 0x44))(piVar1,uVar3);
  }
  if (DAT_005ccf80 == 0x5622) {
    piVar1 = (int *)(&DAT_005ccf98)[param_1 * 9];
    if (DAT_005e3564 != 0) goto LAB_0049df41;
    iVar2 = *piVar1;
    uVar3 = __ftol();
    (**(code **)(iVar2 + 0x44))(piVar1,uVar3);
  }
  if ((DAT_005ccf80 == 0xac44) && (piVar1 = (int *)(&DAT_005ccf98)[param_1 * 9], DAT_005e3564 == 0))
  {
    iVar2 = *piVar1;
    uVar3 = __ftol();
    (**(code **)(iVar2 + 0x44))(piVar1,uVar3);
  }
LAB_0049df41:
  (&DAT_005ccfa8)[param_1 * 9] = param_2;
  return;
}

