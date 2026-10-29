// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004016d1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004507d0(undefined1 *param_1,int *param_2,int param_3,int param_4,int param_5,
                       int param_6)

{
  int *piVar1;
  float fVar2;
  undefined1 uVar3;
  int iVar4;
  
  if (param_3 == 0) {
    *param_1 = 0xff;
    param_1[1] = 0xff;
    param_1[2] = 0xff;
    return;
  }
  iVar4 = FUN_00450100(param_2,param_3,0x10,param_4);
  piVar1 = param_2 + iVar4 * 4;
  param_4 = param_4 - param_2[iVar4 * 4];
  if ((double)param_4 == _DAT_004c7280) {
LAB_0045082c:
    *param_1 = (char)piVar1[1];
    param_1[1] = *(undefined1 *)((int)piVar1 + 5);
    param_1[2] = *(undefined1 *)((int)piVar1 + 6);
    return;
  }
  if (iVar4 == param_3 + -1) {
    if (param_6 == 0) goto LAB_0045082c;
    fVar2 = (float)param_4 / (float)(param_5 - *piVar1);
  }
  else {
    param_2 = param_2 + (iVar4 + 1) * 4;
    fVar2 = (float)param_4 / (float)(*param_2 - *piVar1);
  }
  FUN_0044fe20(fVar2,piVar1[3],param_2[2]);
  uVar3 = __ftol();
  *param_1 = uVar3;
  uVar3 = __ftol();
  param_1[1] = uVar3;
  uVar3 = __ftol();
  param_1[2] = uVar3;
  return;
}


