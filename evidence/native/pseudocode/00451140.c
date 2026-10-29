// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00451140

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00451140(undefined4 *param_1,float param_2)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  pfVar1 = (float *)(param_1 + 0xc);
  fVar2 = (float)param_1[7];
  local_c = *pfVar1;
  local_8 = param_1[0xd];
  local_4 = param_1[0xe];
  fVar3 = *pfVar1;
  fVar4 = (float)param_1[0xd];
  fVar5 = (float)param_1[0xe];
  do {
    if (param_2 < fVar2) {
LAB_00451244:
      param_1[7] = (float)param_1[7] - param_2;
      thunk_FUN_00450eb0(param_1,&local_c,pfVar1);
      return param_1[5];
    }
    fVar2 = (float)param_1[6] + (float)_DAT_004c7410;
    param_1[6] = fVar2;
    fVar6 = (float)(uint)param_1[1];
    if (fVar6 <= fVar2) {
      if (param_1[2] == 0) {
        param_1[5] = 1;
        goto LAB_00451244;
      }
      param_1[6] = fVar2 - fVar6;
    }
    thunk_FUN_00450b60(pfVar1,*param_1,param_1[1],param_1[6],param_1[2]);
    fVar2 = fVar3 - *pfVar1;
    fVar6 = fVar4 - (float)param_1[0xd];
    fVar7 = fVar5 - (float)param_1[0xe];
    fVar3 = *pfVar1;
    fVar4 = (float)param_1[0xd];
    fVar5 = (float)param_1[0xe];
    fVar2 = SQRT(fVar6 * fVar6 + fVar2 * fVar2 + fVar7 * fVar7) + (float)param_1[7];
    param_1[7] = fVar2;
  } while( true );
}


