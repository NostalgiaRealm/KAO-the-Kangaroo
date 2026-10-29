// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00419fc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00419fc0(float *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  float local_140;
  float local_13c;
  float local_138;
  float local_130;
  float local_12c;
  float local_128;
  float local_120;
  float local_11c;
  float local_118;
  float local_110;
  float local_10c;
  float local_108;
  int aiStack_100 [32];
  undefined1 local_80 [8];
  uint auStack_78 [30];
  
  local_118 = *(float *)(&DAT_00522e4c + param_2 * 0x18) * (float)_DAT_004c7108;
  local_140 = *param_1 - local_118;
  local_13c = param_1[1] + (float)_DAT_004c7108;
  local_138 = param_1[2] - local_118;
  local_130 = local_118 + *param_1;
  local_118 = local_118 + param_1[2];
  local_12c = local_13c;
  local_128 = local_138;
  local_120 = local_130;
  local_11c = local_13c;
  local_110 = local_140;
  local_10c = local_13c;
  local_108 = local_118;
  thunk_FUN_00494f00(local_80,&local_140,&DAT_0057d728,4);
  uVar5 = 0;
  uVar6 = 0xffffffff;
  puVar2 = auStack_78 + 4;
  iVar7 = 4;
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 8;
    uVar5 = uVar5 | uVar1;
    uVar6 = uVar6 & uVar1;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  if ((uVar6 == 0) && ((uVar5 & 0x10) == 0)) {
    iVar7 = 0;
    puVar3 = &DAT_004d2a34;
    do {
      puVar4 = puVar3 + 2;
      *(undefined4 *)((int)aiStack_100 + iVar7) = *(undefined4 *)((int)auStack_78 + iVar7 + 8);
      *(undefined4 *)((int)aiStack_100 + iVar7 + 4) = *(undefined4 *)((int)auStack_78 + iVar7 + 0xc)
      ;
      *(undefined4 *)((int)aiStack_100 + iVar7 + 8) = *(undefined4 *)((int)auStack_78 + iVar7);
      *(undefined4 *)((int)aiStack_100 + iVar7 + 0xc) = *(undefined4 *)((int)auStack_78 + iVar7 + 4)
      ;
      *(undefined1 **)((int)aiStack_100 + iVar7 + 0x1c) = local_80 + iVar7;
      *(undefined4 *)((int)aiStack_100 + iVar7 + 0x10) = puVar3[-1];
      *(undefined4 *)((int)aiStack_100 + iVar7 + 0x14) = *puVar3;
      *(undefined4 *)((int)aiStack_100 + iVar7 + 0x18) = 0xffffffff;
      iVar7 = iVar7 + 0x20;
      puVar3 = puVar4;
    } while ((int)puVar4 < 0x4d2a54);
    (*DAT_005ccda8)(3,DAT_00523374);
    thunk_FUN_00439550(aiStack_100,4);
  }
  return;
}


