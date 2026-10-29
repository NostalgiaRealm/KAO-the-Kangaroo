/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004253d0 FUN_004253d0
 * Signature and identifiers may be inferred. Body: 004253d0-00425731
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004253d0(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  float *pfVar8;
  undefined4 *puVar9;
  uint local_1c;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  local_1c = 0;
  if (param_2 != 0) {
    puVar9 = (undefined4 *)(param_1 + 0x4c);
    do {
      puVar1 = puVar9 + -0x13;
      if ((((((DAT_00523e78 & puVar9[-0x13]) == 0) && ((float)puVar9[-0x12] < DAT_00523e80)) &&
           (DAT_00523e8c < (float)puVar9[-0xf])) &&
          (((float)puVar9[-0x11] < DAT_00523e84 && (DAT_00523e90 < (float)puVar9[-0xe])))) &&
         (((float)puVar9[-0x10] < DAT_00523e88 && (DAT_00523e94 < (float)puVar9[-0xd])))) {
        (*(code *)puVar9[-0xb])(puVar1,1);
        pfVar8 = (float *)*puVar9;
        if (puVar9[0x5c] == 0) {
          uVar6 = thunk_FUN_004a7b20(DAT_00523e8c,DAT_00523e80,puVar9[-0x12],puVar9[-0xf],0x3f800000
                                    );
          iVar3 = thunk_FUN_004a7a50(DAT_00523e90,DAT_00523e84,puVar9[-0x11],puVar9[-0xe],0x3f800000
                                    );
          iVar4 = thunk_FUN_004a7b20(DAT_00523e94,DAT_00523e88,puVar9[-0x10],puVar9[-0xd],0x3f800000
                                    );
          uVar7 = 0;
          if (puVar9[3] != 0) {
            do {
              fVar2 = pfVar8[7];
              if ((((uVar6 & (uint)fVar2) != 0) && ((iVar3 << 0xb & (uint)fVar2) != 0)) &&
                 (((iVar4 << 0x15 & (uint)fVar2) != 0 &&
                  (fVar2 = _DAT_00523ea4 * pfVar8[2] +
                           _DAT_00523ea0 * pfVar8[1] + _DAT_00523e9c * *pfVar8 + pfVar8[3],
                  ABS(fVar2) <= _DAT_00523e98)))) {
                fStack_c = _DAT_00523e9c - *pfVar8 * fVar2;
                fStack_8 = _DAT_00523ea0 - pfVar8[1] * fVar2;
                fStack_4 = _DAT_00523ea4 - pfVar8[2] * fVar2;
                _DAT_00523ed8 = fVar2;
                iVar5 = FUN_00425820(pfVar8,puVar9[-5],pfVar8,&fStack_c,
                                     SQRT(_DAT_00523ed4 - fVar2 * fVar2),puVar1,param_3,param_4,
                                     0.0 <= fVar2);
                if (iVar5 != 0) {
                  return 1;
                }
              }
              pfVar8 = pfVar8 + 8;
              uVar7 = uVar7 + 1;
            } while (uVar7 < (uint)puVar9[3]);
          }
        }
        else {
          uVar6 = 0;
          if (puVar9[3] != 0) {
            do {
              fVar2 = _DAT_00523ea4 * pfVar8[2] +
                      _DAT_00523ea0 * pfVar8[1] + _DAT_00523e9c * *pfVar8 + pfVar8[3];
              if (ABS(fVar2) <= _DAT_00523e98) {
                fStack_c = _DAT_00523e9c - *pfVar8 * fVar2;
                fStack_8 = _DAT_00523ea0 - pfVar8[1] * fVar2;
                fStack_4 = _DAT_00523ea4 - pfVar8[2] * fVar2;
                _DAT_00523ed8 = fVar2;
                iVar3 = FUN_00425820(pfVar8,puVar9[-5],pfVar8,&fStack_c,
                                     SQRT(_DAT_00523ed4 - fVar2 * fVar2),puVar1,param_3,param_4,
                                     0.0 <= fVar2);
                if (iVar3 != 0) {
                  return 1;
                }
              }
              pfVar8 = pfVar8 + 8;
              uVar6 = uVar6 + 1;
            } while (uVar6 < (uint)puVar9[3]);
          }
        }
      }
      local_1c = local_1c + 1;
      puVar9 = puVar9 + 0x80;
    } while (local_1c < param_2);
  }
  return 0;
}

