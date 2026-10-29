// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401c8f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0041ea20(int param_1)

{
  float fVar1;
  int iVar2;
  int iVar3;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  float fStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined1 auStack_1c [28];
  
  iVar3 = DAT_005238a8;
  if (DAT_005238a8 == 0) {
    if (*(int *)(param_1 + 0x254) != 0) {
      return 0;
    }
    uStack_90 = 0xc2400000;
    uStack_8c = 0xc4800000;
    uStack_88 = 0xc2400000;
    uStack_9c = 0x42400000;
    uStack_98 = 0x44800000;
    uStack_94 = 0x42400000;
    fStack_b4 = 0.0;
    fStack_b0 = 0.0;
    fStack_ac = -96.0;
    thunk_FUN_00466840(&fStack_b4,&fStack_b4,
                       (uint)(ushort)(*(short *)(param_1 + 0x18) + 0x1000) << 3);
    fStack_b4 = fStack_b4 + *(float *)(param_1 + 8);
    fStack_a4 = 0.0;
    fStack_b0 = fStack_b0 + *(float *)(param_1 + 0xc);
    fStack_ac = fStack_ac + *(float *)(param_1 + 0x10);
    fStack_a8 = (float)((float10)(*(int *)(param_1 + 0x18) * 8 + 0x8000) * (float10)_DAT_004c74c0 *
                       (float10)_DAT_004c7098);
    iVar2 = thunk_FUN_00407a60(&uStack_90,&uStack_9c,&fStack_b4,&DAT_00578d24,fStack_a8);
    iVar3 = 0;
    if (iVar2 != 0) {
      iVar3 = DAT_005238a8 + 1;
      DAT_005238a8 = iVar3;
      *(undefined4 *)(param_1 + 0x254) = 0x46;
    }
  }
  if (DAT_005238a8 == 1) {
    fStack_b4 = *(float *)(param_1 + 8);
    fStack_b0 = *(float *)(param_1 + 0xc);
    fStack_a4 = 0.0;
    fStack_ac = *(float *)(param_1 + 0x10);
    uStack_90 = 0xc2400000;
    uStack_8c = 0xc4800000;
    uStack_88 = 0xc2400000;
    uStack_9c = 0x42400000;
    uStack_98 = 0x44800000;
    uStack_94 = 0x42400000;
    fStack_a8 = (float)((float10)(*(int *)(param_1 + 0x18) * 8 + 0x8000) * (float10)_DAT_004c74c0 *
                       (float10)_DAT_004c7098);
    iVar3 = thunk_FUN_00407a60(&uStack_90,&uStack_9c,&fStack_b4,&DAT_00578d24,fStack_a8);
    if (iVar3 != 0) {
      DAT_005238a8 = DAT_005238a8 + 1;
    }
  }
  if (DAT_005238a8 == 2) {
    uStack_90 = 0xc2400000;
    uStack_8c = 0xc4800000;
    uStack_88 = 0xc2400000;
    uStack_9c = 0x42400000;
    uStack_98 = 0x44800000;
    uStack_94 = 0x42400000;
    fStack_b4 = 0.0;
    fStack_b0 = 0.0;
    fStack_ac = 72.0;
    thunk_FUN_00466840(&fStack_b4,&fStack_b4,
                       CONCAT22((short)((uint)iVar3 >> 0x10),*(short *)(param_1 + 0x18) + 0x1000) <<
                       3);
    fStack_b4 = fStack_b4 + *(float *)(param_1 + 8);
    fStack_a4 = 0.0;
    fStack_b0 = fStack_b0 + *(float *)(param_1 + 0xc);
    fStack_ac = fStack_ac + *(float *)(param_1 + 0x10);
    fStack_a8 = (float)((float10)(*(int *)(param_1 + 0x18) * 8 + 0x8000) * (float10)_DAT_004c74c0 *
                       (float10)_DAT_004c7098);
    iVar3 = thunk_FUN_00407a60(&uStack_90,&uStack_9c,&fStack_b4,&DAT_00578d24,fStack_a8);
    if (iVar3 != 0) {
      DAT_005238a8 = DAT_005238a8 + 1;
    }
  }
  if ((DAT_005238a8 == 3) && (0 < *(int *)(param_1 + 0x254))) {
    uStack_90 = 0xc2400000;
    uStack_8c = 0xc4800000;
    uStack_88 = 0xc2400000;
    uStack_9c = 0x42400000;
    uStack_98 = 0x44800000;
    uStack_94 = 0x42400000;
    fStack_b4 = 0.0;
    fStack_b0 = 0.0;
    fStack_ac = 96.0;
    thunk_FUN_00466840(&fStack_b4,&fStack_b4,
                       CONCAT22((short)((uint)iVar3 >> 0x10),*(short *)(param_1 + 0x18) + 0x1000) <<
                       3);
    fStack_b4 = fStack_b4 + *(float *)(param_1 + 8);
    fStack_a4 = 0.0;
    fStack_b0 = fStack_b0 + *(float *)(param_1 + 0xc);
    fStack_ac = fStack_ac + *(float *)(param_1 + 0x10);
    fVar1 = (float)((float10)(*(int *)(param_1 + 0x18) * 8 + 0x8000) * (float10)_DAT_004c74c0 *
                   (float10)_DAT_004c7098);
    fStack_a8 = fVar1;
    iVar3 = thunk_FUN_00407a60(&uStack_90,&uStack_9c,&fStack_b4,&DAT_00578d24,fVar1);
    if (iVar3 != 0) {
      DAT_005238a8 = DAT_005238a8 + 1;
    }
    iVar3 = thunk_FUN_00407a60(&uStack_90,&uStack_9c,&fStack_b4,&DAT_00578d24,fVar1);
    if (iVar3 != 0) {
      *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x8c);
      fStack_a8 = *(float *)(param_1 + 8);
      fStack_a4 = *(float *)(param_1 + 0xc);
      uStack_a0 = *(undefined4 *)(param_1 + 0x10);
      *(undefined4 *)(param_1 + 0x24c) = 0;
      *(undefined4 *)(param_1 + 0x228) = 2;
      *(undefined4 *)(param_1 + 0x34) = 0;
      *(undefined1 *)(param_1 + 0x60) = 0x27;
      *(undefined4 *)(param_1 + 0x118) = 0;
      thunk_FUN_00444d60(&fStack_a8,auStack_1c,1,0);
      fStack_84 = *(float *)(param_1 + 8);
      uStack_80 = *(undefined4 *)(param_1 + 0xc);
      uStack_7c = *(undefined4 *)(param_1 + 0x10);
      *(float *)(param_1 + 0x260) = fStack_a4 + (float)_DAT_004c74b0;
      uStack_50 = 0x14;
      uStack_4c = 200;
      uStack_48 = 400;
      uStack_44 = 0x40;
      uStack_54 = 0x3fc00000;
      thunk_FUN_004764e0(0x2e,&fStack_84,0,0);
      DAT_005238a8 = 0;
      return 1;
    }
  }
  return 0;
}


