/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e1f thunk_FUN_004464a0
 * Signature and identifiers may be inferred. Body: 00401e1f-00401e23
 * Decompiler message: 
 */

void thunk_FUN_004464a0(uint *param_1,int param_2,int param_3,uint param_4,int param_5,int param_6)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  byte bVar8;
  byte bVar9;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  uint *puVar21;
  uint uStack_68;
  uint uStack_5c;
  int *piStack_58;
  int *piStack_50;
  undefined1 auStack_48 [4];
  int iStack_44;
  undefined1 auStack_40 [4];
  int iStack_3c;
  undefined1 auStack_38 [4];
  byte *pbStack_34;
  uint *puStack_30;
  byte *pbStack_2c;
  uint *puStack_28;
  undefined4 uStack_24;
  int iStack_20;
  char acStack_1c [4];
  uint auStack_18 [3];
  undefined4 uStack_c;
  int iStack_8;
  undefined4 uStack_4;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  
  uVar20 = DAT_00632c88;
  uVar17 = 0;
  if (DAT_00632c88 != 0) {
    puVar21 = &DAT_0054dd84;
    auStack_18[0] = DAT_00632c88;
    auStack_18[1] = 0;
    do {
      auStack_18[0] = __ftol();
      puVar21[-1] = auStack_18[0];
      uVar4 = auStack_18[0] + 1;
      auStack_18[1] = 0;
      if (param_4 <= uVar4) {
        uVar4 = param_4 - 1;
      }
      *puVar21 = uVar4;
      uVar4 = __ftol();
      puVar21[1] = uVar4;
      uVar4 = __ftol();
      puVar21[2] = uVar4;
      uVar17 = uVar17 + 1;
      puVar21 = puVar21 + 4;
    } while (uVar17 < uVar20);
  }
  (*DAT_005ccd6c)(&iStack_20,auStack_40,acStack_1c,auStack_48,auStack_18,auStack_38);
  iStack_44 = 0x1c - iStack_20;
  bVar8 = 0x1c - acStack_1c[0];
  uStack_5c = 0;
  iStack_3c = 0x1c - auStack_18[0];
  if (DAT_00628c74 != 0) {
    uStack_24 = 0;
    puStack_28 = (uint *)(param_5 + -1);
    uVar20 = DAT_00632c88;
    do {
      auStack_18[2] = DAT_00628c74;
      uStack_c = 0;
      iVar5 = __ftol();
      uStack_4 = 0;
      iVar14 = iVar5 + 1;
      iStack_8 = iVar5;
      iVar6 = __ftol();
      pbVar7 = (byte *)__ftol();
      if (iVar14 == param_5) {
        iVar14 = param_5 + -1;
      }
      bVar9 = (byte)iStack_44;
      bVar10 = auStack_40[0];
      bVar11 = auStack_48[0];
      bVar12 = (byte)iStack_3c;
      bVar13 = auStack_38[0];
      pbStack_2c = pbVar7;
      if (param_3 == 0) {
        iVar5 = param_2 + iVar5 * param_4 * 4;
        iVar14 = param_2 + iVar14 * param_4 * 4;
        if (DAT_00632c98 == 0x20) {
          uStack_68 = 0;
          puStack_28 = param_1;
          if (uVar20 != 0) {
            piStack_50 = &DAT_0054dd8c;
            do {
              pbStack_34 = (byte *)*piStack_50;
              iVar3 = piStack_50[-1];
              iVar18 = piStack_50[-3] * 4;
              iVar15 = piStack_50[-2] * 4;
              puStack_30 = (uint *)((((uint)*(byte *)(iVar14 + 2 + iVar18) * iVar3 +
                                     (uint)*(byte *)(iVar15 + 2 + iVar14) * (int)pbStack_34) *
                                     (int)pbVar7 +
                                     ((uint)*(byte *)(iVar5 + 2 + iVar18) * iVar3 +
                                     (uint)*(byte *)(iVar15 + 2 + iVar5) * (int)pbStack_34) * iVar6
                                    >> (bVar9 & 0x1f)) << (bVar10 & 0x1f) |
                                   (((uint)*(byte *)(iVar18 + 1 + iVar14) * iVar3 +
                                    (uint)*(byte *)(iVar15 + 1 + iVar14) * (int)pbStack_34) *
                                    (int)pbVar7 +
                                    ((uint)*(byte *)(iVar18 + 1 + iVar5) * iVar3 +
                                    (uint)*(byte *)(iVar15 + 1 + iVar5) * *piStack_50) * iVar6 >>
                                   (bVar8 & 0x1f)) << (bVar11 & 0x1f));
              puVar21 = puStack_28 + 1;
              *puStack_28 = (uint)puStack_30 |
                            (((uint)*(byte *)(iVar18 + iVar5) * piStack_50[-1] +
                             (uint)*(byte *)(iVar15 + iVar5) * *piStack_50) * iVar6 +
                             ((uint)*(byte *)(iVar18 + iVar14) * piStack_50[-1] +
                             (uint)*(byte *)(iVar15 + iVar14) * *piStack_50) * (int)pbVar7 >>
                            (bVar12 & 0x1f)) << (bVar13 & 0x1f);
              uStack_68 = uStack_68 + 1;
              uVar20 = DAT_00632c88;
              piStack_50 = piStack_50 + 4;
              puStack_28 = puVar21;
            } while (uStack_68 < DAT_00632c88);
          }
        }
        else {
          uStack_68 = 0;
          puStack_28 = param_1;
          if (uVar20 != 0) {
            piStack_50 = &DAT_0054dd8c;
            do {
              pbStack_34 = (byte *)*piStack_50;
              iVar3 = piStack_50[-1];
              iVar19 = piStack_50[-2] * 4;
              iVar16 = piStack_50[-3] * 4;
              iVar15 = piStack_50[-1];
              puStack_30 = (uint *)((((uint)*(byte *)(iVar14 + 1 + iVar19) * (int)pbStack_34 +
                                     (uint)*(byte *)(iVar16 + 1 + iVar14) * iVar3) * (int)pbVar7 +
                                     ((uint)*(byte *)(iVar5 + 1 + iVar19) * (int)pbStack_34 +
                                     (uint)*(byte *)(iVar16 + 1 + iVar5) * iVar3) * iVar6 >>
                                    (bVar8 & 0x1f)) << (bVar11 & 0x1f) |
                                   (((uint)*(byte *)(iVar14 + 2 + iVar19) * (int)pbStack_34 +
                                    (uint)*(byte *)(iVar16 + 2 + iVar14) * iVar3) * (int)pbVar7 +
                                    ((uint)*(byte *)(iVar19 + 2 + iVar5) * (int)pbStack_34 +
                                    (uint)*(byte *)(iVar16 + 2 + iVar5) * iVar15) * iVar6 >>
                                   (bVar9 & 0x1f)) << (bVar10 & 0x1f));
              iVar3 = *piStack_50;
              iVar18 = *piStack_50;
              piStack_50 = piStack_50 + 4;
              puVar21 = (uint *)((int)puStack_28 + 2);
              *(ushort *)puStack_28 =
                   (ushort)puStack_30 |
                   (ushort)((((uint)*(byte *)(iVar16 + iVar5) * iVar15 +
                             (uint)*(byte *)(iVar19 + iVar5) * iVar3) * iVar6 +
                             ((uint)*(byte *)(iVar16 + iVar14) * iVar15 +
                             (uint)*(byte *)(iVar19 + iVar14) * iVar18) * (int)pbVar7 >>
                            (bVar12 & 0x1f)) << (bVar13 & 0x1f));
              uStack_68 = uStack_68 + 1;
              uVar20 = DAT_00632c88;
              puStack_28 = puVar21;
            } while (uStack_68 < DAT_00632c88);
          }
        }
      }
      else {
        iVar5 = iVar5 * param_4 + param_2;
        iVar14 = iVar14 * param_4 + param_2;
        if (DAT_00632c98 == 0x20) {
          puStack_28 = param_1;
          uStack_68 = 0;
          if (uVar20 != 0) {
            piStack_58 = &DAT_0054dd8c;
            do {
              pbVar1 = (byte *)(param_3 + (uint)*(byte *)(iVar5 + piStack_58[-3]) * 4);
              pbVar2 = (byte *)(param_3 + (uint)*(byte *)(iVar5 + piStack_58[-2]) * 4);
              pbStack_34 = (byte *)(param_3 + (uint)*(byte *)(iVar14 + piStack_58[-3]) * 4);
              iVar3 = *piStack_58;
              pbStack_2c = (byte *)(param_3 + (uint)*(byte *)(iVar14 + piStack_58[-2]) * 4);
              iVar15 = piStack_58[-1];
              puStack_30 = (uint *)piStack_58[-1];
              puVar21 = puStack_28 + 1;
              *puStack_28 = (((uint)pbStack_34[2] * iVar15 + (uint)pbStack_2c[2] * iVar3) *
                             (int)pbVar7 +
                             ((uint)pbVar1[2] * iVar15 + (uint)pbVar2[2] * iVar3) * iVar6 >>
                            (bVar9 & 0x1f)) << (bVar10 & 0x1f) |
                            (((uint)pbStack_34[1] * iVar15 + (uint)pbStack_2c[1] * iVar3) *
                             (int)pbVar7 +
                             ((uint)pbVar1[1] * iVar15 + (uint)pbVar2[1] * *piStack_58) * iVar6 >>
                            (bVar8 & 0x1f)) << (bVar11 & 0x1f) |
                            (((uint)*pbVar1 * (int)puStack_30 + (uint)*pbVar2 * *piStack_58) * iVar6
                             + ((uint)*pbStack_34 * (int)puStack_30 +
                               (uint)*pbStack_2c * *piStack_58) * (int)pbVar7 >> (bVar12 & 0x1f)) <<
                            (bVar13 & 0x1f);
              piStack_58 = piStack_58 + 4;
              uStack_68 = uStack_68 + 1;
              uVar20 = DAT_00632c88;
              puStack_28 = puVar21;
            } while (uStack_68 < DAT_00632c88);
          }
        }
        else {
          puStack_30 = param_1;
          uStack_68 = 0;
          if (uVar20 != 0) {
            piStack_58 = &DAT_0054dd8c;
            do {
              pbStack_34 = (byte *)(param_3 + (uint)*(byte *)(iVar5 + piStack_58[-3]) * 4);
              pbVar1 = (byte *)(param_3 + (uint)*(byte *)(iVar5 + piStack_58[-2]) * 4);
              pbVar2 = (byte *)(param_3 + (uint)*(byte *)(iVar14 + piStack_58[-3]) * 4);
              iVar3 = *piStack_58;
              pbStack_2c = (byte *)(param_3 + (uint)*(byte *)(iVar14 + piStack_58[-2]) * 4);
              iVar15 = piStack_58[-1];
              puStack_28 = (uint *)piStack_58[-1];
              puVar21 = (uint *)((int)puStack_30 + 2);
              *(ushort *)puStack_30 =
                   (ushort)((((uint)pbVar2[2] * iVar15 + (uint)pbStack_2c[2] * iVar3) * (int)pbVar7
                             + ((uint)pbStack_34[2] * iVar15 + (uint)pbVar1[2] * iVar3) * iVar6 >>
                            (bVar9 & 0x1f)) << (bVar10 & 0x1f)) |
                   (ushort)((((uint)pbVar2[1] * iVar15 + (uint)pbStack_2c[1] * iVar3) * (int)pbVar7
                             + ((uint)pbStack_34[1] * iVar15 + (uint)pbVar1[1] * *piStack_58) *
                               iVar6 >> (bVar8 & 0x1f)) << (bVar11 & 0x1f)) |
                   (ushort)((((uint)*pbStack_34 * (int)puStack_28 + (uint)*pbVar1 * *piStack_58) *
                             iVar6 + ((uint)*pbVar2 * (int)puStack_28 +
                                     (uint)*pbStack_2c * *piStack_58) * (int)pbVar7 >>
                            (bVar12 & 0x1f)) << (bVar13 & 0x1f));
              piStack_58 = piStack_58 + 4;
              uStack_68 = uStack_68 + 1;
              uVar20 = DAT_00632c88;
              puStack_30 = puVar21;
            } while (uStack_68 < DAT_00632c88);
          }
        }
      }
      param_1 = (uint *)((int)param_1 + param_6);
      uStack_5c = uStack_5c + 1;
    } while (uStack_5c < DAT_00628c74);
  }
  return;
}

