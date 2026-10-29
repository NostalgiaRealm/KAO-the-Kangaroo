/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402360 thunk_FUN_00450b60
 * Signature and identifiers may be inferred. Body: 00402360-00402364
 * Decompiler message: 
 */

void thunk_FUN_00450b60(undefined4 *param_1,int param_2,int param_3,float param_4,int param_5)

{
  undefined4 *puVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  float *pfVar6;
  int iVar7;
  float *pfVar8;
  
  FUN_004b49eb((double)param_4);
  iVar4 = __ftol();
  if (iVar4 == param_3 + -1) {
    iVar7 = param_2;
    if (param_5 == 0) {
      puVar1 = (undefined4 *)(param_2 + iVar4 * 0x24);
      *param_1 = *puVar1;
      param_1[1] = puVar1[1];
      param_1[2] = puVar1[2];
      return;
    }
  }
  else {
    iVar7 = param_2 + (iVar4 * 9 + 9) * 4;
  }
  pfVar8 = (float *)(param_2 + iVar4 * 0x24);
  param_4 = param_4 - (float)iVar4;
  iVar4 = 3;
  fVar2 = param_4 * param_4;
  fVar3 = fVar2 * param_4;
  pfVar5 = pfVar8;
  do {
    pfVar6 = pfVar5 + 1;
    iVar4 = iVar4 + -1;
    *(float *)((int)param_1 + (-4 - (int)pfVar8) + (int)pfVar6) =
         (((fVar3 + fVar3) - fVar2 * 3.0) + 1.0) * *pfVar5 +
         (fVar2 * 3.0 - (fVar3 + fVar3)) * *(float *)((iVar7 - (int)pfVar8) + -4 + (int)pfVar6) +
         (param_4 + (fVar3 - (fVar2 + fVar2))) * pfVar5[6] +
         (fVar3 - fVar2) * *(float *)((iVar7 - (int)pfVar8) + 0xc + (int)pfVar5);
    pfVar5 = pfVar6;
  } while (iVar4 != 0);
  return;
}

