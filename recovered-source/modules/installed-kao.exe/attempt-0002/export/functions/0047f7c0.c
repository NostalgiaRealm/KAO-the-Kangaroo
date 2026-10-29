/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0047f7c0 FUN_0047f7c0
 * Signature and identifiers may be inferred. Body: 0047f7c0-0047f84f;0047f851-0047fa47
 * Decompiler message: 
 */

void FUN_0047f7c0(uint *param_1)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint *puVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float10 fVar12;
  uint local_c;
  float local_8;
  uint local_4;
  
  puVar7 = param_1;
  local_c = param_1[10];
  local_4 = param_1[0xc];
  local_8 = (float)param_1[0xb] + 16.0;
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],&local_c);
    uVar3 = *(uint *)(param_1[5] + 0x44);
    param_1._2_1_ = (byte)(uVar3 >> 0x10);
    thunk_FUN_00499f20(puVar7[0x26],(float)((ulonglong)param_1._2_1_ << 1),
                       (float)((uVar3 >> 8 & 0xff) << 1),(float)((uVar3 & 0xff) << 1));
    fVar12 = (float10)fcos(((float10)3.14 / (float10)puVar7[0x17]) * (float10)(int)puVar7[0x22]);
    thunk_FUN_00499f60(puVar7[0x26],
                       (float)((float10)puVar7[0x16] * (fVar12 * (float10)0.5 + (float10)1.0)));
  }
  if (((int)*puVar7 < (int)puVar7[1]) && ((int)puVar7[0x24] < (int)puVar7[0x25])) {
    thunk_FUN_0047f660(*puVar7 * 0x60 + puVar7[5],puVar7 + 7);
    puVar7[0x25] = 0;
    *puVar7 = *puVar7 + 1;
  }
  puVar7[0x25] = puVar7[0x25] + 1;
  puVar7[0x22] = puVar7[0x22] + 1;
  param_1 = (uint *)0x0;
  if (*puVar7 != 0) {
    iVar11 = 0;
    do {
      pfVar8 = (float *)(puVar7[5] + iVar11);
      *pfVar8 = pfVar8[3] + *pfVar8;
      pfVar8[1] = pfVar8[4] + pfVar8[1];
      pfVar8[2] = pfVar8[5] + pfVar8[2];
      pfVar8[3] = pfVar8[3] + pfVar8[6];
      pfVar8[4] = pfVar8[4] + pfVar8[7];
      pfVar8[5] = pfVar8[5] + pfVar8[8];
      pfVar8[0x12] = (float)((int)pfVar8[0x12] + 1);
      iVar9 = puVar7[5] + iVar11;
      if (*(int *)(iVar9 + 0x4c) < *(int *)(iVar9 + 0x48)) {
        thunk_FUN_0047f660(iVar9,puVar7 + 7);
      }
      puVar1 = (undefined4 *)(puVar7[5] + iVar11);
      uVar4 = *puVar1;
      uVar5 = puVar1[1];
      uVar6 = puVar1[2];
      fVar2 = (float)puVar1[0xf];
      iVar9 = puVar1[0x15];
      *(float *)(iVar9 + 0x1c) = fVar2 * 6.0;
      *(float *)(iVar9 + 0x20) = fVar2 * 6.0;
      puVar1 = *(undefined4 **)(puVar7[5] + 0x54 + iVar11);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar9 = *(int *)(puVar7[5] + 0x54 + iVar11);
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(undefined2 *)(iVar9 + 0x3c) = 0;
      *(undefined4 *)(iVar9 + 0xc) = uVar4;
      *(undefined4 *)(iVar9 + 0x10) = uVar5;
      *(undefined4 *)(iVar9 + 0x14) = uVar6;
      *(byte *)(iVar9 + 0x3f) = *(byte *)(iVar9 + 0x3f) | 0x1c;
      uVar3 = *(uint *)(puVar7[5] + 0x44 + iVar11);
      iVar9 = puVar7[5] + iVar11;
      iVar10 = __ftol();
      iVar11 = iVar11 + 0x60;
      *(uint *)(*(int *)(iVar9 + 0x54) + 0x34) = uVar3 & 0xffffff | iVar10 << 0x18;
      param_1 = (uint *)((int)param_1 + 1);
    } while (param_1 < *puVar7);
  }
  return;
}

