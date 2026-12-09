/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040277f thunk_FUN_0041bf50
 * Signature and identifiers may be inferred. Body: 0040277f-00402783
 * Decompiler message: 
 */

void thunk_FUN_0041bf50(float *param_1,float *param_2,float *param_3,undefined4 param_4)

{
  float *pfVar1;
  float fVar2;
  uint uVar3;
  float *pfVar4;
  float afStack_58 [22];
  
  uVar3 = 0;
  pfVar4 = afStack_58;
  do {
    if ((uVar3 & 1) == 0) {
      fVar2 = *param_2;
    }
    else {
      fVar2 = *param_3;
    }
    pfVar4[-2] = fVar2;
    pfVar1 = pfVar4 + -2;
    if ((uVar3 & 2) == 0) {
      fVar2 = param_2[1];
    }
    else {
      fVar2 = param_3[1];
    }
    pfVar4[-1] = fVar2;
    if ((uVar3 & 4) == 0) {
      fVar2 = param_2[2];
    }
    else {
      fVar2 = param_3[2];
    }
    *pfVar4 = fVar2;
    thunk_FUN_00466840(pfVar1,pfVar1,param_4);
    uVar3 = uVar3 + 1;
    *pfVar1 = *pfVar1 + *param_1;
    pfVar4[-1] = pfVar4[-1] + param_1[1];
    *pfVar4 = param_1[2] + *pfVar4;
    pfVar4 = pfVar4 + 3;
  } while ((int)uVar3 < 8);
  return;
}

