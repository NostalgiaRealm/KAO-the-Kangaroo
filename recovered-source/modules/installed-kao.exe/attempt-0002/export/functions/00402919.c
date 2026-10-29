/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402919 thunk_FUN_00450150
 * Signature and identifiers may be inferred. Body: 00402919-0040291d
 * Decompiler message: 
 */

void thunk_FUN_00450150(float *param_1,int *param_2,int param_3,int param_4,int param_5,int param_6,
                       int param_7,int param_8)

{
  int *piVar1;
  int *piVar2;
  float fVar3;
  int iVar4;
  
  iVar4 = FUN_00450100(param_2,param_3,0x3c,param_4);
  piVar1 = param_2 + iVar4 * 0xf;
  piVar2 = param_2 + iVar4 * 0xf;
  if (param_6 == 2) {
    *param_1 = 0.0;
    param_1[1] = 0.0;
    param_1[2] = 0.0;
    return;
  }
  if (iVar4 == param_3 + -1) {
    if (param_8 == 0) {
      *param_1 = (float)piVar2[1];
      param_1[1] = (float)piVar2[2];
      param_1[2] = (float)piVar2[3];
      return;
    }
    fVar3 = (float)(uint)(param_5 + (param_4 - *piVar1) * 4) /
            (float)((*piVar2 * 0x3fffffff + param_7) * 4);
  }
  else {
    param_2 = param_2 + (iVar4 * 3 + 3) * 5;
    fVar3 = (float)(uint)(param_5 + (param_4 - *piVar1) * 4) / (float)((*param_2 - *piVar2) * 4);
  }
  if (param_6 == 0) {
    *param_1 = (float)param_2[1] - (float)piVar2[1];
    param_1[1] = (float)param_2[2] - (float)piVar2[2];
    param_1[2] = (float)param_2[3] - (float)piVar2[3];
    return;
  }
  thunk_FUN_0044fcd0(param_1,piVar2,param_2,fVar3);
  return;
}

