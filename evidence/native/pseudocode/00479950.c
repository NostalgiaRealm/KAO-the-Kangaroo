// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00479950

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00479950(uint *param_1)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  undefined4 uVar9;
  int iVar10;
  float *pfVar11;
  float *pfVar12;
  float afStack_128 [20];
  undefined4 uStack_d8;
  int iStack_d4;
  int iStack_d0;
  undefined1 *puStack_cc;
  undefined1 *puStack_c8;
  float *pfStack_c4;
  float *pfStack_c0;
  uint local_ac;
  int local_a8;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 uStack_90;
  float local_8c;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  undefined1 local_74 [12];
  float local_68 [26];
  
  if ((int)*param_1 < (int)param_1[1]) {
    pfStack_c0 = (float *)(param_1 + 7);
    pfStack_c4 = (float *)(*param_1 * 0x60 + param_1[5]);
    puStack_c8 = (undefined1 *)0x47997f;
    thunk_FUN_004796a0();
    *param_1 = *param_1 + 1;
  }
  local_ac = 0;
  if (*param_1 != 0) {
    local_a8 = 0;
    do {
      iVar10 = local_a8 + param_1[5];
      pfStack_c0 = &local_8c;
      pfStack_c4 = &local_80;
      fVar2 = (float)*(int *)(iVar10 + 0x48);
      puStack_c8 = local_74;
      local_80 = fVar2 * *(float *)(iVar10 + 0xc);
      local_7c = fVar2 * *(float *)(iVar10 + 0x10);
      local_78 = fVar2 * *(float *)(iVar10 + 0x14);
      local_84 = (fVar2 - _DAT_004c707c) * (float)_DAT_004c7108;
      local_8c = local_84 * *(float *)(iVar10 + 0x18);
      local_88 = local_84 * *(float *)(iVar10 + 0x1c);
      local_84 = local_84 * *(float *)(iVar10 + 0x20);
      puStack_cc = (undefined1 *)0x4799f9;
      thunk_FUN_00478eb0();
      puStack_cc = local_74;
      iStack_d0 = iVar10 + 0x24;
      uStack_d8 = 0x479a08;
      iStack_d4 = iVar10;
      thunk_FUN_00478eb0();
      uStack_90 = 0;
      local_94 = DAT_005a95b4;
      pfStack_c0 = (float *)0x479a2f;
      uVar9 = __ftol();
      *(undefined4 *)(iVar10 + 0x48) = uVar9;
      uVar1 = param_1[5];
      pfVar11 = (float *)(uVar1 + local_a8);
      if (*(float *)(uVar1 + 0x34 + local_a8) < *(float *)(uVar1 + 4 + local_a8)) {
        pfVar12 = (float *)pfVar11[0x15];
        fVar2 = *pfVar11;
        fVar7 = (float)_DAT_004c7070;
        fVar3 = pfVar11[1];
        fVar4 = pfVar11[1];
        fVar5 = pfVar11[2];
        fVar6 = pfVar11[2];
        fVar8 = (float)_DAT_004c78a8;
        *pfVar12 = *pfVar11;
        pfVar12[1] = fVar4;
        pfVar12[3] = fVar2 - fVar7;
        pfVar12[2] = fVar5;
        pfVar12[4] = fVar3 + fVar8;
        pfVar12[5] = fVar6;
      }
      else {
        if ((pfVar11[0x17] == 0.0) &&
           (SQRT((*pfVar11 - DAT_00578d24) * (*pfVar11 - DAT_00578d24) +
                 (pfVar11[1] - DAT_00578d28) * (pfVar11[1] - DAT_00578d28) +
                 (pfVar11[2] - DAT_00578d2c) * (pfVar11[2] - DAT_00578d2c)) < (float)_DAT_004c71e0))
        {
          local_68[0] = *pfVar11;
          pfStack_c0 = (float *)&local_98;
          local_68[2] = pfVar11[2];
          local_68[1] = pfVar11[0xd];
          pfVar11 = local_68;
          pfVar12 = afStack_128;
          for (iVar10 = 0x1a; iVar10 != 0; iVar10 = iVar10 + -1) {
            *pfVar12 = *pfVar11;
            pfVar11 = pfVar11 + 1;
            pfVar12 = pfVar12 + 1;
          }
          local_98 = 0x3f19999a;
          thunk_FUN_0047a180();
        }
        pfStack_c0 = (float *)(param_1 + 7);
        pfStack_c4 = (float *)(local_a8 + param_1[5]);
        puStack_c8 = (undefined1 *)0x479af1;
        thunk_FUN_004796a0();
      }
      local_ac = local_ac + 1;
      local_a8 = local_a8 + 0x60;
    } while (local_ac < *param_1);
  }
  return;
}


