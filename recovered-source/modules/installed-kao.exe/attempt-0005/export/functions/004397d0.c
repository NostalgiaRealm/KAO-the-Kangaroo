/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004397d0 FUN_004397d0
 * Signature and identifiers may be inferred. Body: 004397d0-00439ccc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004397d0(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  undefined4 *puVar10;
  float *pfVar11;
  undefined4 *puVar12;
  float *pfVar13;
  float10 fVar14;
  float10 fVar15;
  float *local_88;
  uint local_84;
  int local_7c;
  uint local_78;
  uint local_74;
  float local_60 [8];
  undefined4 local_40 [8];
  undefined4 local_20 [8];
  
  if ((*(byte *)(param_2 + param_3) & *(byte *)(param_2 + param_5) & *(byte *)(param_2 + param_4))
      == 0) {
    bVar2 = *(byte *)(param_2 + param_5) | *(byte *)(param_2 + param_4) |
            *(byte *)(param_2 + param_3);
    pfVar9 = (float *)(param_3 * 0x20 + param_1);
    pfVar7 = local_60;
    for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
      *pfVar7 = *pfVar9;
      pfVar9 = pfVar9 + 1;
      pfVar7 = pfVar7 + 1;
    }
    puVar10 = (undefined4 *)(param_4 * 0x20 + param_1);
    puVar12 = local_40;
    for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar12 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar12 = puVar12 + 1;
    }
    puVar10 = (undefined4 *)(param_5 * 0x20 + param_1);
    puVar12 = local_20;
    for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar12 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar12 = puVar12 + 1;
    }
    local_88 = local_60;
    local_78 = 3;
    if ((bVar2 & 1) != 0) {
      pfVar7 = (float *)&DAT_00526df0;
      local_88 = (float *)0x0;
      pfVar9 = local_60;
      fVar14 = (float10)_DAT_005265bc * (float10)local_60[1] +
               (float10)local_60[0] * (float10)_DAT_005265b8 + (float10)_DAT_005265c0;
      iVar4 = 0;
      local_7c = 3;
      bVar1 = (float10)0.0 <= fVar14;
      do {
        iVar4 = iVar4 + 1;
        pfVar6 = local_60;
        if (iVar4 != 3) {
          pfVar6 = pfVar9 + 8;
        }
        if (bVar1 != false) {
          pfVar8 = pfVar7 + 8;
          local_88 = (float *)((int)local_88 + 1);
          pfVar11 = pfVar9;
          pfVar13 = pfVar7;
          for (iVar5 = 8; pfVar7 = pfVar8, iVar5 != 0; iVar5 = iVar5 + -1) {
            *pfVar13 = *pfVar11;
            pfVar11 = pfVar11 + 1;
            pfVar13 = pfVar13 + 1;
          }
        }
        fVar15 = (float10)_DAT_005265b8 * (float10)*pfVar6 +
                 (float10)_DAT_005265bc * (float10)pfVar6[1] + (float10)_DAT_005265c0;
        if (bVar1 != (float10)0.0 <= fVar15) {
          if ((float10)0.0 < fVar14) {
            fVar14 = fVar15 / (fVar15 - fVar14);
            pfVar11 = pfVar6;
            pfVar6 = pfVar9;
          }
          else {
            fVar14 = fVar14 / (fVar14 - fVar15);
            pfVar11 = pfVar9;
          }
          thunk_FUN_00439e10(pfVar7,pfVar11,pfVar6,(float)fVar14,1);
          pfVar7 = pfVar7 + 8;
          local_88 = (float *)((int)local_88 + 1);
        }
        pfVar6 = local_88;
        pfVar9 = pfVar9 + 8;
        fVar14 = (float10)(double)fVar15;
        local_7c = local_7c + -1;
        bVar1 = (float10)0.0 <= fVar15;
      } while (local_7c != 0);
      local_88 = (float *)&DAT_00526df0;
      local_78 = ((int)pfVar6 < 3) - 1 & (uint)pfVar6;
    }
    if ((bVar2 & 2) != 0) {
      pfVar9 = (float *)&DAT_005275f0;
      local_84 = 0;
      fVar14 = (float10)_DAT_005265c4 * (float10)*local_88 +
               (float10)_DAT_005265c8 * (float10)local_88[1] + (float10)_DAT_005265cc;
      uVar3 = 0;
      pfVar7 = local_88;
      local_74 = local_78;
      bVar1 = (float10)0.0 <= fVar14;
      if ((int)local_78 < 1) {
        local_78 = 0;
      }
      else {
        do {
          uVar3 = uVar3 + 1;
          pfVar6 = local_88;
          if (uVar3 != local_78) {
            pfVar6 = pfVar7 + 8;
          }
          if (bVar1 != false) {
            pfVar8 = pfVar9 + 8;
            local_84 = local_84 + 1;
            pfVar11 = pfVar7;
            pfVar13 = pfVar9;
            for (iVar4 = 8; pfVar9 = pfVar8, iVar4 != 0; iVar4 = iVar4 + -1) {
              *pfVar13 = *pfVar11;
              pfVar11 = pfVar11 + 1;
              pfVar13 = pfVar13 + 1;
            }
          }
          fVar15 = (float10)_DAT_005265c4 * (float10)*pfVar6 +
                   (float10)_DAT_005265c8 * (float10)pfVar6[1] + (float10)_DAT_005265cc;
          if (bVar1 != (float10)0.0 <= fVar15) {
            if ((float10)0.0 < fVar14) {
              fVar14 = fVar15 / (fVar15 - fVar14);
              pfVar11 = pfVar6;
              pfVar6 = pfVar7;
            }
            else {
              fVar14 = fVar14 / (fVar14 - fVar15);
              pfVar11 = pfVar7;
            }
            thunk_FUN_00439e10(pfVar9,pfVar11,pfVar6,(float)fVar14,2);
            pfVar9 = pfVar9 + 8;
            local_84 = local_84 + 1;
          }
          pfVar7 = pfVar7 + 8;
          fVar14 = (float10)(double)fVar15;
          local_74 = local_74 - 1;
          bVar1 = (float10)0.0 <= fVar15;
        } while (local_74 != 0);
        if ((int)local_84 < 3) {
          local_78 = 0;
        }
        else {
          local_78 = local_84;
        }
      }
      local_88 = (float *)&DAT_005275f0;
    }
    if ((bVar2 & 4) != 0) {
      pfVar9 = (float *)&DAT_00527df0;
      local_84 = 0;
      fVar14 = (float10)_DAT_005265d0 * (float10)*local_88 +
               (float10)_DAT_005265d4 * (float10)local_88[1] + (float10)_DAT_005265d8;
      uVar3 = 0;
      pfVar7 = local_88;
      local_74 = local_78;
      bVar1 = (float10)0.0 <= fVar14;
      if ((int)local_78 < 1) {
        local_78 = 0;
      }
      else {
        do {
          uVar3 = uVar3 + 1;
          pfVar6 = local_88;
          if (uVar3 != local_78) {
            pfVar6 = pfVar7 + 8;
          }
          if (bVar1 != false) {
            pfVar8 = pfVar9 + 8;
            local_84 = local_84 + 1;
            pfVar11 = pfVar7;
            pfVar13 = pfVar9;
            for (iVar4 = 8; pfVar9 = pfVar8, iVar4 != 0; iVar4 = iVar4 + -1) {
              *pfVar13 = *pfVar11;
              pfVar11 = pfVar11 + 1;
              pfVar13 = pfVar13 + 1;
            }
          }
          fVar15 = (float10)_DAT_005265d0 * (float10)*pfVar6 +
                   (float10)_DAT_005265d4 * (float10)pfVar6[1] + (float10)_DAT_005265d8;
          if (bVar1 != (float10)0.0 <= fVar15) {
            if ((float10)0.0 < fVar14) {
              fVar14 = fVar15 / (fVar15 - fVar14);
              pfVar11 = pfVar6;
              pfVar6 = pfVar7;
            }
            else {
              fVar14 = fVar14 / (fVar14 - fVar15);
              pfVar11 = pfVar7;
            }
            thunk_FUN_00439e10(pfVar9,pfVar11,pfVar6,(float)fVar14,4);
            pfVar9 = pfVar9 + 8;
            local_84 = local_84 + 1;
          }
          pfVar7 = pfVar7 + 8;
          fVar14 = (float10)(double)fVar15;
          local_74 = local_74 - 1;
          bVar1 = (float10)0.0 <= fVar15;
        } while (local_74 != 0);
        if ((int)local_84 < 3) {
          local_78 = 0;
        }
        else {
          local_78 = local_84;
        }
      }
      local_88 = (float *)&DAT_00527df0;
    }
    if ((bVar2 & 8) != 0) {
      local_78 = thunk_FUN_0043a030(&DAT_005265f0,local_88,local_78,&DAT_005265dc,8);
      local_88 = (float *)&DAT_005265f0;
    }
    if (0 < (int)local_78) {
      (*DAT_005ccda0)(local_88,local_78);
    }
  }
  return;
}

