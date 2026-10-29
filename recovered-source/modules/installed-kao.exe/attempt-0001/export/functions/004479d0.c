/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004479d0 FUN_004479d0
 * Signature and identifiers may be inferred. Body: 004479d0-00447e29
 * Decompiler message: 
 */

void FUN_004479d0(uint *param_1,uint param_2,uint param_3,int param_4,int param_5,uint param_6,
                 int param_7)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  uint *puVar16;
  uint local_3c;
  uint *local_28;
  int *local_24;
  int *local_1c;
  uint local_18;
  
  uVar14 = 0;
  if (param_2 != 0) {
    puVar16 = &DAT_0054dd84;
    do {
      uVar8 = __ftol();
      puVar16[-1] = uVar8;
      uVar8 = uVar8 + 1;
      if (param_6 <= uVar8) {
        uVar8 = param_6 - 1;
      }
      *puVar16 = uVar8;
      uVar8 = __ftol();
      puVar16[1] = uVar8;
      uVar8 = __ftol();
      puVar16[2] = uVar8;
      uVar14 = uVar14 + 1;
      puVar16 = puVar16 + 4;
    } while (uVar14 < param_2);
  }
  local_3c = 0;
  local_28 = param_1;
  if (param_3 != 0) {
    do {
      iVar9 = __ftol();
      iVar15 = iVar9 + 1;
      iVar10 = __ftol();
      iVar11 = __ftol();
      if (iVar15 == param_7) {
        iVar15 = param_7 + -1;
      }
      if (param_5 == 0) {
        iVar9 = param_4 + iVar9 * param_6 * 4;
        iVar15 = param_4 + iVar15 * param_6 * 4;
        if (param_2 != 0) {
          local_24 = &DAT_0054dd8c;
          local_18 = param_2;
          do {
            iVar5 = *local_24;
            iVar6 = local_24[-1];
            iVar12 = local_24[-3] * 4;
            iVar13 = local_24[-2] * 4;
            iVar7 = local_24[-1];
            puVar16 = local_28 + 1;
            *local_28 = ((((uint)*(byte *)(iVar12 + 1 + iVar15) * iVar6 +
                          (uint)*(byte *)(iVar13 + 1 + iVar15) * iVar5) * iVar11 +
                          ((uint)*(byte *)(iVar12 + 1 + iVar9) * iVar6 +
                          (uint)*(byte *)(iVar13 + 1 + iVar9) * iVar5) * iVar10 & 0xfff00fff |
                         ((uint)*(byte *)(iVar12 + iVar15) * iVar6 +
                         (uint)*(byte *)(iVar13 + iVar15) * iVar5) * iVar11 +
                         ((uint)*(byte *)(iVar13 + iVar9) * iVar5 +
                         (uint)*(byte *)(iVar12 + iVar9) * iVar7) * iVar10 >> 8) >> 8 |
                        ((uint)*(byte *)(iVar12 + 2 + iVar15) * iVar7 +
                        (uint)*(byte *)(iVar13 + 2 + iVar15) * *local_24) * iVar11 +
                        ((uint)*(byte *)(iVar12 + 2 + iVar9) * iVar7 +
                        (uint)*(byte *)(iVar13 + 2 + iVar9) * *local_24) * iVar10 & 0xfff0000f) >> 4
            ;
            local_24 = local_24 + 4;
            local_18 = local_18 - 1;
            local_28 = puVar16;
          } while (local_18 != 0);
        }
      }
      else {
        iVar9 = iVar9 * param_6 + param_4;
        iVar15 = iVar15 * param_6 + param_4;
        if (param_2 != 0) {
          local_18 = param_2;
          local_1c = &DAT_0054dd8c;
          do {
            pbVar1 = (byte *)(param_5 + (uint)*(byte *)(local_1c[-3] + iVar9) * 4);
            pbVar2 = (byte *)(param_5 + (uint)*(byte *)(iVar9 + local_1c[-2]) * 4);
            pbVar3 = (byte *)(param_5 + (uint)*(byte *)(local_1c[-3] + iVar15) * 4);
            pbVar4 = (byte *)(param_5 + (uint)*(byte *)(iVar15 + local_1c[-2]) * 4);
            iVar5 = *local_1c;
            iVar6 = local_1c[-1];
            puVar16 = local_28 + 1;
            *local_28 = ((((uint)pbVar3[1] * iVar6 + (uint)pbVar4[1] * iVar5) * iVar11 +
                          ((uint)pbVar1[1] * iVar6 + (uint)pbVar2[1] * iVar5) * iVar10 & 0xfff00fff
                         | ((uint)*pbVar3 * iVar6 + (uint)*pbVar4 * iVar5) * iVar11 +
                           ((uint)*pbVar1 * iVar6 + (uint)*pbVar2 * iVar5) * iVar10 >> 8) >> 8 |
                        ((uint)pbVar3[2] * iVar6 + (uint)pbVar4[2] * iVar5) * iVar11 +
                        ((uint)pbVar1[2] * iVar6 + (uint)pbVar2[2] * iVar5) * iVar10 & 0xfff0000f)
                        >> 4;
            local_1c = local_1c + 4;
            local_18 = local_18 - 1;
            local_28 = puVar16;
          } while (local_18 != 0);
        }
      }
      local_3c = local_3c + 1;
    } while (local_3c < param_3);
  }
  return;
}

