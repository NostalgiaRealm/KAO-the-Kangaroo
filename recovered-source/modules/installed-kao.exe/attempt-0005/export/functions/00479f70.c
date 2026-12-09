/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00479f70 FUN_00479f70
 * Signature and identifiers may be inferred. Body: 00479f70-0047a10e
 * Decompiler message: 
 */

void FUN_00479f70(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  float fVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  float *pfVar13;
  uint local_20;
  
  uVar2 = param_1[0x22];
  param_1[0x22] = uVar2 + 1;
  if ((int)(uVar2 + 1) < (int)param_1[0x21]) {
    iVar11 = __ftol();
    iVar12 = 0;
    local_20 = 0;
    if (*param_1 != 0) {
      do {
        pfVar13 = (float *)(iVar12 + param_1[5]);
        *pfVar13 = *pfVar13 + pfVar13[3];
        pfVar13[1] = pfVar13[4] + pfVar13[1];
        pfVar13[2] = pfVar13[5] + pfVar13[2];
        thunk_FUN_00478eb0(pfVar13 + 3,pfVar13 + 3,pfVar13 + 6);
        pfVar13[0x12] = (float)((int)pfVar13[0x12] + 1);
        puVar1 = (undefined4 *)(param_1[5] + iVar12);
        uVar3 = *puVar1;
        uVar4 = puVar1[1];
        uVar5 = puVar1[2];
        if (puVar1[0x16] == 0) {
          puVar6 = (undefined4 *)puVar1[0x15];
          uVar7 = *puVar1;
          fVar8 = (float)puVar1[1];
          uVar9 = puVar1[2];
          *puVar6 = uVar3;
          puVar6[1] = uVar4;
          puVar6[2] = uVar5;
          puVar6[3] = uVar7;
          puVar6[4] = fVar8 + 2.0;
          puVar6[5] = uVar9;
          iVar10 = *(int *)(param_1[5] + 0x54 + iVar12);
          *(uint *)(iVar10 + 0x18) = iVar11 << 0x18 | 0xa0a0ff;
          *(uint *)(iVar10 + 0x1c) = iVar11 << 0x18 | 0xc8c8ff;
        }
        else {
          uVar2 = param_1[0x22];
          fVar8 = (float)puVar1[0xf];
          iVar10 = puVar1[0x15];
          *(float *)(iVar10 + 0x1c) = (float)(int)uVar2 * fVar8;
          *(float *)(iVar10 + 0x20) = (float)(int)uVar2 * fVar8;
          iVar10 = *(int *)(param_1[5] + 0x54 + iVar12);
          *(undefined2 *)(iVar10 + 0x38) = 0x3fff;
          *(undefined4 *)(iVar10 + 0xc) = uVar3;
          *(undefined2 *)(iVar10 + 0x3a) = 0;
          *(undefined2 *)(iVar10 + 0x3c) = 0;
          *(undefined4 *)(iVar10 + 0x10) = uVar4;
          *(undefined4 *)(iVar10 + 0x14) = uVar5;
          *(byte *)(iVar10 + 0x3f) = *(byte *)(iVar10 + 0x3f) & 0xe3;
          *(uint *)(*(int *)(param_1[5] + 0x54 + iVar12) + 0x34) = iVar11 << 0x18 | 0x9696aa;
        }
        local_20 = local_20 + 1;
        iVar12 = iVar12 + 0x60;
      } while (local_20 < *param_1);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}

