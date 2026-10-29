/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402284 thunk_FUN_0044fc00
 * Signature and identifiers may be inferred. Body: 00402284-00402288
 * Decompiler message: 
 */

void thunk_FUN_0044fc00(float *param_1,int param_2,int param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  
  fVar1 = param_4 * param_4;
  fVar2 = fVar1 * param_4;
  iVar4 = 3;
  pfVar3 = (float *)(param_3 + 4);
  do {
    iVar4 = iVar4 + -1;
    *param_1 = (((fVar2 + fVar2) - fVar1 * 3.0) + 1.0) *
               *(float *)((param_2 - param_3) + -4 + (int)(pfVar3 + 1)) +
               (fVar1 * 3.0 - (fVar2 + fVar2)) * *pfVar3 +
               (fVar2 - fVar1) * pfVar3[3] +
               ((fVar2 - (fVar1 + fVar1)) + param_4) *
               *(float *)((param_2 - param_3) + 0x18 + (int)pfVar3);
    pfVar3 = pfVar3 + 1;
    param_1 = param_1 + 1;
  } while (iVar4 != 0);
  return;
}

