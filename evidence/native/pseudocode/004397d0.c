// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004397d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004397d0(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  float10 fVar1;
  bool bVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  float *pfVar10;
  undefined4 *puVar11;
  float *pfVar12;
  undefined4 *puVar13;
  float *pfVar14;
  float10 fVar15;
  float10 fVar16;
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
    bVar3 = *(byte *)(param_2 + param_5) | *(byte *)(param_2 + param_4) |
            *(byte *)(param_2 + param_3);
    pfVar10 = (float *)(param_3 * 0x20 + param_1);
    pfVar8 = local_60;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *pfVar8 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      pfVar8 = pfVar8 + 1;
    }
    puVar11 = (undefined4 *)(param_4 * 0x20 + param_1);
    puVar13 = local_40;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    puVar11 = (undefined4 *)(param_5 * 0x20 + param_1);
    puVar13 = local_20;
    for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    local_88 = local_60;
    local_78 = 3;
    if ((bVar3 & 1) != 0) {
      pfVar8 = (float *)&DAT_00526df0;
      local_88 = (float *)0x0;
      pfVar10 = local_60;
      fVar15 = (float10)_DAT_005265bc * (float10)local_60[1] +
               (float10)local_60[0] * (float10)_DAT_005265b8 + (float10)_DAT_005265c0;
      iVar5 = 0;
      local_7c = 3;
      bVar2 = (float10)_DAT_004c7280 <= fVar15;
      do {
        iVar5 = iVar5 + 1;
        pfVar7 = local_60;
        if (iVar5 != 3) {
          pfVar7 = pfVar10 + 8;
        }
        if (bVar2 != false) {
          pfVar9 = pfVar8 + 8;
          local_88 = (float *)((int)local_88 + 1);
          pfVar12 = pfVar10;
          pfVar14 = pfVar8;
          for (iVar6 = 8; pfVar8 = pfVar9, iVar6 != 0; iVar6 = iVar6 + -1) {
            *pfVar14 = *pfVar12;
            pfVar12 = pfVar12 + 1;
            pfVar14 = pfVar14 + 1;
          }
        }
        fVar16 = (float10)_DAT_005265b8 * (float10)*pfVar7 +
                 (float10)_DAT_005265bc * (float10)pfVar7[1] + (float10)_DAT_005265c0;
        fVar1 = (float10)_DAT_004c7280;
        if (bVar2 != fVar1 <= fVar16) {
          if ((float10)_DAT_004c7280 < fVar15) {
            fVar15 = fVar16 / (fVar16 - fVar15);
            pfVar12 = pfVar7;
            pfVar7 = pfVar10;
          }
          else {
            fVar15 = fVar15 / (fVar15 - fVar16);
            pfVar12 = pfVar10;
          }
          thunk_FUN_00439e10(pfVar8,pfVar12,pfVar7,(float)fVar15,1);
          pfVar8 = pfVar8 + 8;
          local_88 = (float *)((int)local_88 + 1);
        }
        pfVar7 = local_88;
        pfVar10 = pfVar10 + 8;
        fVar15 = (float10)(double)fVar16;
        local_7c = local_7c + -1;
        bVar2 = fVar1 <= fVar16;
      } while (local_7c != 0);
      local_88 = (float *)&DAT_00526df0;
      local_78 = ((int)pfVar7 < 3) - 1 & (uint)pfVar7;
    }
    if ((bVar3 & 2) != 0) {
      pfVar10 = (float *)&DAT_005275f0;
      local_84 = 0;
      fVar15 = (float10)_DAT_005265c4 * (float10)*local_88 +
               (float10)_DAT_005265c8 * (float10)local_88[1] + (float10)_DAT_005265cc;
      uVar4 = 0;
      pfVar8 = local_88;
      local_74 = local_78;
      bVar2 = (float10)_DAT_004c7280 <= fVar15;
      if ((int)local_78 < 1) {
        local_78 = 0;
      }
      else {
        do {
          uVar4 = uVar4 + 1;
          pfVar7 = local_88;
          if (uVar4 != local_78) {
            pfVar7 = pfVar8 + 8;
          }
          if (bVar2 != false) {
            pfVar9 = pfVar10 + 8;
            local_84 = local_84 + 1;
            pfVar12 = pfVar8;
            pfVar14 = pfVar10;
            for (iVar5 = 8; pfVar10 = pfVar9, iVar5 != 0; iVar5 = iVar5 + -1) {
              *pfVar14 = *pfVar12;
              pfVar12 = pfVar12 + 1;
              pfVar14 = pfVar14 + 1;
            }
          }
          fVar16 = (float10)_DAT_005265c4 * (float10)*pfVar7 +
                   (float10)_DAT_005265c8 * (float10)pfVar7[1] + (float10)_DAT_005265cc;
          fVar1 = (float10)_DAT_004c7280;
          if (bVar2 != fVar1 <= fVar16) {
            if ((float10)_DAT_004c7280 < fVar15) {
              fVar15 = fVar16 / (fVar16 - fVar15);
              pfVar12 = pfVar7;
              pfVar7 = pfVar8;
            }
            else {
              fVar15 = fVar15 / (fVar15 - fVar16);
              pfVar12 = pfVar8;
            }
            thunk_FUN_00439e10(pfVar10,pfVar12,pfVar7,(float)fVar15,2);
            pfVar10 = pfVar10 + 8;
            local_84 = local_84 + 1;
          }
          pfVar8 = pfVar8 + 8;
          fVar15 = (float10)(double)fVar16;
          local_74 = local_74 - 1;
          bVar2 = fVar1 <= fVar16;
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
    if ((bVar3 & 4) != 0) {
      pfVar10 = (float *)&DAT_00527df0;
      local_84 = 0;
      fVar15 = (float10)_DAT_005265d0 * (float10)*local_88 +
               (float10)_DAT_005265d4 * (float10)local_88[1] + (float10)_DAT_005265d8;
      uVar4 = 0;
      pfVar8 = local_88;
      local_74 = local_78;
      bVar2 = (float10)_DAT_004c7280 <= fVar15;
      if ((int)local_78 < 1) {
        local_78 = 0;
      }
      else {
        do {
          uVar4 = uVar4 + 1;
          pfVar7 = local_88;
          if (uVar4 != local_78) {
            pfVar7 = pfVar8 + 8;
          }
          if (bVar2 != false) {
            pfVar9 = pfVar10 + 8;
            local_84 = local_84 + 1;
            pfVar12 = pfVar8;
            pfVar14 = pfVar10;
            for (iVar5 = 8; pfVar10 = pfVar9, iVar5 != 0; iVar5 = iVar5 + -1) {
              *pfVar14 = *pfVar12;
              pfVar12 = pfVar12 + 1;
              pfVar14 = pfVar14 + 1;
            }
          }
          fVar16 = (float10)_DAT_005265d0 * (float10)*pfVar7 +
                   (float10)_DAT_005265d4 * (float10)pfVar7[1] + (float10)_DAT_005265d8;
          fVar1 = (float10)_DAT_004c7280;
          if (bVar2 != fVar1 <= fVar16) {
            if ((float10)_DAT_004c7280 < fVar15) {
              fVar15 = fVar16 / (fVar16 - fVar15);
              pfVar12 = pfVar7;
              pfVar7 = pfVar8;
            }
            else {
              fVar15 = fVar15 / (fVar15 - fVar16);
              pfVar12 = pfVar8;
            }
            thunk_FUN_00439e10(pfVar10,pfVar12,pfVar7,(float)fVar15,4);
            pfVar10 = pfVar10 + 8;
            local_84 = local_84 + 1;
          }
          pfVar8 = pfVar8 + 8;
          fVar15 = (float10)(double)fVar16;
          local_74 = local_74 - 1;
          bVar2 = fVar1 <= fVar16;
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
    if ((bVar3 & 8) != 0) {
      local_78 = thunk_FUN_0043a030(&DAT_005265f0,local_88,local_78,&DAT_005265dc,8);
      local_88 = (float *)&DAT_005265f0;
    }
    if (0 < (int)local_78) {
      (*DAT_005ccda0)(local_88,local_78);
    }
  }
  return;
}


