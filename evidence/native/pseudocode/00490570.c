// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00490570

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00490570(int param_1)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_68;
  undefined1 auStack_48 [72];
  
  pfVar1 = *(float **)(param_1 + 0x14);
  *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
  fStack_c8 = *pfVar1 + pfVar1[3];
  fStack_c4 = pfVar1[1] + pfVar1[4];
  fStack_c0 = pfVar1[2] + pfVar1[5];
  pfVar1[3] = pfVar1[3] + pfVar1[6];
  pfVar1[4] = pfVar1[4] + pfVar1[7];
  pfVar1[5] = pfVar1[5] + pfVar1[8];
  thunk_FUN_00420f10(*(undefined4 *)(param_1 + 0x14),&fStack_c8,auStack_48,0x3f800000);
  thunk_FUN_00496710(*(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54),auStack_48);
  iVar4 = *(int *)(*(int *)(param_1 + 0x14) + 0x54);
  *(byte *)(iVar4 + 0x6d) = *(byte *)(iVar4 + 0x6d) | 1;
  pfVar1 = *(float **)(param_1 + 0x14);
  *pfVar1 = fStack_c8;
  pfVar1[1] = fStack_c4;
  pfVar1[2] = fStack_c0;
  pfVar1 = *(float **)(param_1 + 0x14);
  fStack_c8 = *pfVar1;
  fStack_c4 = pfVar1[1];
  fStack_a4 = fStack_c8 - _DAT_004c71dc;
  fStack_c0 = pfVar1[2];
  fStack_a0 = fStack_c4 - _DAT_004c71dc;
  fStack_9c = fStack_c0 - _DAT_004c71dc;
  fStack_98 = fStack_c8 + _DAT_004c71dc;
  fStack_94 = fStack_c4 + _DAT_004c71dc;
  uStack_74 = 0;
  uStack_70 = 3;
  uStack_78 = 0;
  uStack_7c = 0;
  uStack_68 = 1;
  fStack_90 = fStack_c0 + _DAT_004c71dc;
  iVar4 = thunk_FUN_00425240(0,1,&fStack_c8,0x42000000,1);
  fVar3 = DAT_00578d2c;
  fVar2 = DAT_00578d24;
  if (iVar4 != 0) {
    uVar5 = thunk_FUN_0049e5c0(s_engine_xplode_004de124,1,0,0x44160000,0x44bb8000,0,0);
    thunk_FUN_0049e620(uVar5);
    fStack_b0 = fStack_c8;
    fStack_ac = fStack_c4;
    fStack_a8 = fStack_c0;
    uStack_68 = 0;
    FUN_00477a10(0x1e,&fStack_b0,0);
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  pfVar1 = *(float **)(param_1 + 0x14);
  fStack_b8 = DAT_00578d28 + _DAT_004c7118;
  fStack_bc = DAT_00578d24;
  fStack_b4 = DAT_00578d2c;
  if ((float)_DAT_004c7d68 <
      (DAT_00578d24 - *pfVar1) * (DAT_00578d24 - *pfVar1) +
      (fStack_b8 - pfVar1[1]) * (fStack_b8 - pfVar1[1]) +
      (DAT_00578d2c - pfVar1[2]) * (DAT_00578d2c - pfVar1[2])) {
    if (0x15e < *(int *)(param_1 + 0x88)) {
      thunk_FUN_004790a0(param_1,1);
    }
  }
  else {
    iVar4 = thunk_FUN_00463690(CONCAT22(extraout_var,DAT_00578d1c._2_2_),
                               *(undefined4 *)(param_1 + 0x5c),0);
    if (iVar4 != 0) {
      uVar5 = thunk_FUN_0049e5c0(s_engine_xplode_004de124,1,&fStack_98,0x45000000,0x455ac000,0,0);
      thunk_FUN_0049e620(uVar5);
      fStack_b0 = fVar2;
      fStack_ac = fStack_b8;
      fStack_a8 = fVar3;
      FUN_00477a10(7,&fStack_b0,0);
      uStack_68 = 0;
      FUN_00477a10(0x1e,&fStack_b0,0);
      thunk_FUN_004790a0(param_1,1);
      DAT_00566998 = 0x104;
      return;
    }
  }
  return;
}


