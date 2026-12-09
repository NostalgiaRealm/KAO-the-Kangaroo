/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401271 thunk_FUN_00443710
 * Signature and identifiers may be inferred. Body: 00401271-00401275
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00443710(int param_1,int param_2)

{
  ushort uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  ushort uVar11;
  int iVar12;
  uint uVar13;
  float *pfVar14;
  uint uVar15;
  float *pfVar16;
  uint uVar17;
  uint uVar18;
  float *pfVar19;
  float *pfVar20;
  uint uVar21;
  float afStack_30 [4];
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uVar1 = *(ushort *)(param_1 + 0x18);
  if ((uVar1 & 0xf00) != 0) {
    if ((uVar1 & 0x40) == 0) {
      pfVar14 = (float *)((uint)*(ushort *)(param_1 + 0x10) * 0x10 + param_2);
      pfVar16 = (float *)((uint)*(ushort *)(param_1 + 0x12) * 0x10 + param_2);
      pfVar19 = (float *)((uint)*(ushort *)(param_1 + 0x14) * 0x10 + param_2);
      if (((*pfVar14 < _DAT_0054dd2c) && (*pfVar16 < _DAT_0054dd2c)) && (*pfVar19 < _DAT_0054dd2c))
      {
        return 0;
      }
      if (((_DAT_0054dd20 < *pfVar14) && (_DAT_0054dd20 < *pfVar16)) && (_DAT_0054dd20 < *pfVar19))
      {
        return 0;
      }
      if (((pfVar14[1] < _DAT_0054dd30) && (pfVar16[1] < _DAT_0054dd30)) &&
         (pfVar19[1] < _DAT_0054dd30)) {
        return 0;
      }
      if (((_DAT_0054dd24 < pfVar14[1]) && (_DAT_0054dd24 < pfVar16[1])) &&
         (_DAT_0054dd24 < pfVar19[1])) {
        return 0;
      }
      if (((pfVar14[2] < _DAT_0054dd34) && (pfVar16[2] < _DAT_0054dd34)) &&
         (pfVar19[2] < _DAT_0054dd34)) {
        return 0;
      }
      if (((_DAT_0054dd28 < pfVar14[2]) && (_DAT_0054dd28 < pfVar16[2])) &&
         (_DAT_0054dd28 < pfVar19[2])) {
        return 0;
      }
      uVar17 = 3;
      afStack_30[0] = *pfVar14;
      afStack_30[1] = pfVar14[1];
      afStack_30[2] = pfVar14[2];
      afStack_30[3] = *pfVar16;
      fStack_20 = pfVar16[1];
      fStack_1c = pfVar16[2];
      fStack_18 = *pfVar19;
      fStack_14 = pfVar19[1];
      fStack_10 = pfVar19[2];
    }
    else {
      pfVar14 = (float *)((uint)*(ushort *)(param_1 + 0x10) * 0x10 + param_2);
      pfVar16 = (float *)((uint)*(ushort *)(param_1 + 0x12) * 0x10 + param_2);
      pfVar19 = (float *)((uint)*(ushort *)(param_1 + 0x14) * 0x10 + param_2);
      pfVar20 = (float *)((uint)*(ushort *)(param_1 + 0x16) * 0x10 + param_2);
      if ((((*pfVar14 < _DAT_0054dd2c) && (*pfVar16 < _DAT_0054dd2c)) && (*pfVar19 < _DAT_0054dd2c))
         && (*pfVar20 < _DAT_0054dd2c)) {
        return 0;
      }
      if (((_DAT_0054dd20 < *pfVar14) && (_DAT_0054dd20 < *pfVar16)) &&
         ((_DAT_0054dd20 < *pfVar19 && (_DAT_0054dd20 < *pfVar20)))) {
        return 0;
      }
      if (((pfVar14[1] < _DAT_0054dd30) && (pfVar16[1] < _DAT_0054dd30)) &&
         ((pfVar19[1] < _DAT_0054dd30 && (pfVar20[1] < _DAT_0054dd30)))) {
        return 0;
      }
      if ((((_DAT_0054dd24 < pfVar14[1]) && (_DAT_0054dd24 < pfVar16[1])) &&
          (_DAT_0054dd24 < pfVar19[1])) && (_DAT_0054dd24 < pfVar20[1])) {
        return 0;
      }
      if (((pfVar14[2] < _DAT_0054dd34) && (pfVar16[2] < _DAT_0054dd34)) &&
         ((pfVar19[2] < _DAT_0054dd34 && (pfVar20[2] < _DAT_0054dd34)))) {
        return 0;
      }
      if (((_DAT_0054dd28 < pfVar14[2]) && (_DAT_0054dd28 < pfVar16[2])) &&
         ((_DAT_0054dd28 < pfVar19[2] && (_DAT_0054dd28 < pfVar20[2])))) {
        return 0;
      }
      uVar17 = 4;
      afStack_30[0] = *pfVar14;
      afStack_30[1] = pfVar14[1];
      afStack_30[2] = pfVar14[2];
      afStack_30[3] = *pfVar16;
      fStack_20 = pfVar16[1];
      fStack_1c = pfVar16[2];
      fStack_18 = *pfVar19;
      fStack_14 = pfVar19[1];
      fStack_10 = pfVar19[2];
      fStack_c = *pfVar20;
      fStack_8 = pfVar20[1];
      fStack_4 = pfVar20[2];
    }
    uVar18 = 0;
    uVar11 = 0x100;
    if (uVar17 != 0) {
      pfVar14 = afStack_30 + 2;
      do {
        if ((uVar11 & uVar1) != 0) {
          if (uVar18 == uVar17 - 1) {
            iVar12 = 0;
          }
          else {
            iVar12 = uVar18 + 1;
          }
          fVar2 = afStack_30[iVar12 * 3] - pfVar14[-2];
          fVar3 = afStack_30[iVar12 * 3 + 1] - pfVar14[-1];
          fVar5 = afStack_30[iVar12 * 3 + 2] - *pfVar14;
          fVar4 = SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar5 * fVar5);
          fVar6 = 1.0 / fVar4;
          fVar7 = fVar2 * fVar6;
          fVar3 = fVar3 * fVar6;
          fVar6 = fVar5 * fVar6;
          fVar9 = _DAT_0054dd3c * fVar7 + _DAT_0054dd40 * fVar3 + _DAT_0054dd44 * fVar6 +
                  -(fVar7 * pfVar14[-2] + fVar3 * pfVar14[-1] + fVar6 * *pfVar14);
          if (((0.0 <= fVar9) && (fVar9 <= fVar4)) &&
             (fVar4 = (_DAT_0054dd3c - fVar7 * fVar9) - pfVar14[-2],
             fVar8 = (_DAT_0054dd40 - fVar3 * fVar9) - pfVar14[-1],
             fVar10 = (_DAT_0054dd44 - fVar6 * fVar9) - *pfVar14,
             fVar10 * fVar10 + fVar8 * fVar8 + fVar4 * fVar4 <= _DAT_0054dd4c)) {
            fpatan((float10)fVar2,(float10)fVar5);
            iVar12 = __ftol();
            uVar13 = iVar12 - 0x4000U & 0xffff;
            uVar15 = DAT_0054dd18 & 0xffff;
            if (uVar15 < uVar13) {
              uVar21 = uVar13 - uVar15;
              if (0x8000 < uVar21) {
                uVar21 = (uVar15 - uVar13) + 0x10000;
              }
            }
            else {
              uVar21 = uVar15 - uVar13;
              if (0x8000 < uVar21) {
                uVar21 = (uVar13 - uVar15) + 0x10000;
              }
            }
            if (uVar21 <= DAT_0054dd50) {
              *DAT_0054dd1c = uVar13;
              pfVar16 = DAT_0054dd48;
              *DAT_0054dd48 = fVar7 * fVar9 + pfVar14[-2];
              pfVar16[1] = fVar3 * fVar9 + pfVar14[-1];
              pfVar16[2] = fVar6 * fVar9 + *pfVar14;
              return 1;
            }
          }
        }
        pfVar14 = pfVar14 + 3;
        uVar11 = uVar11 << 1;
        uVar18 = uVar18 + 1;
      } while (uVar18 < uVar17);
    }
  }
  return 0;
}

