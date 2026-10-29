// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00484c10

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00484c10(uint *param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  float fVar8;
  uint local_28;
  
  puVar3 = param_1;
  param_1[0x22] = param_1[0x14] >> 1;
  local_28 = 0;
  if (*param_1 != 0) {
    param_1 = (uint *)0x0;
    do {
      uVar7 = puVar3[0x22];
      if ((int)uVar7 < 0x168) {
        uVar6 = 0xff;
        uVar5 = 0;
        fsin((float10)(int)uVar7 * (float10)_DAT_004c7b70);
        iVar4 = __ftol();
      }
      else if (_DAT_004c70f8 <= (double)(int)uVar7) {
        uVar5 = 0xff;
        uVar6 = 0;
        iVar4 = 0xff;
        puVar3[0x22] = 0x2d0;
      }
      else {
        fsin((float10)((int)uVar7 % 0x168) * (float10)_DAT_004c7b70);
        uVar5 = __ftol();
        uVar6 = 0xff - uVar5;
        iVar4 = 0xff;
      }
      uVar7 = puVar3[8];
      uVar1 = puVar3[9];
      iVar2 = *(int *)(puVar3[5] + 0x54 + (int)param_1);
      fVar8 = (float)(int)puVar3[0x22] * (float)_DAT_004c7b60 + (float)_DAT_004c7070;
      *(uint *)(iVar2 + 4) = puVar3[7];
      *(uint *)(iVar2 + 8) = uVar7;
      *(uint *)(iVar2 + 0xc) = uVar1;
      *(float *)(iVar2 + 0x20) = fVar8;
      *(byte *)(iVar2 + 0x6d) = *(byte *)(iVar2 + 0x6d) & 0x87;
      *(undefined2 *)(iVar2 + 0x10) = 0;
      *(undefined2 *)(iVar2 + 0x12) = 0;
      *(undefined2 *)(iVar2 + 0x14) = 0;
      *(uint *)(*(int *)(puVar3[5] + 0x54 + (int)param_1) + 0x18) =
           (iVar4 << 8 | uVar5) << 0x10 | uVar6;
      thunk_FUN_00499f90(puVar3[0x26],puVar3 + 7);
      thunk_FUN_00499f20(puVar3[0x26],(float)(uVar5 * 4) * fVar8,0,(float)(uVar6 * 4) * fVar8);
      if (iVar4 == 0) {
        uVar7 = puVar3[0x26];
        fVar8 = 0.0;
      }
      else {
        uVar7 = puVar3[0x26];
        fVar8 = (float)(iVar4 + 0x80);
      }
      thunk_FUN_00499f60(uVar7,fVar8);
      local_28 = local_28 + 1;
      param_1 = (uint *)((int)param_1 + 0x60);
    } while (local_28 < *puVar3);
  }
  return;
}


