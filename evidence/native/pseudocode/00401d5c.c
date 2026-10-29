// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d5c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00419fc0(float *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  float fStack_140;
  float fStack_13c;
  float fStack_138;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  int aiStack_100 [32];
  undefined1 auStack_80 [8];
  uint auStack_78 [30];
  
  fStack_118 = *(float *)(&DAT_00522e4c + param_2 * 0x18) * (float)_DAT_004c7108;
  fStack_140 = *param_1 - fStack_118;
  fStack_13c = param_1[1] + (float)_DAT_004c7108;
  fStack_138 = param_1[2] - fStack_118;
  fStack_130 = fStack_118 + *param_1;
  fStack_118 = fStack_118 + param_1[2];
  fStack_12c = fStack_13c;
  fStack_128 = fStack_138;
  fStack_120 = fStack_130;
  fStack_11c = fStack_13c;
  fStack_110 = fStack_140;
  fStack_10c = fStack_13c;
  fStack_108 = fStack_118;
  thunk_FUN_00494f00(auStack_80,&fStack_140,&DAT_0057d728,4);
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
      *(undefined1 **)((int)aiStack_100 + iVar7 + 0x1c) = auStack_80 + iVar7;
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


