// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004441e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004441e0(undefined4 *param_1,int param_2,float param_3,float param_4,float param_5,
                 undefined4 param_6,undefined4 param_7)

{
  float *pfVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 local_180;
  float local_17c [4];
  float local_16c;
  undefined4 local_168;
  undefined4 local_160;
  float local_15c;
  undefined4 local_158;
  undefined4 local_150;
  float local_14c;
  undefined4 local_148;
  float local_140 [2];
  float local_138 [6];
  float local_120;
  float local_110;
  undefined1 local_100 [8];
  uint auStack_f8 [12];
  uint local_c8;
  uint local_a8;
  uint local_88;
  int aiStack_80 [32];
  
  local_180 = *param_1;
  local_17c[3] = (float)local_180;
  local_16c = (float)param_1[1] + param_5 * (float)_DAT_004c7108;
  local_17c[0] = local_16c;
  local_168 = param_1[2];
  local_17c[1] = (float)param_1[2];
  local_150 = *param_1;
  local_160 = *param_1;
  local_14c = (float)param_1[1] - param_5 * (float)_DAT_004c7108;
  local_15c = local_14c;
  local_148 = param_1[2];
  local_158 = param_1[2];
  if (param_2 != 0) {
    iVar2 = 4;
    pfVar1 = local_17c;
    do {
      iVar2 = iVar2 + -1;
      *pfVar1 = (param_3 + param_3) - *pfVar1;
      pfVar1 = pfVar1 + 4;
    } while (iVar2 != 0);
  }
  thunk_FUN_00494e60(local_140,&local_180,&DAT_0057d728,4);
  iVar2 = 0;
  pfVar1 = local_138;
  do {
    if (*pfVar1 < _DAT_004c7134) {
      if (iVar2 < 4) {
        return;
      }
      break;
    }
    iVar2 = iVar2 + 1;
    pfVar1 = pfVar1 + 4;
  } while (iVar2 < 4);
  param_4 = param_4 * (float)_DAT_004c7108;
  local_140[0] = local_140[0] - param_4;
  local_138[2] = local_138[2] + param_4;
  local_120 = local_120 + param_4;
  local_110 = local_110 - param_4;
  thunk_FUN_00494f00(local_100,local_140,&DAT_004de7ec,4);
  if ((local_88 & local_a8 & local_c8 & auStack_f8[4]) == 0) {
    iVar2 = 0;
    puVar3 = &DAT_004d2a34;
    do {
      puVar4 = puVar3 + 2;
      *(undefined4 *)((int)aiStack_80 + iVar2) = *(undefined4 *)((int)auStack_f8 + iVar2 + 8);
      *(undefined4 *)((int)aiStack_80 + iVar2 + 4) = *(undefined4 *)((int)auStack_f8 + iVar2 + 0xc);
      *(undefined4 *)((int)aiStack_80 + iVar2 + 8) = *(undefined4 *)((int)auStack_f8 + iVar2);
      *(undefined4 *)((int)aiStack_80 + iVar2 + 0xc) = *(undefined4 *)((int)auStack_f8 + iVar2 + 4);
      *(undefined1 **)((int)aiStack_80 + iVar2 + 0x1c) = local_100 + iVar2;
      *(undefined4 *)((int)aiStack_80 + iVar2 + 0x10) = puVar3[-1];
      *(undefined4 *)((int)aiStack_80 + iVar2 + 0x14) = *puVar3;
      *(undefined4 *)((int)aiStack_80 + iVar2 + 0x18) = param_7;
      iVar2 = iVar2 + 0x20;
      puVar3 = puVar4;
    } while ((int)puVar4 < 0x4d2a54);
    (*DAT_005ccda8)(3,param_6);
    thunk_FUN_00439550(aiStack_80,4);
  }
  return;
}


