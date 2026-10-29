/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00479950 FUN_00479950
 * Signature and identifiers may be inferred. Body: 00479950-00479b77
 * Decompiler message: 
 */

void FUN_00479950(uint *param_1)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  undefined4 uVar7;
  int iVar8;
  float *pfVar9;
  float *pfVar10;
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
      iVar8 = local_a8 + param_1[5];
      pfStack_c0 = &local_8c;
      pfStack_c4 = &local_80;
      fVar2 = (float)*(int *)(iVar8 + 0x48);
      puStack_c8 = local_74;
      local_80 = fVar2 * *(float *)(iVar8 + 0xc);
      local_7c = fVar2 * *(float *)(iVar8 + 0x10);
      local_78 = fVar2 * *(float *)(iVar8 + 0x14);
      local_84 = (fVar2 - 1.0) * 0.5;
      local_8c = local_84 * *(float *)(iVar8 + 0x18);
      local_88 = local_84 * *(float *)(iVar8 + 0x1c);
      local_84 = local_84 * *(float *)(iVar8 + 0x20);
      puStack_cc = (undefined1 *)0x4799f9;
      thunk_FUN_00478eb0();
      puStack_cc = local_74;
      iStack_d0 = iVar8 + 0x24;
      uStack_d8 = 0x479a08;
      iStack_d4 = iVar8;
      thunk_FUN_00478eb0();
      uStack_90 = 0;
      local_94 = DAT_005a95b4;
      pfStack_c0 = (float *)0x479a2f;
      uVar7 = __ftol();
      *(undefined4 *)(iVar8 + 0x48) = uVar7;
      uVar1 = param_1[5];
      pfVar9 = (float *)(uVar1 + local_a8);
      if (*(float *)(uVar1 + 0x34 + local_a8) < *(float *)(uVar1 + 4 + local_a8)) {
        pfVar10 = (float *)pfVar9[0x15];
        fVar2 = *pfVar9;
        fVar3 = pfVar9[1];
        fVar4 = pfVar9[1];
        fVar5 = pfVar9[2];
        fVar6 = pfVar9[2];
        *pfVar10 = *pfVar9;
        pfVar10[1] = fVar4;
        pfVar10[3] = fVar2 - 1.0;
        pfVar10[2] = fVar5;
        pfVar10[4] = fVar3 + 25.0;
        pfVar10[5] = fVar6;
      }
      else {
        if ((pfVar9[0x17] == 0.0) &&
           (SQRT((*pfVar9 - DAT_00578d24) * (*pfVar9 - DAT_00578d24) +
                 (pfVar9[1] - DAT_00578d28) * (pfVar9[1] - DAT_00578d28) +
                 (pfVar9[2] - DAT_00578d2c) * (pfVar9[2] - DAT_00578d2c)) < 512.0)) {
          local_68[0] = *pfVar9;
          pfStack_c0 = (float *)&local_98;
          local_68[2] = pfVar9[2];
          local_68[1] = pfVar9[0xd];
          pfVar9 = local_68;
          pfVar10 = afStack_128;
          for (iVar8 = 0x1a; iVar8 != 0; iVar8 = iVar8 + -1) {
            *pfVar10 = *pfVar9;
            pfVar9 = pfVar9 + 1;
            pfVar10 = pfVar10 + 1;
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

