/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048e960 FUN_0048e960
 * Signature and identifiers may be inferred. Body: 0048e960-0048eaa7
 * Decompiler message: 
 */

void FUN_0048e960(uint *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar10;
  
  puVar7 = param_1;
  param_1 = (uint *)0x0;
  puVar7[0x22] = puVar7[0x22] + 1;
  if (*puVar7 != 0) {
    iVar10 = 0;
    do {
      puVar8 = (undefined4 *)(puVar7[5] + iVar10);
      uVar2 = *puVar8;
      uVar3 = puVar8[1];
      uVar4 = puVar8[2];
      uVar1 = puVar8[0xf];
      iVar9 = puVar8[0x15];
      *(undefined4 *)(iVar9 + 0x1c) = uVar1;
      *(undefined4 *)(iVar9 + 0x20) = uVar1;
      puVar8 = *(undefined4 **)(puVar7[5] + 0x54 + iVar10);
      *puVar8 = 0;
      puVar8[1] = 0;
      puVar8[2] = 0;
      iVar9 = *(int *)(puVar7[5] + 0x54 + iVar10);
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(undefined2 *)(iVar9 + 0x3c) = 0;
      *(undefined4 *)(iVar9 + 0xc) = uVar2;
      *(undefined4 *)(iVar9 + 0x10) = uVar3;
      *(undefined4 *)(iVar9 + 0x14) = uVar4;
      *(byte *)(iVar9 + 0x3f) = *(byte *)(iVar9 + 0x3f) | 0x1c;
      uVar5 = puVar7[5];
      uVar6 = *(uint *)(uVar5 + 0x44 + iVar10);
      iVar9 = __ftol();
      *(uint *)(*(int *)(uVar5 + iVar10 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar9 << 0x18;
      *(float *)(puVar7[5] + 0xc + iVar10) = (float)param_1;
      *(uint *)(puVar7[5] + 0x48 + iVar10) = puVar7[0x22];
      thunk_FUN_0048e7d0(puVar7[5] + iVar10,puVar7 + 7);
      param_1 = (uint *)((int)param_1 + 1);
      iVar10 = iVar10 + 0x60;
    } while (param_1 < *puVar7);
  }
  uVar5 = puVar7[0x14];
  puVar7[0x14] = uVar5 + 0x1e;
  if (puVar7[0x15] <= uVar5 + 0x1e) {
    thunk_FUN_004790a0(puVar7,1);
    DAT_005aaf88 = 0;
  }
  return;
}

