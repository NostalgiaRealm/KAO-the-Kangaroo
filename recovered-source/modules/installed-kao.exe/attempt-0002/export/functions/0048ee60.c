/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048ee60 FUN_0048ee60
 * Signature and identifiers may be inferred. Body: 0048ee60-0048efe1
 * Decompiler message: 
 */

void FUN_0048ee60(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  float fVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  
  puVar8 = param_1;
  uVar2 = *param_1;
  param_1[0x22] = param_1[0x22] + 1;
  param_1 = (uint *)0x0;
  if (uVar2 != 0) {
    iVar10 = 0;
    do {
      puVar1 = (undefined4 *)(puVar8[5] + iVar10);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      if ((float)puVar8[0x13] < 0.0) {
        puVar8[0x13] = 0x3a83126f;
      }
      iVar9 = puVar1[0x15];
      fVar7 = ((float)puVar8[0x13] + 1.0) *
              (255.0 - (1.0 - (float)puVar8[0x14] / (float)(int)puVar8[0x16]) * 255.0) *
              (float)puVar1[0xf] * 0.003921569;
      *(float *)(iVar9 + 0x1c) = fVar7;
      *(float *)(iVar9 + 0x20) = fVar7;
      puVar1 = *(undefined4 **)(puVar8[5] + 0x54 + iVar10);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      uVar2 = puVar8[0x22];
      iVar9 = *(int *)(puVar8[5] + 0x54 + iVar10);
      *(short *)(iVar9 + 0x3c) = (short)(uVar2 << 0xb);
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(undefined4 *)(iVar9 + 0xc) = uVar3;
      *(undefined4 *)(iVar9 + 0x10) = uVar4;
      *(undefined4 *)(iVar9 + 0x14) = uVar5;
      *(byte *)(iVar9 + 0x3f) =
           (uVar2 << 0xb == -0x10000) << 4 | *(byte *)(iVar9 + 0x3f) & 0xef | 0xc;
      uVar2 = puVar8[5];
      uVar6 = *(uint *)(uVar2 + 0x44 + iVar10);
      iVar9 = __ftol();
      *(uint *)(*(int *)(uVar2 + iVar10 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar9 << 0x18;
      *(uint *)(puVar8[5] + 0x48 + iVar10) = puVar8[0x22];
      thunk_FUN_0048ecf0(puVar8[5] + iVar10,puVar8 + 7);
      param_1 = (uint *)((int)param_1 + 1);
      iVar10 = iVar10 + 0x60;
    } while (param_1 < *puVar8);
  }
  uVar2 = puVar8[0x14];
  puVar8[0x14] = uVar2 + 0x1e;
  if (puVar8[0x16] <= uVar2 + 0x1e) {
    thunk_FUN_004790a0(puVar8,1);
  }
  return;
}

