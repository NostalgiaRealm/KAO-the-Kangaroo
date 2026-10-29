// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401834

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004796a0(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float10 fVar5;
  int iVar6;
  float fVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [28];
  
  param_1[0x12] = 0.0;
  fVar7 = *(float *)(param_2 + 0x18);
  fVar2 = *(float *)(param_2 + 0xc);
  fVar11 = (float10)thunk_FUN_004991f0();
  fVar3 = *(float *)(param_2 + 0xc);
  param_1[1] = 0.0;
  *param_1 = (float)(fVar11 * (float10)(fVar7 - fVar2) + (float10)fVar3);
  fVar7 = *(float *)(param_2 + 0x20);
  fVar2 = *(float *)(param_2 + 0x14);
  fVar11 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(fVar11 * (float10)(fVar7 - fVar2) + (float10)*(float *)(param_2 + 0x14));
  if (param_1[0x15] == -NAN) {
    fVar7 = *(float *)(param_2 + 0x1c);
    fVar2 = *(float *)(param_2 + 0x10);
    fVar11 = (float10)thunk_FUN_004991f0();
    fVar11 = fVar11 * (float10)(fVar7 - fVar2) + (float10)*(float *)(param_2 + 0x10);
  }
  else {
    if (*(int *)(param_2 + 0x48) == 1) {
      param_1[1] = *(float *)(param_2 + 0x1c);
      goto LAB_0047972b;
    }
    fVar11 = (float10)thunk_FUN_004991f0();
    fVar11 = fVar11 * (float10)_DAT_004c71b0 + (float10)*(float *)(param_2 + 0x1c);
  }
  param_1[1] = (float)fVar11;
LAB_0047972b:
  param_1[9] = *param_1;
  param_1[10] = param_1[1];
  param_1[0xb] = param_1[2];
  fVar11 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)(fVar11 * (float10)_DAT_004c7898);
  fVar12 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)_DAT_004c76c0;
  param_1[5] = 0.0;
  param_1[6] = 0.0;
  param_1[4] = (float)(fVar12 * fVar11 - (float10)_DAT_004c74b0);
  fVar13 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)_DAT_004c7888;
  fStack_28 = *param_1;
  fStack_24 = param_1[1];
  param_1[8] = 0.0;
  fVar5 = (float10)_DAT_004c7818;
  fStack_20 = param_1[2];
  fVar12 = (float10)_DAT_004c76c0;
  param_1[0xc] = *param_1;
  param_1[0xd] = param_1[1];
  param_1[7] = (float)((fVar13 * fVar11 - fVar5) * fVar12);
  param_1[0xe] = param_1[2];
  iVar6 = thunk_FUN_00444d60(&fStack_28,auStack_1c,1,0);
  if (iVar6 == 0) {
    fVar7 = *(float *)(param_2 + 0x10);
    param_1[0x17] = 1.4013e-45;
    param_1[0xd] = fVar7;
  }
  else {
    param_1[0x17] = 0.0;
    param_1[0xd] = fStack_24;
  }
  iVar6 = param_2 + 0x5c;
  iVar1 = param_2 + 0x50;
  thunk_FUN_00474c50(iVar1,iVar6,param_1);
  thunk_FUN_00474c50(iVar1,iVar6,param_1 + 0xc);
  thunk_FUN_00496c30(*(undefined4 *)(param_2 + 0x4c),iVar1,iVar6);
  if (param_1[0x15] == -NAN) {
    fVar7 = (float)thunk_FUN_00496020(*(undefined4 *)(param_2 + 0x4c));
    param_1[0x15] = fVar7;
    param_1[0x16] = 0.0;
    *(undefined1 *)((int)fVar7 + 0x20) = 2;
    uVar4 = *(uint *)(param_2 + 0x44);
    uVar8 = __ftol();
    uVar9 = __ftol();
    uVar10 = __ftol();
    fVar7 = param_1[0x15];
    *(uint *)((int)fVar7 + 0x18) = uVar4 | 0x80000000;
    *(uint *)((int)fVar7 + 0x1c) = ((uVar8 | 0xffff8000) << 8 | uVar9) << 8 | uVar10;
  }
  return;
}


