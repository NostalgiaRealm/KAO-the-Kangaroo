/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00485540 FUN_00485540
 * Signature and identifiers may be inferred. Body: 00485540-00485663
 * Decompiler message: 
 */

void FUN_00485540(uint *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  uint local_10;
  
  local_10 = 0;
  if (*param_1 != 0) {
    iVar9 = 0;
    do {
      puVar7 = (undefined4 *)(param_1[5] + iVar9);
      uVar2 = *puVar7;
      uVar3 = puVar7[1];
      uVar4 = puVar7[2];
      uVar1 = puVar7[0xf];
      iVar8 = puVar7[0x15];
      *(undefined4 *)(iVar8 + 0x1c) = uVar1;
      *(undefined4 *)(iVar8 + 0x20) = uVar1;
      puVar7 = *(undefined4 **)(param_1[5] + 0x54 + iVar9);
      *puVar7 = 0;
      puVar7[1] = 0;
      puVar7[2] = 0;
      iVar8 = *(int *)(param_1[5] + 0x54 + iVar9);
      *(undefined2 *)(iVar8 + 0x38) = 0;
      *(undefined2 *)(iVar8 + 0x3a) = 0;
      *(undefined2 *)(iVar8 + 0x3c) = 0;
      *(undefined4 *)(iVar8 + 0xc) = uVar2;
      *(undefined4 *)(iVar8 + 0x10) = uVar3;
      *(byte *)(iVar8 + 0x3f) = *(byte *)(iVar8 + 0x3f) | 0x1c;
      *(undefined4 *)(iVar8 + 0x14) = uVar4;
      uVar5 = param_1[5];
      uVar6 = *(uint *)(uVar5 + 0x44 + iVar9);
      iVar8 = __ftol();
      *(uint *)(*(int *)(uVar5 + iVar9 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar8 << 0x18;
      param_1[0x14] = param_1[0x22];
      param_1[0x16] = *param_1;
      param_1[0x15] = local_10;
      param_1[0x17] = param_1[0x21];
      thunk_FUN_00485400(param_1[5] + iVar9,param_1 + 7);
      local_10 = local_10 + 1;
      iVar9 = iVar9 + 0x60;
    } while (local_10 < *param_1);
  }
  uVar5 = param_1[0x22];
  param_1[0x22] = uVar5 + 5;
  if ((int)param_1[0x21] <= (int)(uVar5 + 5)) {
    thunk_FUN_004790a0(param_1,1);
  }
  return;
}

