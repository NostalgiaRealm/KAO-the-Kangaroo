// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004017f3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004946d0(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  float fVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  float10 fVar12;
  float10 extraout_ST1;
  uint uStack_42c;
  sbyte sStack_428;
  uint uStack_420;
  int aiStack_400 [256];
  
  iVar2 = *(int *)(param_1 + 0x203c);
  fVar4 = (float)(int)((uint)*(ushort *)(param_1 + 0x244c) * (DAT_005b4584 & 0xffff)) *
          _DAT_004c7ddc;
  uStack_420 = 0;
  if (0 < iVar2) {
    piVar7 = aiStack_400;
    fVar12 = ((float10)*(byte *)(param_1 + 0x205c) * (float10)_DAT_004c7dd0) / (float10)iVar2;
    do {
      fsin(((float10)(int)uStack_420 + (float10)fVar4) * fVar12);
      iVar5 = __ftol();
      *piVar7 = iVar5;
      uStack_420 = uStack_420 + 1;
      piVar7 = piVar7 + 1;
      fVar12 = extraout_ST1;
    } while ((int)uStack_420 < iVar2);
  }
  iVar5 = *(int *)(param_1 + 0x815c);
  uStack_42c = *(uint *)(param_1 + 0x2040);
  puVar10 = *(undefined1 **)(param_1 + 0x2048);
  uVar1 = uStack_42c - 1;
  if (iVar2 == 0x10) {
    sStack_428 = 4;
  }
  else if (iVar2 == 0x20) {
    sStack_428 = 5;
  }
  else if (iVar2 == 0x40) {
    sStack_428 = 6;
  }
  else {
    sStack_428 = 7;
    if (iVar2 != 0x80) {
      sStack_428 = 8;
    }
  }
  uStack_420 = 0;
  if (uStack_42c != 0) {
    do {
      fsin(((float10)uStack_420 + (float10)fVar4) *
           (((float10)*(byte *)(param_1 + 0x205b) * (float10)_DAT_004c7dd0) /
           (float10)(int)uStack_42c));
      uVar6 = __ftol();
      puVar11 = puVar10 + *(int *)(param_1 + 0x203c);
      if (puVar10 < puVar11) {
        piVar7 = aiStack_400;
        puVar9 = puVar10;
        do {
          iVar3 = *piVar7;
          piVar7 = piVar7 + 1;
          uVar8 = uVar6 & iVar2 - 1U;
          puVar10 = puVar9 + 1;
          uVar6 = uVar6 + 1;
          *puVar9 = *(undefined1 *)(uVar8 + iVar5 + ((iVar3 + uStack_420 & uVar1) << sStack_428));
          puVar9 = puVar10;
        } while (puVar10 < puVar11);
      }
      uStack_42c = *(uint *)(param_1 + 0x2040);
      uStack_420 = uStack_420 + 1;
    } while (uStack_420 < uStack_42c);
  }
  return;
}


