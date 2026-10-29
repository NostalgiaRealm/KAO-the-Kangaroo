// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048cde0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048cde0(int param_1,int param_2,float *param_3,undefined4 param_4,int param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  bool bVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  float *pfVar12;
  float local_a4;
  float local_98;
  float local_4c [3];
  int local_40;
  float local_3c;
  float local_38;
  float local_34;
  int local_30;
  float local_2c;
  float local_28;
  float local_24;
  int local_20;
  int local_8;
  int local_4;
  
  if (param_5 == 0) {
    pfVar11 = *(float **)(param_1 + 0x18);
    pfVar12 = local_4c;
    for (iVar9 = 0xc; iVar9 != 0; iVar9 = iVar9 + -1) {
      *pfVar12 = *pfVar11;
      pfVar11 = pfVar11 + 1;
      pfVar12 = pfVar12 + 1;
    }
    fVar7 = local_3c;
    fVar3 = local_38;
    fVar4 = local_34;
    fVar1 = local_2c;
    fVar8 = local_28;
    fVar2 = local_24;
    if (local_40 != 0) goto LAB_0048d1d0;
  }
  else {
    bVar6 = true;
    fVar1 = *param_3;
    fVar7 = param_3[1] + _DAT_004c7134;
    fVar2 = param_3[2];
    DAT_0058cbe8 = 0;
    iVar9 = thunk_FUN_00444d60();
    if (iVar9 == 0) {
      bVar6 = false;
    }
    else {
      if ((local_8 != 0) || (*(int *)(local_4 + 0x60) == 0)) {
        bVar6 = false;
      }
      DAT_0058cbe8 = local_4;
    }
    fVar8 = fVar2 + _DAT_004c776c;
    fVar5 = fVar1 + _DAT_004c776c;
    __ftol();
    thunk_FUN_00466840();
    fVar3 = (fVar7 - fVar7) + fVar7;
    thunk_FUN_00466840();
    fVar4 = (fVar7 - fVar7) + fVar7;
    local_98 = fVar3 + (float)_DAT_004c71f0;
    local_a4 = fVar4 + (float)_DAT_004c71f0;
    iVar9 = thunk_FUN_00444d60();
    iVar10 = thunk_FUN_00444d60();
    if (iVar10 + iVar9 != 2) {
      bVar6 = false;
    }
    if (((_DAT_004c71f0 <= 6.0) || (_DAT_004c71f0 <= 3.0)) || (_DAT_004c71f0 <= 3.0)) {
      bVar6 = false;
      local_a4 = fVar4;
      local_98 = fVar3;
    }
    local_4c[1] = fVar7 + _DAT_004c7278;
    local_4c[0] = fVar1;
    local_4c[2] = fVar2;
    local_3c = fVar1;
    fVar7 = fVar1 + (fVar1 - fVar1);
    local_38 = local_4c[1];
    fVar3 = local_98 + _DAT_004c7278;
    local_34 = fVar2;
    fVar4 = fVar2 + (fVar8 - fVar2);
    local_2c = fVar1;
    fVar1 = fVar1 + (fVar5 - fVar1);
    local_28 = local_4c[1];
    fVar8 = local_a4 + _DAT_004c7278;
    local_24 = fVar2;
    fVar2 = (fVar2 - fVar2) + fVar2;
    if (bVar6) {
LAB_0048d1d0:
      local_24 = fVar2;
      local_28 = fVar8;
      local_2c = fVar1;
      local_34 = fVar4;
      local_38 = fVar3;
      local_3c = fVar7;
      local_20 = param_2 * 0x1000000 + 0x999999;
      goto LAB_0048d196;
    }
  }
  local_20 = 0;
LAB_0048d196:
  local_40 = local_20;
  local_30 = local_20;
  thunk_FUN_00496940();
  return;
}


