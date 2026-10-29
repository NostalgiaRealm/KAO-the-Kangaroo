/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048cde0 FUN_0048cde0
 * Signature and identifiers may be inferred. Body: 0048cde0-0048d18f;0048d191-0048d1f2
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x0048d0d8) */

void FUN_0048cde0(int param_1,int param_2,float *param_3,undefined4 param_4,int param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  float *pfVar11;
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
    pfVar10 = *(float **)(param_1 + 0x18);
    pfVar11 = local_4c;
    for (iVar8 = 0xc; iVar8 != 0; iVar8 = iVar8 + -1) {
      *pfVar11 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      pfVar11 = pfVar11 + 1;
    }
    fVar5 = local_3c;
    fVar6 = local_38;
    fVar7 = local_34;
    fVar1 = local_2c;
    fVar3 = local_28;
    fVar2 = local_24;
    if (local_40 != 0) goto LAB_0048d1d0;
  }
  else {
    bVar4 = true;
    fVar1 = *param_3;
    fVar3 = param_3[1] + 16.0;
    fVar2 = param_3[2];
    DAT_0058cbe8 = 0;
    iVar8 = thunk_FUN_00444d60();
    if (iVar8 == 0) {
      bVar4 = false;
    }
    else {
      if ((local_8 != 0) || (*(int *)(local_4 + 0x60) == 0)) {
        bVar4 = false;
      }
      DAT_0058cbe8 = local_4;
    }
    __ftol();
    thunk_FUN_00466840();
    thunk_FUN_00466840();
    iVar8 = thunk_FUN_00444d60();
    iVar9 = thunk_FUN_00444d60();
    if (iVar9 + iVar8 != 2) {
      bVar4 = false;
    }
    local_4c[1] = fVar3 + 2.0;
    local_4c[0] = fVar1;
    local_4c[2] = fVar2;
    local_3c = fVar1;
    fVar5 = fVar1 + (fVar1 - fVar1);
    local_38 = local_4c[1];
    fVar6 = (fVar3 - fVar3) + fVar3 + 16.0 + 2.0;
    local_34 = fVar2;
    fVar7 = fVar2 + ((fVar2 + 48.0) - fVar2);
    local_2c = fVar1;
    fVar1 = fVar1 + ((fVar1 + 48.0) - fVar1);
    local_28 = local_4c[1];
    fVar3 = (fVar3 - fVar3) + fVar3 + 16.0 + 2.0;
    local_24 = fVar2;
    fVar2 = (fVar2 - fVar2) + fVar2;
    if (bVar4) {
LAB_0048d1d0:
      local_24 = fVar2;
      local_28 = fVar3;
      local_2c = fVar1;
      local_34 = fVar7;
      local_38 = fVar6;
      local_3c = fVar5;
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

