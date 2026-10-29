/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040220c thunk_FUN_004a33c0
 * Signature and identifiers may be inferred. Body: 0040220c-00402210
 * Decompiler message: 
 */

void thunk_FUN_004a33c0(undefined4 *param_1,undefined4 *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  int iVar5;
  
  if (param_4 == 0.0) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    return;
  }
  fVar1 = param_4 * param_4;
  fVar2 = fVar1 * param_4;
  iVar5 = 3;
  pfVar3 = param_3;
  do {
    pfVar4 = pfVar3 + 1;
    iVar5 = iVar5 + -1;
    *(float *)((int)param_1 + (-4 - (int)param_3) + (int)pfVar4) =
         (((fVar2 + fVar2) - fVar1 * 3.0) + 1.0) *
         *(float *)((int)param_2 + (-4 - (int)param_3) + (int)pfVar4) +
         (fVar1 * 3.0 - (fVar2 + fVar2)) * *pfVar3 +
         (fVar2 - fVar1) * pfVar3[3] +
         ((fVar2 - (fVar1 + fVar1)) + param_4) *
         *(float *)((int)param_2 + (0x18 - (int)param_3) + (int)pfVar3);
    pfVar3 = pfVar4;
  } while (iVar5 != 0);
  return;
}

