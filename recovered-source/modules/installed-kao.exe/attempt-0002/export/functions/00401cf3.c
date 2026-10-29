/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cf3 reviewed_ilt_target_004ac6e0
 * Signature and identifiers may be inferred. Body: 00401cf3-00401cf7
 * Decompiler message: 
 */

void reviewed_ilt_target_004ac6e0(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  uint uVar9;
  float fVar10;
  float fVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  float *pfVar15;
  float *pfVar16;
  uint uVar17;
  int *piVar18;
  float *pfVar19;
  int *piVar20;
  bool bVar21;
  float10 fVar22;
  
  if ((param_2 != 0) && ((*(uint *)(param_1 + 0x34) & 0x2000) != 0)) {
    iVar12 = *(int *)(param_1 + 0x19c);
    if (*(int *)(iVar12 + 0x2fc) == 0) {
      fVar22 = (float10)(DAT_00557d3c & 3) * (float10)0.25;
    }
    else {
      fVar22 = (float10)((DAT_00557d3c & 3) + *(int *)(iVar12 + 0x300) * 4) /
               (float10)(*(int *)(iVar12 + 0x2fc) * 4);
    }
    fVar1 = (float)fVar22;
    iVar14 = 0x12;
    bVar21 = true;
    piVar18 = (int *)(iVar12 + 0x420);
    piVar20 = (int *)(param_1 + 0x144);
    do {
      if (iVar14 == 0) break;
      iVar14 = iVar14 + -1;
      bVar21 = *piVar18 == *piVar20;
      piVar18 = piVar18 + 1;
      piVar20 = piVar20 + 1;
    } while (bVar21);
    if ((((bVar21) && (*(int *)(iVar12 + 0x414) == *(int *)(iVar12 + 0x2f0))) &&
        (*(int *)(iVar12 + 0x410) == *(int *)(iVar12 + 0x2ec))) &&
       (((*(int *)(iVar12 + 0x41c) == *(int *)(iVar12 + 0x2f8) &&
         (*(int *)(iVar12 + 0x418) == *(int *)(iVar12 + 0x2f4))) &&
        (*(float *)(iVar12 + 0x468) == fVar1)))) {
      return;
    }
    *(undefined4 *)(iVar12 + 0x414) = *(undefined4 *)(iVar12 + 0x2f0);
    *(undefined4 *)(iVar12 + 0x410) = *(undefined4 *)(iVar12 + 0x2ec);
    *(undefined4 *)(iVar12 + 0x41c) = *(undefined4 *)(iVar12 + 0x2f8);
    *(undefined4 *)(iVar12 + 0x418) = *(undefined4 *)(iVar12 + 0x2f4);
    *(float *)(iVar12 + 0x468) = fVar1;
    thunk_FUN_00415ad0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x38));
    thunk_FUN_00413a60(*(undefined4 *)(iVar12 + 0x2e8),
                       *(undefined4 *)(iVar12 + (*(int *)(iVar12 + 0x2ec) + 1) * 0x18),
                       (float)*(uint *)(iVar12 + 0x2f0),
                       *(undefined4 *)(iVar12 + (*(int *)(iVar12 + 0x2f4) + 1) * 0x18),
                       (float)*(uint *)(iVar12 + 0x2f8),fVar1,param_1 + 0x144,0,3);
    thunk_FUN_00415ad0(*(undefined4 *)(param_1 + 0x18c),0);
    uVar17 = 0;
    pfVar16 = *(float **)(param_1 + 0x4c);
    if (*(int *)(param_1 + 0x58) != 0) {
      do {
        iVar12 = *(int *)(param_1 + 0x38);
        pfVar15 = (float *)((uint)*(ushort *)((int)pfVar16 + 0x12) * 0x10 + iVar12);
        iVar14 = (uint)*(ushort *)(pfVar16 + 4) * 0x10;
        fVar10 = *pfVar15 - *(float *)(iVar14 + iVar12);
        fVar11 = pfVar15[1] - *(float *)(iVar14 + 4 + iVar12);
        pfVar19 = (float *)(iVar14 + iVar12);
        fVar1 = pfVar15[2];
        fVar2 = pfVar19[2];
        pfVar15 = (float *)((uint)*(ushort *)(pfVar16 + 5) * 0x10 + iVar12);
        fVar3 = *pfVar15;
        fVar4 = *pfVar19;
        fVar5 = pfVar15[1];
        fVar6 = pfVar19[1];
        fVar7 = pfVar15[2];
        fVar8 = pfVar19[2];
        *pfVar16 = (fVar7 - fVar8) * fVar11 - (fVar5 - fVar6) * (fVar1 - fVar2);
        pfVar16[1] = (fVar1 - fVar2) * (fVar3 - fVar4) - (fVar7 - fVar8) * fVar10;
        pfVar16[2] = (fVar5 - fVar6) * fVar10 - fVar11 * (fVar3 - fVar4);
        thunk_FUN_00467480(pfVar16);
        uVar17 = uVar17 + 1;
        pfVar16[3] = -(pfVar19[1] * pfVar16[1] + pfVar16[2] * pfVar19[2] + *pfVar19 * *pfVar16);
        pfVar16 = pfVar16 + 8;
      } while (uVar17 < *(uint *)(param_1 + 0x58));
    }
    thunk_FUN_004a7cf0(param_1);
    *(undefined4 *)(param_1 + 0x1bc) = 1;
    return;
  }
  if (((*(uint *)(param_1 + 0x34) & 0x100000) == 0) || (*(int *)(param_1 + 0x10c) != 0)) {
    uVar17 = 0;
  }
  else {
    uVar17 = DAT_00557d3c & 3;
  }
  if (((*(int *)(param_1 + 0x28) == *(int *)(param_1 + 0x104)) &&
      (*(int *)(param_1 + 0x2c) == *(int *)(param_1 + 0x100))) &&
     (*(uint *)(param_1 + 0x30) == uVar17)) {
    return;
  }
  thunk_FUN_00415ad0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x38));
  if ((*(uint *)(param_1 + 0x34) & 0x100000) == 0) {
    if (*(int *)(param_1 + 0xf8) != 0) {
      thunk_FUN_00413360(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x104),
                         *(undefined4 *)(param_1 + 0x100),param_1 + 0x144,0,3);
      goto LAB_004acab4;
    }
  }
  else if (*(int *)(param_1 + 0xf8) != 0) {
    iVar12 = thunk_FUN_00413dd0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x104));
    uVar9 = *(uint *)(param_1 + 0x100);
    if (*(int *)(param_1 + 0x8c) == 0) {
      if (uVar9 == iVar12 - 1U) {
        uVar13 = ~-(uint)((*(uint *)(param_1 + 0x34) & 0x200000) != 0) & uVar9;
      }
      else {
        uVar13 = uVar9 + 1;
      }
    }
    else if (uVar9 == 0) {
      if ((*(uint *)(param_1 + 0x34) & 0x200000) == 0) {
        uVar13 = 0;
      }
      else {
        uVar13 = iVar12 - 1;
      }
    }
    else {
      uVar13 = uVar9 - 1;
    }
    thunk_FUN_004136d0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x104),uVar9,
                       *(undefined4 *)(param_1 + 0x104),uVar13,(float)uVar17 * 0.25,param_1 + 0x144,
                       0,3);
    goto LAB_004acab4;
  }
  thunk_FUN_00415d70(*(undefined4 *)(param_1 + 0x18c),param_1 + 0x144,0,0xffffffff);
LAB_004acab4:
  thunk_FUN_00415ad0(*(undefined4 *)(param_1 + 0x18c),0);
  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x104);
  *(uint *)(param_1 + 0x30) = uVar17;
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x100);
  if (param_2 != 0) {
    uVar17 = 0;
    pfVar16 = *(float **)(param_1 + 0x4c);
    if (*(int *)(param_1 + 0x58) != 0) {
      do {
        iVar12 = *(int *)(param_1 + 0x38);
        pfVar15 = (float *)((uint)*(ushort *)((int)pfVar16 + 0x12) * 0x10 + iVar12);
        iVar14 = (uint)*(ushort *)(pfVar16 + 4) * 0x10;
        fVar10 = *pfVar15 - *(float *)(iVar14 + iVar12);
        fVar11 = pfVar15[1] - *(float *)(iVar14 + 4 + iVar12);
        pfVar19 = (float *)(iVar14 + iVar12);
        fVar1 = pfVar15[2];
        fVar2 = pfVar19[2];
        pfVar15 = (float *)((uint)*(ushort *)(pfVar16 + 5) * 0x10 + iVar12);
        fVar3 = *pfVar15;
        fVar4 = *pfVar19;
        fVar5 = pfVar15[1];
        fVar6 = pfVar19[1];
        fVar7 = pfVar15[2];
        fVar8 = pfVar19[2];
        *pfVar16 = (fVar7 - fVar8) * fVar11 - (fVar5 - fVar6) * (fVar1 - fVar2);
        pfVar16[1] = (fVar1 - fVar2) * (fVar3 - fVar4) - (fVar7 - fVar8) * fVar10;
        pfVar16[2] = (fVar5 - fVar6) * fVar10 - fVar11 * (fVar3 - fVar4);
        fVar1 = SQRT(pfVar16[2] * pfVar16[2] + *pfVar16 * *pfVar16 + pfVar16[1] * pfVar16[1]);
        if (0.0 < fVar1) {
          fVar1 = 1.0 / fVar1;
          *pfVar16 = fVar1 * *pfVar16;
          pfVar16[1] = fVar1 * pfVar16[1];
          pfVar16[2] = fVar1 * pfVar16[2];
        }
        uVar17 = uVar17 + 1;
        pfVar16[3] = -(*pfVar19 * *pfVar16 + pfVar19[1] * pfVar16[1] + pfVar16[2] * pfVar19[2]);
        pfVar16 = pfVar16 + 8;
      } while (uVar17 < *(uint *)(param_1 + 0x58));
    }
  }
  *(undefined4 *)(param_1 + 0x1bc) = 1;
  return;
}

