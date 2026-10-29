/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402914 thunk_FUN_00415b70
 * Signature and identifiers may be inferred. Body: 00402914-00402918
 * Decompiler message: 
 */

void thunk_FUN_00415b70(int param_1,float param_2,float *param_3,int param_4)

{
  float fVar1;
  int iVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  float *pfVar6;
  int *piVar7;
  int iVar8;
  int aiStack_100 [64];
  
  thunk_FUN_0042e7f0(param_3,param_3,&DAT_004cde7c);
  iVar4 = (int)param_2 * 0x60 + *(int *)(param_1 + 0x40);
  *(float *)(iVar4 + 0x44) = *(float *)(iVar4 + 0x44) + *param_3;
  *(float *)(iVar4 + 0x48) = *(float *)(iVar4 + 0x48) + param_3[1];
  *(float *)(iVar4 + 0x4c) = *(float *)(iVar4 + 0x4c) + param_3[2];
  if (param_4 != 0) {
    iVar2 = *(int *)(param_1 + 0x3c);
    iVar8 = (int)param_2 + 1;
    aiStack_100[(int)param_2] = 1;
    if (iVar8 < iVar2) {
      piVar7 = aiStack_100 + iVar8;
      pfVar5 = (float *)(iVar4 + 0x4c);
      do {
        fVar3 = pfVar5[0xf];
        pfVar6 = pfVar5 + 0x18;
        if (((fVar3 == -NAN) || ((uint)fVar3 < (uint)param_2)) || (aiStack_100[(int)fVar3] == 0)) {
          *piVar7 = 0;
        }
        else {
          fVar3 = pfVar5[0x16];
          fVar1 = *param_3;
          *piVar7 = 1;
          pfVar5[0x16] = fVar3 + fVar1;
          pfVar5[0x17] = pfVar5[0x17] + param_3[1];
          *pfVar6 = param_3[2] + *pfVar6;
        }
        iVar8 = iVar8 + 1;
        piVar7 = piVar7 + 1;
        pfVar5 = pfVar6;
      } while (iVar8 < *(int *)(param_1 + 0x3c));
    }
  }
  return;
}

