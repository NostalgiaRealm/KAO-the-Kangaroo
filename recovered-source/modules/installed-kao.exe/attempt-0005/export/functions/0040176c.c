/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040176c thunk_FUN_0044ff50
 * Signature and identifiers may be inferred. Body: 0040176c-00401770
 * Decompiler message: 
 */

void thunk_FUN_0044ff50(float *param_1,float *param_2,int param_3,int param_4,int param_5,
                       int param_6,int param_7,int param_8)

{
  float *pfVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  float10 fVar5;
  
  iVar3 = FUN_00450100(param_2,param_3,0x3c,param_4);
  pfVar1 = param_2 + iVar3 * 0xf;
  param_4 = param_4 - (int)param_2[iVar3 * 0xf];
  if (((param_4 != 0) || (param_5 != 0)) && (param_6 != 2)) {
    if (iVar3 == param_3 + -1) {
      if (param_8 == 0) goto LAB_0044ff94;
      fVar2 = (float)(uint)(param_5 + param_4 * 4) /
              (float)(((int)*pfVar1 * 0x3fffffff + param_7) * 4);
    }
    else {
      param_2 = param_2 + (iVar3 * 3 + 3) * 5;
      fVar2 = (float)(uint)(param_5 + param_4 * 4) / (float)(((int)*param_2 - (int)*pfVar1) * 4);
    }
    if (param_6 == 0) {
      fVar5 = (float10)FUN_0044fe20(fVar2,pfVar1[0xe],param_2[0xd]);
      iVar4 = (int)pfVar1 - (int)param_2;
      iVar3 = 3;
      do {
        param_2 = param_2 + 1;
        iVar3 = iVar3 + -1;
        *param_1 = (float)(fVar5 * (float10)*param_2 +
                          ((float10)1.0 - fVar5) * (float10)*(float *)(iVar4 + (int)param_2));
        param_1 = param_1 + 1;
      } while (iVar3 != 0);
      return;
    }
    thunk_FUN_0044fc00(param_1,pfVar1,param_2,fVar2);
    return;
  }
LAB_0044ff94:
  *param_1 = pfVar1[1];
  param_1[1] = pfVar1[2];
  param_1[2] = pfVar1[3];
  return;
}

