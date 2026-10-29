// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00484600

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00484600(uint *param_1)

{
  float *pfVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 auStack_f0 [24];
  undefined4 uStack_90;
  uint *puStack_8c;
  float *pfStack_88;
  float local_74;
  uint local_70;
  float local_6c;
  undefined4 local_68 [26];
  
  local_70 = 0;
  if (*param_1 != 0) {
    iVar7 = 0;
    do {
      pfVar1 = (float *)(param_1[5] + iVar7);
      if (*(int *)(param_1[5] + 0x4c + iVar7) == 0) {
        if ((float)param_1[8] <= pfVar1[1]) {
          *pfVar1 = pfVar1[3] + *pfVar1;
          pfVar1[1] = pfVar1[4] + pfVar1[1];
          pfVar1[2] = pfVar1[5] + pfVar1[2];
          pfVar1[3] = pfVar1[6] + pfVar1[3];
          pfVar1[4] = pfVar1[4] + pfVar1[7];
          pfVar1[5] = pfVar1[5] + pfVar1[8];
          pfVar1[0x12] = (float)((int)pfVar1[0x12] + 1);
          puVar5 = (undefined4 *)(param_1[5] + iVar7);
          uVar2 = *puVar5;
          local_74 = (float)puVar5[0xf] * _DAT_004c74f8;
          uVar3 = puVar5[1];
          uVar4 = puVar5[2];
          iVar6 = puVar5[0x15];
          local_6c = local_74 + local_74;
          *(float *)(iVar6 + 0x1c) = local_6c;
          *(float *)(iVar6 + 0x20) = local_6c;
          puVar5 = *(undefined4 **)(param_1[5] + 0x54 + iVar7);
          *puVar5 = 0;
          puVar5[1] = 0;
          puVar5[2] = 0;
          iVar6 = *(int *)(param_1[5] + 0x54 + iVar7);
          *(undefined4 *)(iVar6 + 0xc) = uVar2;
          *(undefined4 *)(iVar6 + 0x10) = uVar3;
          *(byte *)(iVar6 + 0x3f) = *(byte *)(iVar6 + 0x3f) & 0xef | 0xc;
          *(undefined4 *)(iVar6 + 0x14) = uVar4;
          *(undefined2 *)(iVar6 + 0x38) = 0;
          *(undefined2 *)(iVar6 + 0x3a) = 0;
          *(undefined2 *)(iVar6 + 0x3c) = 0;
          *(uint *)(*(int *)(param_1[5] + iVar7 + 0x54) + 0x34) =
               *(uint *)(param_1[5] + 0x44 + iVar7) | 0xff000000;
        }
        else {
          param_1[0x22] = param_1[0x22] + 1;
          pfVar1[0x13] = 1.4013e-45;
          puVar5 = (undefined4 *)(iVar7 + param_1[5]);
          local_68[0] = *puVar5;
          pfStack_88 = &local_74;
          local_68[1] = puVar5[1];
          local_68[2] = puVar5[2];
          puVar5 = local_68;
          puVar8 = auStack_f0;
          for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
            *puVar8 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar8 = puVar8 + 1;
          }
          local_74 = 0.6;
          thunk_FUN_0047a180();
        }
      }
      else {
        *(uint *)((int)pfVar1[0x15] + 0x34) = (uint)pfVar1[0x11] & 0xffffff;
      }
      local_70 = local_70 + 1;
      iVar7 = iVar7 + 0x60;
    } while (local_70 < *param_1);
  }
  if ((int)(*param_1 - 1) <= (int)param_1[0x22]) {
    pfStack_88 = (float *)0x1;
    puStack_8c = param_1;
    uStack_90 = 0x484796;
    thunk_FUN_004790a0();
  }
  return;
}


