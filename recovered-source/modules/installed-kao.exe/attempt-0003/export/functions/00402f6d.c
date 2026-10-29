/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f6d thunk_FUN_004506c0
 * Signature and identifiers may be inferred. Body: 00402f6d-00402f71
 * Decompiler message: 
 */

float10 thunk_FUN_004506c0(int *param_1,int param_2,int param_3,float param_4,int param_5,
                          int param_6)

{
  float fVar1;
  int iVar2;
  int *piVar3;
  float10 fVar4;
  
  if (param_2 == 0) {
    return (float10)param_4;
  }
  iVar2 = FUN_00450100(param_1,param_2,0x10,param_3);
  piVar3 = param_1 + iVar2 * 4;
  param_3 = param_3 - *piVar3;
  if (param_3 == 0) {
LAB_004506fd:
    return (float10)(float)piVar3[1];
  }
  if (iVar2 == param_2 + -1) {
    if (param_6 == 0) goto LAB_004506fd;
    fVar1 = (float)param_3 / (float)(param_5 - *param_1);
  }
  else {
    param_1 = param_1 + (iVar2 + 1) * 4;
    fVar1 = (float)param_3 / (float)(*param_1 - *piVar3);
  }
  fVar4 = (float10)FUN_0044fe20(fVar1,piVar3[3],param_1[2]);
  return fVar4 * (float10)(float)piVar3[1] + ((float10)1.0 - fVar4) * (float10)(float)param_1[1];
}

