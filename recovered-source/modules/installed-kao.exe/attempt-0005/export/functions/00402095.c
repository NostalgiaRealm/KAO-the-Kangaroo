/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402095 thunk_FUN_00414ae0
 * Signature and identifiers may be inferred. Body: 00402095-00402099
 * Decompiler message: 
 */

void thunk_FUN_00414ae0(int param_1,float *param_2,int param_3,int param_4,int param_5,int param_6,
                       float param_7)

{
  float *pfVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  
  iVar9 = *(int *)(param_1 + 0x4c);
  param_6 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_5 * 0x28) + param_6;
  pfVar1 = (float *)(iVar9 + (*(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_3 * 0x28) + param_4)
                             * 0xc);
  iVar2 = iVar9 + param_6 * 0xc;
  fVar3 = *(float *)(iVar2 + 4);
  fVar4 = pfVar1[1];
  fVar5 = pfVar1[1];
  fVar6 = *(float *)(iVar2 + 8);
  fVar7 = pfVar1[2];
  fVar8 = pfVar1[2];
  *param_2 = -((*(float *)(iVar9 + param_6 * 0xc) - *pfVar1) * param_7 + *pfVar1);
  param_2[1] = (fVar6 - fVar7) * param_7 + fVar8;
  param_2[2] = -((fVar3 - fVar4) * param_7 + fVar5);
  return;
}

